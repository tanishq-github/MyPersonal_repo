#!/usr/bin/env python3

"""
Assigment Question 1:
Code for simulating a temperature/humidity sensor, logging readings to CSV, and optionally
publishing to MQTT and serving a REST API.
See config.ini for all setting below :

sample_interval
buffer_size
csv_file
log_file
temp_threshold_c
base_temp_c
base_humidity_pct
temp_noise
humidity_noise

MQTT -
enabled,broker,port,topic

FLASK REST API -
enabled,host,port
"""
# Importing all necessary libraries

import configparser
import csv
import json
import logging
import os
import random
import threading
import time
from collections import deque
from dataclasses import dataclass, asdict
from datetime import datetime


# __________________________________________________________________________

# Temperature/Humidity Reading Data Class
# __________________________________________________________________________

@dataclass # Automatically generates init, repr, eq, and other methods for the class
class Data_input:
    timestamp: str
    temperature_c: float
    humidity_pct: float
    alarm: bool

    def as_dict(self):
        return asdict(self)


# __________________________________________________________________________

# Class for loading configuration from config.ini
# __________________________________________________________________________

def load_config(path="config.ini"):
    cfg = configparser.ConfigParser()
    if not cfg.read(path):
        raise FileNotFoundError(f"Could not find config file: {path}")
    return cfg


# __________________________________________________________________________

# Class acting as temperature/humidity sensor simulator, generating plausible readings
# by performing a random walk around a baseline value. This allows for testing 
# the system without actual hardware.
# __________________________________________________________________________

class SensorSimulator:
   

    def __init__(self, base_temp, base_humidity, temp_noise, humidity_noise):
        self.temp = base_temp
        self.humidity = base_humidity
        self.temp_noise = temp_noise
        self.humidity_noise = humidity_noise

    def read(self):
        self.temp += random.uniform(-self.temp_noise, self.temp_noise)
        self.humidity += random.uniform(-self.humidity_noise, self.humidity_noise)
        # keep humidity within a sane physical range
        self.humidity = min(max(self.humidity, 0.0), 100.0)
        return round(self.temp, 2), round(self.humidity, 2)


# __________________________________________________________________________

# Class for logging readings to a CSV file, thread-safe
# for write,read operations. Keeps the file open for the life of the program to avoid
# repeated open/close overhead. Writes a header row if the file is new.
# __________________________________________________________________________

class CsvLogger:
    def __init__(self, path):
        self.path = path
        self._lock = threading.Lock()
        is_new = not os.path.exists(path)
        # keep file handle open for the life of the program, append mode
        self._file = open(path, "a", newline="")
        self._writer = csv.writer(self._file)
        if is_new:
            self._writer.writerow(["timestamp", "temperature_c", "humidity_pct", "alarm"])
            self._file.flush()

    def write(self, reading: Data_input):
        with self._lock:
            self._writer.writerow([reading.timestamp, reading.temperature_c,
                                    reading.humidity_pct, reading.alarm])
            self._file.flush()

    def close(self):
        self._file.close()


# __________________________________________________________________________

# Class for buffering readings in memory, thread-safe for add and read operations.
# For maximum 100 readings.
# __________________________________________________________________________

class DataBuffer:
    def __init__(self, size):
        self._buf = deque(maxlen=size)
        self._lock = threading.Lock()

    def add(self, reading: Data_input):
        with self._lock:
            self._buf.append(reading)

    def latest(self):
        with self._lock:
            return self._buf[-1] if self._buf else None

    def all(self):
        with self._lock:
            return list(self._buf)


# __________________________________________________________________________

# Class for publishing readings via MQTT, thread-safe.
# __________________________________________________________________________


class MqttPublisher:
    def __init__(self, broker, port, topic, logger):
        self.topic = topic
        self.logger = logger
        self.client = None
        try:
            import paho.mqtt.client as mqtt
        except ImportError:
            self.logger.warning("paho-mqtt not installed; MQTT disabled. "
                                 "Install with: pip install paho-mqtt")
            return
        self.client = mqtt.Client()
        try:
            self.client.connect(broker, port, keepalive=10)
            self.client.loop_start()
            self.logger.info(f"MQTT connected to {broker}:{port}")
        except Exception as e:
            self.logger.warning(f"MQTT connection failed ({e}); "
                                 f"continuing without MQTT publishing")
            self.client = None

    def publish(self, reading: Data_input):
        if not self.client:
            return
        try:
            self.client.publish(self.topic, json.dumps(reading.as_dict()))
        except Exception as e:
            self.logger.warning(f"MQTT publish failed: {e}")

    def close(self):
        if self.client:
            self.client.loop_stop()
            self.client.disconnect()


# __________________________________________________________________________

# Optional REST API (bonus) - separate thread, Flask
# __________________________________________________________________________

def start_rest_api(buffer: DataBuffer, host, port, logger):
    try:
        from flask import Flask, jsonify
    except ImportError:
        logger.warning("Flask not installed; REST API disabled. "
                        "Install with: pip install flask")
        return None

    app = Flask(__name__)

    @app.route("/latest")
    def latest():
        r = buffer.latest()
        return jsonify(r.as_dict() if r else {})

    @app.route("/history")
    def history():
        return jsonify([r.as_dict() for r in buffer.all()])

    def run():
        # threaded=True lets Flask handle overlapping requests;
        # use_reloader must be off since we're not in the main thread
        app.run(host=host, port=port, threaded=True, use_reloader=False)

    t = threading.Thread(target=run, daemon=True, name="rest-api")
    t.start()
    logger.info(f"REST API listening on http://{host}:{port} "
                f"(routes: /latest, /history)")
    return t


# __________________________________________________________________________

# Function for the main sampling loop, which reads from the sensor simulator,
# logs to CSV, publishes to MQTT, and checks for alarms.

# __________________________________________________________________________

def Data_sampler(cfg, buffer, csv_logger, mqtt_pub, logger, stop_event):
    interval = cfg.getfloat("general", "sample_interval")
    threshold = cfg.getfloat("alarm", "temp_threshold_c")

    sim = SensorSimulator(
        base_temp=cfg.getfloat("simulation", "base_temp_c"),
        base_humidity=cfg.getfloat("simulation", "base_humidity_pct"),
        temp_noise=cfg.getfloat("simulation", "temp_noise"),
        humidity_noise=cfg.getfloat("simulation", "humidity_noise"),
    )

    while not stop_event.is_set():
        temp, humidity = sim.read()
        alarm = temp > threshold
        reading = Data_input(
            timestamp=datetime.now().isoformat(timespec="seconds"),
            temperature_c=temp,
            humidity_pct=humidity,
            alarm=alarm,
        )

        buffer.add(reading)
        csv_logger.write(reading)
        if mqtt_pub:
            mqtt_pub.publish(reading)

        status = "ALARM" if alarm else "ok"
        print(f"[{reading.timestamp}] Temp: {temp:5.2f} C  "
              f"Humidity: {humidity:5.2f} %  [{status}]")

        if alarm:
            logger.warning(f"ALARM: temperature {temp:.2f} C exceeded "
                            f"threshold {threshold:.2f} C")
        else:
            logger.info(f"Reading OK: {temp:.2f} C, {humidity:.2f} %")

        stop_event.wait(interval)


# __________________________________________________________________________
# 
# Entry point - main() function.
# __________________________________________________________________________

def main():
    cfg = load_config()

    logging.basicConfig(
        filename=cfg.get("general", "log_file"),
        level=logging.INFO,
        format="%(asctime)s [%(levelname)s] %(message)s",
    )
    logger = logging.getLogger("sensor_monitor")
    # also echo warnings/errors to console
    console = logging.StreamHandler()
    console.setLevel(logging.WARNING)
    console.setFormatter(logging.Formatter("%(levelname)s: %(message)s"))
    logger.addHandler(console)

    buffer = DataBuffer(cfg.getint("general", "buffer_size"))
    csv_logger = CsvLogger(cfg.get("general", "csv_file"))

    mqtt_pub = None
    if cfg.getboolean("mqtt", "enabled"):
        mqtt_pub = MqttPublisher(
            broker=cfg.get("mqtt", "broker"),
            port=cfg.getint("mqtt", "port"),
            topic=cfg.get("mqtt", "topic"),
            logger=logger,
        )

    if cfg.getboolean("rest_api", "enabled"):
        start_rest_api(
            buffer,
            host=cfg.get("rest_api", "host"),
            port=cfg.getint("rest_api", "port"),
            logger=logger,
        )

    stop_event = threading.Event()
    sampler = threading.Thread(
        target=Data_sampler,
        args=(cfg, buffer, csv_logger, mqtt_pub, logger, stop_event),
        name="sampler",
        daemon=True,
    )
    sampler.start()

    print("Sensor monitor running. Press Ctrl+C to stop.")
    try:
        while sampler.is_alive():
            sampler.join(timeout=0.5)
    except KeyboardInterrupt:
        print("\nStopping...")
        stop_event.set()
        sampler.join()
    finally:
        csv_logger.close()
        if mqtt_pub:
            mqtt_pub.close()
        print("Shut down cleanly.")


if __name__ == "__main__":
    main()
