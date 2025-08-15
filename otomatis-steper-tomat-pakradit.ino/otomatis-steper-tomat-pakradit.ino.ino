#include <Servo.h>

// Stepper 1 (X)
#define PUL1 3
#define DIR1 4

// Stepper 2 (Y)
#define PUL2 6
#define DIR2 7

// Stepper 3 (Z)
#define PUL3 9
#define DIR3 10

// Servo
#define SERVO_PIN 11
Servo myServo;

// === Fungsi dasar stepper ===
void moveStepper(int pulPin, int dirPin, bool dir, long steps, int delayMicros) {
  digitalWrite(dirPin, dir);
  for (long i = 0; i < steps; i++) {
    digitalWrite(pulPin, HIGH);
    delayMicroseconds(delayMicros);
    digitalWrite(pulPin, LOW);
    delayMicroseconds(delayMicros);
  }
}

// === Fungsi servo ===
void servoBuka() {
  myServo.write(40);
  Serial.println("Servo dibuka (40 derajat)");
}
void servoTutup() {
  myServo.write(100);
  Serial.println("Servo ditutup (100 derajat)");
}

// === Mode tambahan ===
void buangTomatMentah() {
  Serial.println("=== BUANG TOMAT MENTAH ===");
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  servoBuka();
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  Serial.println("=== SELESAI BUANG TOMAT MENTAH ===");
}

void tomatMatang() {
  Serial.println("=== TOMAT MATANG ===");
  for (int pos = 100; pos >= 40; pos--) {
    myServo.write(pos);
    delay(20);
  }
  Serial.println("=== SELESAI TOMAT MATANG ===");
}

// === Mode Ambil Tomat ===
void ambilTomat() {
  servoBuka();
  moveStepper(PUL2, DIR2, LOW, 200 * 3, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 8, 1500);
  servoTutup();
  moveStepper(PUL2, DIR2, LOW, 200 * 5, 1000);
  moveStepper(PUL3, DIR3, HIGH, 200 * 8, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 8, 1000);
}

// === Fungsi menu tambahan (menunggu pilihan user) ===
void menuTambahan() {
  Serial.println("=== PILIH MODE TAMBAHAN ===");
  Serial.println("M = Buang Tomat Mentah");
  Serial.println("G = Tomat Matang");
  while (true) { // tunggu sampai ada input
    if (Serial.available()) {
      char pilih = Serial.read();
      if (pilih == 'M' || pilih == 'm') { buangTomatMentah(); break; }
      else if (pilih == 'G' || pilih == 'g') { tomatMatang(); break; }
      else { Serial.println("Pilihan tidak valid, ulangi."); }
    }
  }
}

// === POS1 ===
void pos1() {
  moveStepper(PUL1, DIR1, LOW, 200 * 67, 1500);
  moveStepper(PUL2, DIR2, LOW, 200 * 36, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 36, 1000);
  moveStepper(PUL1, DIR1, HIGH, 200 * 67, 1500);
}

// === POS2 ===
void pos2() {
  moveStepper(PUL1, DIR1, LOW, 200 * 46, 1500);
  moveStepper(PUL2, DIR2, LOW, 200 * 36, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 36, 1000);
  moveStepper(PUL1, DIR1, HIGH, 200 * 46, 1500);
}

// === POS3 ===
void pos3() {
  moveStepper(PUL1, DIR1, LOW, 200 * 25, 1500);
  moveStepper(PUL2, DIR2, LOW, 200 * 36, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 36, 1000);
  moveStepper(PUL1, DIR1, HIGH, 200 * 25, 1500);
}

// === POS4 ===
void pos4() {
  moveStepper(PUL1, DIR1, LOW, 200 * 67, 1500);
  moveStepper(PUL2, DIR2, LOW, 200 * 18, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 18, 1000);
  moveStepper(PUL1, DIR1, HIGH, 200 * 67, 1500);
}

// === POS5 ===
void pos5() {
  moveStepper(PUL1, DIR1, LOW, 200 * 46, 1500);
  moveStepper(PUL2, DIR2, LOW, 200 * 18, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 18, 1000);
  moveStepper(PUL1, DIR1, HIGH, 200 * 46, 1500);
}

// === POS6 ===
void pos6() {
  moveStepper(PUL1, DIR1, LOW, 200 * 25, 1500);
  moveStepper(PUL2, DIR2, LOW, 200 * 18, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 18, 1000);
  moveStepper(PUL1, DIR1, HIGH, 200 * 25, 1500);
}

// === POS7 ===
void pos7() {
  moveStepper(PUL1, DIR1, LOW, 200 * 67, 1500);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL1, DIR1, HIGH, 200 * 67, 1500);
}

// === POS8 ===
void pos8() {
  moveStepper(PUL1, DIR1, LOW, 200 * 46, 1500);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL1, DIR1, HIGH, 200 * 46, 1500);
}

// === POS9 ===
void pos9() {
  moveStepper(PUL1, DIR1, LOW, 200 * 25, 1500);
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  delay(3000); menuTambahan();
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  moveStepper(PUL1, DIR1, HIGH, 200 * 25, 1500);
}

void setup() {
  Serial.begin(9600);
  pinMode(PUL1, OUTPUT); pinMode(DIR1, OUTPUT);
  pinMode(PUL2, OUTPUT); pinMode(DIR2, OUTPUT);
  pinMode(PUL3, OUTPUT); pinMode(DIR3, OUTPUT);

  myServo.attach(SERVO_PIN);
  servoTutup();

  Serial.println("Pilih posisi 1-9");
  Serial.println("B = Buka Servo");
  Serial.println("T = Tutup Servo");
  Serial.println("A = Ambil Tomat");
}

void loop() {
  if (Serial.available()) {
    char pilihan = Serial.read();
    if (pilihan == '1') pos1();
    else if (pilihan == '2') pos2();
    else if (pilihan == '3') pos3();
    else if (pilihan == '4') pos4();
    else if (pilihan == '5') pos5();
    else if (pilihan == '6') pos6();
    else if (pilihan == '7') pos7();
    else if (pilihan == '8') pos8();
    else if (pilihan == '9') pos9();
    else if (pilihan == 'B' || pilihan == 'b') servoBuka();
    else if (pilihan == 'T' || pilihan == 't') servoTutup();
    else if (pilihan == 'A' || pilihan == 'a') ambilTomat();
    else Serial.println("Pilihan tidak valid");
  }
}
