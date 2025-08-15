import cv2
import cv2.aruco as aruco
import numpy as np
from ultralytics import YOLO

# Fungsi untuk mengurutkan titik sudut ArUco
def order_points(pts):
    rect = np.zeros((4, 2), dtype="float32")
    s = pts.sum(axis=1)
    rect[0] = pts[np.argmin(s)]  # top-left
    rect[2] = pts[np.argmax(s)]  # bottom-right
    diff = np.diff(pts, axis=1)
    rect[1] = pts[np.argmin(diff)]  # top-right
    rect[3] = pts[np.argmax(diff)]  # bottom-left
    return rect

# Fungsi untuk menentukan nomor grid
def get_grid_number(x_center, y_center, grid_size):
    col = x_center // grid_size
    row = y_center // grid_size
    if col >= 3 or row >= 3:
        return None
    return int(row * 3 + col + 1)

# Mapping class ke status kematangan
status_labels = {
    0: "Matang",
    2: "Matang",
    3: "Matang",
    5: "Matang",
    1: "Mentah",
    4: "Mentah"
}

# Load YOLO model
model = YOLO(r"C:\Users\lenovo\Documents\yolov8 TOMAT pak beta\YOLOv8-seg-trained.pt")

# Setup ArUco
aruco_dict = aruco.Dictionary_get(aruco.DICT_6X6_250)
parameters = aruco.DetectorParameters_create()
cap = cv2.VideoCapture(1)
output_size = 640

while True:
    ret, frame = cap.read()
    if not ret:
        break

    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    corners, ids, _ = aruco.detectMarkers(gray, aruco_dict, parameters=parameters)

    if ids is not None and len(ids) >= 4:
        ids = ids.flatten()
        if all(i in ids for i in [0, 1, 2, 3]):
            ordered_corners = [None] * 4
            for i, corner in zip(ids, corners):
                if i in [0, 1, 2, 3]:
                    ordered_corners[i] = corner[0]

            if all(c is not None for c in ordered_corners):
                pts = np.array([c.mean(axis=0) for c in ordered_corners], dtype=np.float32)
                src_pts = order_points(pts)

                dst_pts = np.array([
                    [0, 0],
                    [output_size - 1, 0],
                    [output_size - 1, output_size - 1],
                    [0, output_size - 1]
                ], dtype=np.float32)

                H, _ = cv2.findHomography(src_pts, dst_pts)
                warped = cv2.warpPerspective(frame, H, (output_size, output_size))
                annotated_warped = warped.copy()

                grid_size = output_size // 3
                font = cv2.FONT_HERSHEY_SIMPLEX

                # Gambar grid 3x3
                kotak_no = 1
                for row in range(3):
                    for col in range(3):
                        x1 = col * grid_size
                        y1 = row * grid_size
                        x2 = x1 + grid_size
                        y2 = y1 + grid_size
                        cv2.rectangle(annotated_warped, (x1, y1), (x2, y2), (0, 255, 255), 2)
                        cv2.putText(annotated_warped, f"Pos {kotak_no}", (x1 + 5, y1 + 20), font, 0.5, (0, 255, 255), 1)
                        kotak_no += 1

                # Simpan semua deteksi
                detections = []

                results = model(warped)[0]
                for box in results.boxes:
                    conf = box.conf.item()
                    if conf < 0.5:
                        continue

                    cls_id = int(box.cls.item())
                    status_kematangan = status_labels.get(cls_id, "Unknown")

                    x1, y1, x2, y2 = map(int, box.xyxy[0])
                    x_center = int((x1 + x2) / 2)
                    y_center = int((y1 + y2) / 2)

                    grid_no = get_grid_number(x_center, y_center, grid_size)
                    if grid_no is None:
                        continue

                    detections.append((grid_no, status_kematangan, x1, y1, x2, y2, conf))

                # Urutkan berdasarkan grid
                detections.sort(key=lambda x: x[0])

                # Cek setiap posisi dari 1 sampai 9
                for pos in range(1, 10):
                    found = False
                    for grid_no, status, x1, y1, x2, y2, conf in detections:
                        if grid_no == pos:
                            found = True
                            color = (0, 0, 255) if status == "Matang" else (0, 255, 0)
                            cv2.rectangle(annotated_warped, (x1, y1), (x2, y2), color, 2)
                            text = f"{status} ({x1},{y1},{x2},{y2})"
                            cv2.putText(annotated_warped, text, (x1, y1 - 5), font, 0.4, color, 1)
                            print(f"[Pos{grid_no}] Tomat {status} | BBox=({x1},{y1},{x2},{y2}) | Conf={conf:.2f}")
                    if not found:
                        print(f"[Pos{pos}] kosong")

                cv2.imshow("YOLOv8 Tomat + Grid", annotated_warped)

            aruco.drawDetectedMarkers(frame, corners, ids)

    cv2.imshow("Webcam + ArUco Markers", frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
