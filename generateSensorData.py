import csv
import random
import os

sensorTypes = ["temperature", "speed", "pressure"]

rows = 100000

random.seed(10)


for sensor in sensorTypes:
    with open(f"benchmarkFiles/{sensor}.csv", "w", newline="") as file:
        writer = csv.writer(file)

        writer.writerow(["timestamp", "sensor_id", sensor])

        for i in range(rows):
            writer.writerow([
                "2026-12-01T07:00:00",
                f"S{i % 100:03d}",
                round(random.uniform(0, 100), 2)
            ])

    print(f"Generated {rows} {sensor} readings")
