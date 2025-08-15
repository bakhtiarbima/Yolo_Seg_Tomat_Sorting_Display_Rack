#include <Servo.h>

// Pin Stepper 1
#define PUL1 3
#define DIR1 4

// Pin Stepper 2
#define PUL2 6
#define DIR2 7

// Pin Stepper 3
#define PUL3 9
#define DIR3 10

// Servo
#define SERVO_PIN 11
Servo myServo;

// Fungsi untuk gerakan stepper
void moveStepper(int pulPin, int dirPin, bool dir, int steps, int delayMicros) {
  digitalWrite(dirPin, dir); // Atur arah
  for (int i = 0; i < steps; i++) {
    digitalWrite(pulPin, HIGH);
    delayMicroseconds(delayMicros);
    digitalWrite(pulPin, LOW);
    delayMicroseconds(delayMicros);
  }
}

// Fungsi servo
void servoBuka() {
  myServo.write(40);
  Serial.println("Servo dibuka (40 derajat)");
  delay(500);
}

void servoTutup() {
  myServo.write(100);
  Serial.println("Servo ditutup (100 derajat)");
  delay(500);
}

// Fungsi Ambil Tomat
void ambilTomat() {
  Serial.println("=== MODE AMBIL TOMAT ===");
  servoBuka(); // 1
  moveStepper(PUL2, DIR2, LOW, 200 * 3, 1000); // 2 - Naik 3 putaran
  moveStepper(PUL3, DIR3, LOW, 200 * 8, 1500); // 3 - Maju 8 putaran
  servoTutup(); // 4
  moveStepper(PUL2, DIR2, LOW, 200 * 5, 1000); // 5 - Naik 5 putaran
  moveStepper(PUL3, DIR3, HIGH, 200 * 8, 1500); // 6 - Mundur 8 putaran
  moveStepper(PUL2, DIR2, HIGH, 200 * 8, 1000); // 7 - Turun 8 putaran
  Serial.println("=== AMBIL TOMAT SELESAI ===");
}

void setup() {
  Serial.begin(9600);

  // Set pin stepper sebagai output
  pinMode(PUL1, OUTPUT);
  pinMode(DIR1, OUTPUT);
  pinMode(PUL2, OUTPUT);
  pinMode(DIR2, OUTPUT);
  pinMode(PUL3, OUTPUT);
  pinMode(DIR3, OUTPUT);

  // Servo setup
  myServo.attach(SERVO_PIN);
  servoTutup(); // posisi awal tutup

  // Menu awal
  Serial.println("=== MENU ===");
  Serial.println("1L / 1H = Stepper 1 DIR LOW/HIGH");
  Serial.println("2L / 2H = Stepper 2 DIR LOW/HIGH");
  Serial.println("3L / 3H = Stepper 3 DIR LOW/HIGH");
  Serial.println("B = Servo Buka");
  Serial.println("T = Servo Tutup");
  Serial.println("A = Ambil Tomat");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n'); // Baca sampai Enter
    input.trim();

    if (input == "1L") { moveStepper(PUL1, DIR1, LOW, 200 * 1, 1500); }
    else if (input == "1H") { moveStepper(PUL1, DIR1, HIGH, 200 * 1, 1500); }
    else if (input == "2L") { moveStepper(PUL2, DIR2, LOW, 200 * 1, 1000); }
    else if (input == "2H") { moveStepper(PUL2, DIR2, HIGH, 200 * 1, 1000); }
    else if (input == "3L") { moveStepper(PUL3, DIR3, LOW, 200 * 1, 1500); }
    else if (input == "3H") { moveStepper(PUL3, DIR3, HIGH, 200 * 1, 1500); }
    else if (input == "B" || input == "b") { servoBuka(); }
    else if (input == "T" || input == "t") { servoTutup(); }
    else if (input == "A" || input == "a") { ambilTomat(); }
    else { Serial.println("Pilihan tidak valid."); }

    // Menu ulang
    Serial.println("=== MENU ===");
    Serial.println("1L / 1H = Stepper 1 DIR LOW/HIGH");
    Serial.println("2L / 2H = Stepper 2 DIR LOW/HIGH");
    Serial.println("3L / 3H = Stepper 3 DIR LOW/HIGH");
    Serial.println("B = Servo Buka");
    Serial.println("T = Servo Tutup");
    Serial.println("A = Ambil Tomat");
  }
}
