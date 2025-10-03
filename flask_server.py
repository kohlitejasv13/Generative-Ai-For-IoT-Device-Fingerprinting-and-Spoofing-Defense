from flask import Flask, request
import datetime
import json

app = Flask(__name__)

# This route listens ONLY at the '/data' path for POST requests
@app.route('/data', methods=['POST'])
def receive_data():
    timestamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    try:
        data = request.get_json()
        print(f"[{timestamp}] Received data: {json.dumps(data)}")
    except Exception as e:
        print(f"[{timestamp}] Received invalid data. Error: {e}")
    return "Data received", 200

if __name__ == '__main__':
    print("Flask server starting...")
    # host='0.0.0.0' is CRUCIAL for accepting connections from other devices
    app.run(host='0.0.0.0', port=5000, debug=False) 