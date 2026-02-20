import cv2
import numpy as np
import requests
import threading
from queue import Queue

# --- Config ---
URL = "http://192.168.137.56/"
ALLOWED_RADIUS_CM = 150.0
BOUNDARY = b'--123456789000000000000987654321'

# Threading Queues
frame_queue = Queue(maxsize=2)
telemetry_queue = Queue(maxsize=10)

class GeofenceAI:
    def __init__(self):
        # State: [x, y, vx, vy]
        self.state = np.zeros(4)
        self.uncertainty = np.eye(4) * 0.1
        # Prediction Matrix (Simple Physics)
        self.F = np.array([[1, 0, 0.1, 0],
                           [0, 1, 0, 0.1],
                           [0, 0, 1, 0],
                           [0, 0, 0, 1]])

    def update(self, flow_x, flow_y, ax, ay, scale):
        # Predict
        self.state = self.F @ self.state

        # Measurement from sensors
        # Convert pixels to cm using the scale factor
        z = np.array([flow_x / scale, flow_y / scale])

        # Simple correction: Update velocity states with sensor data
        self.state[2:4] = z
        self.state[0:2] += self.state[2:4] # Update position

def stream_reader():
    """Separate thread to pull data as fast as possible"""
    r = requests.get(URL, stream=True)
    buffer = b''
    for chunk in r.iter_content(chunk_size=4096):
        buffer += chunk
        while BOUNDARY in buffer:
            parts = buffer.split(BOUNDARY, 1)
            if len(parts) < 2: break

            raw_data = parts[0]
            buffer = parts[1]

            # Extract Headers & Image
            try:
                h_end = raw_data.find(b'\r\n\r\n')
                headers = raw_data[:h_end].decode('ascii', errors='ignore')
                img_start = h_end + 4

                # Parse Accel/Flow from Custom Headers
                accel = headers.split('X-Accel-XY: ')[1].split('\r\n')[0]
                flow = headers.split('X-Flow-XY: ')[1].split('\r\n')[0]

                if not frame_queue.full():
                    img = cv2.imdecode(np.frombuffer(raw_data[img_start:], np.uint8), cv2.IMREAD_COLOR)
                    frame_queue.put(img)

                telemetry_queue.put((*map(int, accel.split(',')), *map(int, flow.split(','))))
            except:
                continue

def main():
    ai = GeofenceAI()
    scale = 80.0 # Initial guess, calibrate via launchpad

    threading.Thread(target=stream_reader, daemon=True).start()

    while True:
        if not frame_queue.empty():
            frame = frame_queue.get()
            ax, ay, fx, fy = telemetry_queue.get() if not telemetry_queue.empty() else (0,0,0,0)

            # AI Update
            ai.update(fx, fy, ax, ay, scale)

            # Geofence Math
            x, y = ai.state[0], ai.state[1]
            dist = np.sqrt(x**2 + y**2)

            # Draw UI
            status_color = (0, 255, 0) if dist < ALLOWED_RADIUS_CM else (0, 0, 255)
            cv2.circle(frame, (30, 30), 10, status_color, -1)
            cv2.putText(frame, f"POS: {x:.1f}, {y:.1f} cm", (50, 40), 1, 1, (255,255,255), 2)

            if dist > ALLOWED_RADIUS_CM:
                cv2.putText(frame, "ALARM: GEOFENCE BREACH", (20, 100), 1, 1.5, (0,0,255), 3)

            cv2.imshow("AI Drone Geofencer", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'):
            break

if __name__ == "__main__":
    main()
