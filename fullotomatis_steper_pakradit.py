import cv2
import cv2.aruco as aruco
import numpy as np
import serial
import time
from collections import Counter
from ultralytics import YOLO

# ===== Konfigurasi =====
SERIAL_PORT = "COM7"
BAUD_RATE = 115200
CAMERA_INDEX = 1
CONFIDENCE_THRESHOLD = 0.5

status_labels = {
    0: "Matang", 2: "Matang", 3: "Matang", 5: "Matang",
    1: "Mentah", 4: "Mentah"
}

# ===== Fungsi pendukung =====
def order_points(pts):
    rect = np.zeros((4, 2), dtype="float32")
    s = pts.sum(axis=1)
    rect[0] = pts[np.argmin(s)]
    rect[2] = pts[np.argmax(s)]
    diff = np.diff(pts, axis=1)
    rect[1] = pts[np.argmin(diff)]
    rect[3] = pts[np.argmax(diff)]
    return rect

def get_grid_number(x_center, y_center, grid_size):
    col = x_center // grid_size
    row = y_center // grid_size
    if col >= 3 or row >= 3:
        return None
    return int(row * 3 + col + 1)

def detect_grid_positions(frame, model):
    output_size = 640
    gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
    aruco_dict = aruco.Dictionary_get(aruco.DICT_6X6_250)
    parameters = aruco.DetectorParameters_create()
    corners, ids, _ = aruco.detectMarkers(gray, aruco_dict, parameters=parameters)

    detections = []
    annotated_marker = frame.copy()
    annotated_grid = None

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
                dst_pts = np.array([[0, 0], [output_size-1, 0], [output_size-1, output_size-1], [0, output_size-1]], dtype=np.float32)

                H, _ = cv2.findHomography(src_pts, dst_pts)
                warped = cv2.warpPerspective(frame, H, (output_size, output_size))
                annotated_grid = warped.copy()

                grid_size = output_size // 3
                font = cv2.FONT_HERSHEY_SIMPLEX

                kotak_no = 1
                for row in range(3):
                    for col in range(3):
                        x1 = col * grid_size
                        y1 = row * grid_size
                        x2 = x1 + grid_size
                        y2 = y1 + grid_size
                        cv2.rectangle(annotated_grid, (x1, y1), (x2, y2), (0, 255, 255), 2)
                        cv2.putText(annotated_grid, f"Pos {kotak_no}", (x1 + 5, y1 + 20), font, 0.5, (0, 255, 255), 1)
                        kotak_no += 1

                results = model(warped)[0]
                for box in results.boxes:
                    conf = box.conf.item()
                    if conf < CONFIDENCE_THRESHOLD:
                        continue

                    cls_id = int(box.cls.item())
                    status_kematangan = status_labels.get(cls_id, "Unknown")
                    x1, y1, x2, y2 = map(int, box.xyxy[0])
                    x_center = int((x1 + x2) / 2)
                    y_center = int((y1 + y2) / 2)
                    grid_no = get_grid_number(x_center, y_center, grid_size)
                    if grid_no is None:
                        continue

                    detections.append((grid_no, status_kematangan))
                    color = (0, 0, 255) if status_kematangan == "Matang" else (0, 255, 0)
                    cv2.rectangle(annotated_grid, (x1, y1), (x2, y2), color, 2)
                    cv2.putText(annotated_grid, status_kematangan, (x1, y1 - 5), font, 0.4, color, 1)

    aruco.drawDetectedMarkers(annotated_marker, corners, ids)
    return detections, annotated_marker, annotated_grid

# ===== Main =====
print("[Python] Menghubungkan ke Arduino...")
arduino = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
time.sleep(2)
print("[Python] Arduino terhubung!")

model = YOLO(r"C:\Users\lenovo\Documents\yolov8 TOMAT pak beta\YOLOv8-seg-trained.pt")
cap = cv2.VideoCapture(CAMERA_INDEX)
try:
    while True:
        print("[Python] Mencari posisi kosong...")
        kosong_counter = {}
        show_camera = True  # Aktifkan refresh kamera saat mencari pos kosong

        # ===== FASE 1: CARI POS KOSONG =====
        while True:
            ret, frame = cap.read()
            if not ret:
                continue

            detections, marker_frame, grid_frame = detect_grid_positions(frame, model)

            if show_camera:
                if marker_frame is not None:
                    cv2.imshow("ArUco Marker", marker_frame)
                if grid_frame is not None:
                    cv2.imshow("YOLO Detection", grid_frame)
                cv2.waitKey(1)

            posisi_kosong_ditemukan = False  # Tambahkan flag

            for pos in range(1, 10):
                if not any(d[0] == pos for d in detections):
                    kosong_counter[pos] = kosong_counter.get(pos, 0) + 1
                    print(f"[Python] Deteksi {kosong_counter[pos]}/3 POS{pos} kosong")
                    if kosong_counter[pos] >= 3:
                        target_pos = pos
                        print(f"[Python] Pos {pos} terkonfirmasi kosong!")
                        posisi_kosong_ditemukan = True
                        break

            if posisi_kosong_ditemukan:
                break  # keluar dari while True setelah menemukan pos kosong

            # Jika semua posisi 1–9 terdeteksi isi (tidak ada kosong)
            if len(detections) >= 9:
                print("[Python] Semua Pos Terisi Tomat")
                time.sleep(1)  # jeda agar tidak terlalu cepat spam print
                continue
            # Jika tidak ada pos kosong terdeteksi, lanjutkan mencari

        # ===== AMBIL TOMAT =====
        print("[Python] Memulai ambil tomat...")
        arduino.write(b"AMBIL\n")
        while True:
            if "DONE_AMBIL" in arduino.readline().decode().strip():
                break
        time.sleep(0.3)

        # ===== GERAK KE POS =====
        arduino.write(f"POS{target_pos}\n".encode())
        while True:
            if "DONE_POS" in arduino.readline().decode().strip():
                break
        time.sleep(0.3)

        # ===== FASE 2: DETEKSI KEMATANGAN (kamera aktif 3 detik) =====
        print("[Python] Mulai deteksi kematangan di Pos", target_pos)
        hasil_deteksi = []
        start_time = time.time()
        show_camera = True

        while time.time() - start_time < 3:
            ret, frame = cap.read()
            if not ret:
                continue

            detections, marker_frame, grid_frame = detect_grid_positions(frame, model)

            if show_camera:
                if marker_frame is not None:
                    cv2.imshow("ArUco Marker", marker_frame)
                if grid_frame is not None:
                    cv2.imshow("YOLO Detection", grid_frame)
                cv2.waitKey(1)

            for grid_no, status in detections:
                if grid_no == target_pos:
                    hasil_deteksi.append(status)

        # Matikan kamera setelah deteksi
        show_camera = False

        # ===== HASIL KEMATANGAN =====
        status_final = Counter(hasil_deteksi).most_common(1)[0][0] if hasil_deteksi else "Mentah"
        print(f"[Python] Tomat di Pos {target_pos} terdeteksi: {status_final}")

        if status_final == "Matang":
            arduino.write(b"G\n")
        else:
            arduino.write(b"M\n")

        while True:
            if any(done in arduino.readline().decode().strip() for done in ["DONE_M", "DONE_G"]):
                break
        time.sleep(0.3)

        # ===== KEMBALI HOME =====
        arduino.write(f"HOME{target_pos}\n".encode())
        while True:
            if "DONE_HOME" in arduino.readline().decode().strip():
                break
        time.sleep(0.3)

except KeyboardInterrupt:
    print("[Python] Dihentikan")
finally:
    cap.release()
    cv2.destroyAllWindows()
    arduino.close()
