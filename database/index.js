require("dotenv").config();
const express = require("express");
const cors = require("cors");
const { Pool } = require("pg");
const bcrypt = require("bcrypt");

const app = express();
const pool = new Pool({ connectionString: process.env.DATABASE_URL });

app.use(cors());
app.use(express.json());

// Test DB connection on startup
pool.query("SELECT NOW()", (err) => {
  if (err) {
    console.error("Database connection failed:", err.message);
  } else {
    console.log("Connected to PostgreSQL");
  }
});

// GET all events — newest first
app.get("/events/:household_id", async (req, res) => {
  const { household_id } = req.params;

  try {
    const result = await pool.query(
      "SELECT * FROM events WHERE household_id = $1 ORDER BY triggered_at DESC",
      [household_id],
    );
    res.json(result.rows);
  } catch (err) {
    console.error("GET /events error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

// POST a new event — called from Home.vue when a sensor triggers
app.post("/events/:household_id", async (req, res) => {
  const { household_id } = req.params;
  const { type, sensor, message } = req.body;
  if (!type || !sensor || !message) {
    return res.status(400).json({ error: "Missing required fields" });
  }
  try {
    const result = await pool.query(
      "INSERT INTO events (household_id, type, sensor, message) VALUES ($1, $2, $3, $4) RETURNING *",
      [household_id, type, sensor, message],
    );
    res.status(201).json(result.rows[0]);
  } catch (err) {
    console.error("POST /events error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

// DELETE all events — called when user clicks "Clear History"
app.delete("/events/:household_id", async (req, res) => {
  const { household_id } = req.params;
  try {
    await pool.query("DELETE FROM events WHERE household_id = $1", [
      household_id,
    ]);
    res.json({ message: "All events cleared" });
  } catch (err) {
    console.error("DELETE /events error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

// POST a new user
app.post("/signup", async (req, res) => {
  const { username, name, email, pin, household_id } = req.body;
  if (!username || !email || !pin || !name) {
    return res.status(400).json({ error: "Missing required fields" });
  }

  try {
    //Hashing the password
    const hashed_pin = await bcrypt.hash(pin, 10);
    const householdExists = await pool.query(
      "SELECT * FROM households WHERE id = $1",
      [household_id],
    );
    const emailExists = await pool.query(
      "SELECT username, email FROM users WHERE email = $1",
      [email],
    );
    const usernameExists = await pool.query(
      "SELECT username, email FROM users WHERE username = $1",
      [username],
    );

    if (usernameExists.rows[0]) {
      return res.status(400).json({ error: "Username already taken" });
    }
    if (emailExists.rows[0]) {
      return res
        .status(400)
        .json({ error: "Email already registered for another account" });
    }
    if (household_id) {
      if (!householdExists.rows[0]) {
        return res.status(404).json({ error: "Household not found" });
      }
      // Adding a new user to an already existing household to share the settings for the sensor
      const newUser = await pool.query(
        "INSERT INTO users (username, display_name, email, hashed_pin, household_id) VALUES ($1, $2, $3, $4, $5)",
        [username, name, email, hashed_pin, household_id],
      );
      return res.status(201).json({
        message: `Account and added to household ${household_id} created`,
      });
    } else {
      // Creating a new household with default settings
      const newHousehold = await pool.query(
        "INSERT INTO households DEFAULT VALUES RETURNING *",
      );

      const newUser = await pool.query(
        "INSERT INTO users (username, display_name, email, hashed_pin, household_id) VALUES ($1, $2, $3, $4, $5)",
        [username, name, email, hashed_pin, newHousehold.rows[0].id],
      );
      const sensorIds = ["motion", "flame", "sound", "temp_and_hum"];
      for (const id of sensorIds) {
        await pool.query(
          "INSERT INTO sensors (household_id, sensor_id) VALUES ($1, $2)",
          [newHousehold.rows[0].id, id],
        );
      }
      await pool.query("INSERT INTO settings (household_id) VALUES ($1)", [
        newHousehold.rows[0].id,
      ]);

      return res.status(201).json({
        message: `Account and Household ${newHousehold.rows[0].id} created`,
      });
    }
  } catch (err) {
    console.error("POST /signup error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.post("/login", async (req, res) => {
  const { username, pin } = req.body;
  if (!username || !pin) {
    return res.status(400).json({ error: "Missing required fields" });
  }
  try {
    const userData = await pool.query(
      "SELECT * FROM users WHERE username = $1",
      [username],
    );

    if (!userData.rows[0]) {
      return res.status(404).json({ error: `User '${username}' not found` });
    }
    const pinMatch = await bcrypt.compare(pin, userData.rows[0].hashed_pin);

    if (!pinMatch) {
      return res.status(400).json({ error: "Incorrect PIN" });
    }
    const householdMembers = await pool.query(
      "SELECT username, display_name, email FROM users WHERE household_id = $1",
      [userData.rows[0].household_id],
    );
    return res.status(200).json({
      username: userData.rows[0].username,
      name: userData.rows[0].display_name,
      email: userData.rows[0].email,
      householdId: userData.rows[0].household_id,
      householdMembers: householdMembers.rows,
    });
  } catch (err) {
    console.error("POST /login error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.post("/verify-pin", async (req, res) => {
  const { username, pin } = req.body;

  if (!username || !pin) {
    return res.status(400).json({ error: "Missing required fields" });
  }

  try {
    const correctPin = await pool.query(
      "SELECT hashed_pin FROM users WHERE username = $1",
      [username],
    );
    const pinMatch = await bcrypt.compare(pin, correctPin.rows[0].hashed_pin);

    if (!pinMatch) {
      return res.status(400).json({ error: "Incorrect PIN" });
    }
    return res.status(200).json({});
  } catch (err) {
    console.error("POST /verify-pin error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.get("/settings/:household_id", async (req, res) => {
  const { household_id } = req.params;
  try {
    const householdSettings = await pool.query(
      "SELECT * FROM settings WHERE household_id = $1",
      [household_id],
    );
    if (!householdSettings.rows[0]) {
      return res.status(404).json({ error: "Settings not found" });
    }
    res.json(householdSettings.rows[0]);
  } catch (err) {
    console.error("GET /settings error", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.get("/sensors/:household_id", async (req, res) => {
  const { household_id } = req.params;
  try {
    const householdSensors = await pool.query(
      "SELECT * FROM sensors WHERE household_id = $1",
      [household_id],
    );
    res.json(householdSensors.rows);
  } catch (err) {
    console.error("GET /sensors error", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.patch("/sensors/:household_id/:sensor_id", async (req, res) => {
  const { household_id, sensor_id } = req.params;
  const { enabled } = req.body;

  try {
    const updateSensor = await pool.query(
      "UPDATE sensors SET sensor_enabled = $1 WHERE household_id = $2 AND sensor_id = $3",
      [enabled, household_id, sensor_id],
    );

    res.status(200).json({});
  } catch (err) {
    console.error("PATCH /sensors error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.patch("/settings/:household_id/armed", async (req, res) => {
  const { household_id } = req.params;
  const { is_armed } = req.body;

  try {
    const updateState = await pool.query(
      "UPDATE settings SET is_armed = $1 WHERE household_id = $2",
      [is_armed, household_id],
    );

    res.status(200).json({
      message: is_armed ? "The system was armed" : "The system was disarmed",
    });
  } catch (err) {
    console.error("PATCH /settings/armed error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.put("/settings/:household_id/thresholds", async (req, res) => {
  const { household_id } = req.params;
  const { thresholds } = req.body;

  try {
    const updateThresholds = await pool.query(
      "UPDATE settings SET max_temp = $1, min_temp = $2, max_hum = $3, min_hum = $4, max_noise = $5, inactive_limit = $6 WHERE household_id = $7",
      [
        thresholds.maxTemp,
        thresholds.minTemp,
        thresholds.maxHum,
        thresholds.minHum,
        thresholds.maxNoise,
        thresholds.INACTIVE_LIMIT,
        household_id,
      ],
    );
    res.status(200).json({ message: "Threshold configuration updated" });
  } catch (err) {
    console.error("PUT /settings/thresholds error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.listen(process.env.PORT, () => {
  console.log(`API running at http://localhost:${process.env.PORT}`);
});
