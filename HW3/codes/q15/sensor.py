import paho.mqtt.client as mqtt
import json
import time
import random

broker_address = "127.0.0.1"
topic = "/sensors"

def on_connect(client, userdata, flags, rc):
    print(f"Connected with result code {rc}")

client = mqtt.Client()
print('salam')
client.on_connect = on_connect

client.connect(broker_address, 1883, 60)

while True:
    data = {
        "sensor_id": 1,
        "temperature": random.uniform(20, 30),
        "humidity": random.uniform(40, 60)
    }

    payload = json.dumps(data)
    client.publish(topic, payload)
    time.sleep(5)

