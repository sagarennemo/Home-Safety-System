require("dotenv").config();
const express = require("express");
const cors = require("cors");
const { Pool } = require("pg");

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
app.get("/events", async (req, res) => {
  try {
    const result = await pool.query(
      "SELECT * FROM events ORDER BY triggered_at DESC",
    );
    res.json(result.rows);
  } catch (err) {
    console.error("GET /events error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

// POST a new event — called from Home.vue when a sensor triggers
app.post("/events", async (req, res) => {
  const { type, sensor, message } = req.body;
  if (!type || !sensor || !message) {
    return res.status(400).json({ error: "Missing required fields" });
  }
  try {
    const result = await pool.query(
      "INSERT INTO events (type, sensor, message) VALUES ($1, $2, $3) RETURNING *",
      [type, sensor, message],
    );
    res.status(201).json(result.rows[0]);
  } catch (err) {
    console.error("POST /events error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

// DELETE all events — called when user clicks "Clear History"
app.delete("/events", async (req, res) => {
  try {
    await pool.query("DELETE FROM events");
    res.json({ message: "All events cleared" });
  } catch (err) {
    console.error("DELETE /events error:", err.message);
    res.status(500).json({ error: err.message });
  }
});

app.listen(process.env.PORT, () => {
  console.log(`API running at http://localhost:${process.env.PORT}`);
});
