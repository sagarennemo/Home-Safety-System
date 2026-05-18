CREATE TABLE IF NOT EXISTS events (
    id SERIAL PRIMARY KEY,
    household_id INT REFERENCES households(id),
    type VARCHAR(255) NOT NULL,
    sensor VARCHAR(255) NOT NULL,
    message TEXT NOT NULL,
    triggered_at TIMESTAMP DEFAULT NOW()
);

CREATE TABLE IF NOT EXISTS households(
    id SERIAL PRIMARY KEY
);

CREATE TABLE IF NOT EXISTS users (
    username VARCHAR(255) PRIMARY KEY,
    display_name VARCHAR(255) NOT NULL,
    email VARCHAR(255) NOT NULL UNIQUE,
    hashed_pin VARCHAR(255) NOT NULL,
    household_id INT REFERENCES households(id) 
);

CREATE TABLE IF NOT EXISTS sensors (
    household_id INT REFERENCES households(id),
    sensor_id TEXT,
    sensor_enabled BOOLEAN DEFAULT true,
    PRIMARY KEY(household_id, sensor_id)
);

CREATE TABLE IF NOT EXISTS settings (
    household_id INT PRIMARY KEY REFERENCES households(id),
    is_armed BOOLEAN DEFAULT true,
    max_temp INT DEFAULT 40,
    min_temp INT DEFAULT 10,
    max_hum INT DEFAULT 60,
    min_hum INT DEFAULT 10,
    max_noise INT DEFAULT 150,
    inactive_limit INT DEFAULT 12
);