#include <Servo.h>

// === PIN DEFINISI ===
#define PUL1 3
#define DIR1 4
#define PUL2 6
#define DIR2 7
#define PUL3 9
#define DIR3 10
#define SERVO_PIN 11

Servo myServo;

// === FUNGSI DASAR STEP MOTOR ===
void moveStepper(int pulPin, int dirPin, bool dir, long steps, int delayMicros) {
  digitalWrite(dirPin, dir);
  for (long i = 0; i < steps; i++) {
    digitalWrite(pulPin, HIGH);
    delayMicroseconds(delayMicros);
    digitalWrite(pulPin, LOW);
    delayMicroseconds(delayMicros);
  }
}

// === SERVO ===
void servoBuka() {
  myServo.write(40);
  delay(500);
}

void servoTutup() {
  myServo.write(100);
  delay(500);
}

// === GERAKAN AMBIL TOMAT ===
void ambilTomat() {
  Serial.println("[Arduino] Ambil tomat mulai");
  servoBuka();
  moveStepper(PUL2, DIR2, LOW, 200 * 3, 1000);
  moveStepper(PUL3, DIR3, LOW, 200 * 8, 1500);
  servoTutup();
  moveStepper(PUL2, DIR2, LOW, 200 * 5, 1000);
  moveStepper(PUL3, DIR3, HIGH, 200 * 8, 1500);
  moveStepper(PUL2, DIR2, HIGH, 200 * 8, 1000);
  Serial.println("[Arduino] Ambil tomat selesai");
}

// === BUANG TOMAT MENTAH ===
void buangTomatMentah() {
  Serial.println("[Arduino] Buang tomat mentah");
  moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
  servoBuka();
  moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  servoTutup();
  Serial.println("[Arduino] Buang tomat selesai");
}

// === TOMAT MATANG ===
void tomatMatang() {
  Serial.println("[Arduino] Tomat matang - buka servo pelan");
  for (int pos = 100; pos >= 40; pos--) {
    myServo.write(pos);
    delay(20);
  }
  Serial.println("[Arduino] Tomat matang selesai");
}

// === GERAK KE POSISI ===
void goPos(int pos) {
  Serial.print("[Arduino] Menuju POS");
  Serial.println(pos);

  if (pos == 1) {
    moveStepper(PUL1, DIR1, LOW, 200 * 67, 1500);
    moveStepper(PUL2, DIR2, LOW, 200 * 36, 1000);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 2) {
    moveStepper(PUL1, DIR1, LOW, 200 * 46, 1500);
    moveStepper(PUL2, DIR2, LOW, 200 * 36, 1000);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 3) {
    moveStepper(PUL1, DIR1, LOW, 200 * 25, 1500);
    moveStepper(PUL2, DIR2, LOW, 200 * 36, 1000);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 4) {
    moveStepper(PUL1, DIR1, LOW, 200 * 67, 1500);
    moveStepper(PUL2, DIR2, LOW, 200 * 18, 1000);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 5) {
    moveStepper(PUL1, DIR1, LOW, 200 * 46, 1500);
    moveStepper(PUL2, DIR2, LOW, 200 * 18, 1000);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 6) {
    moveStepper(PUL1, DIR1, LOW, 200 * 25, 1500);
    moveStepper(PUL2, DIR2, LOW, 200 * 18, 1000);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 7) {
    moveStepper(PUL1, DIR1, LOW, 200 * 67, 1500);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 8) {
    moveStepper(PUL1, DIR1, LOW, 200 * 46, 1500);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
  else if (pos == 9) {
    moveStepper(PUL1, DIR1, LOW, 200 * 25, 1500);
    moveStepper(PUL3, DIR3, LOW, 200 * 13, 1500);
  }
}

// === KEMBALI KE HOME ===
void goHome(int pos) {
  Serial.print("[Arduino] Kembali ke home dari POS");
  Serial.println(pos);

  if (pos == 1) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL2, DIR2, HIGH, 200 * 36, 1000);
    moveStepper(PUL1, DIR1, HIGH, 200 * 67, 1500);
  }
  else if (pos == 2) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL2, DIR2, HIGH, 200 * 36, 1000);
    moveStepper(PUL1, DIR1, HIGH, 200 * 46, 1500);
  }
  else if (pos == 3) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL2, DIR2, HIGH, 200 * 36, 1000);
    moveStepper(PUL1, DIR1, HIGH, 200 * 25, 1500);
  }
  else if (pos == 4) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL2, DIR2, HIGH, 200 * 18, 1000);
    moveStepper(PUL1, DIR1, HIGH, 200 * 67, 1500);
  }
  else if (pos == 5) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL2, DIR2, HIGH, 200 * 18, 1000);
    moveStepper(PUL1, DIR1, HIGH, 200 * 46, 1500);
  }
  else if (pos == 6) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL2, DIR2, HIGH, 200 * 18, 1000);
    moveStepper(PUL1, DIR1, HIGH, 200 * 25, 1500);
  }
  else if (pos == 7) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL1, DIR1, HIGH, 200 * 67, 1500);
  }
  else if (pos == 8) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL1, DIR1, HIGH, 200 * 46, 1500);
  }
  else if (pos == 9) {
    moveStepper(PUL3, DIR3, HIGH, 200 * 13, 1500);
    moveStepper(PUL1, DIR1, HIGH, 200 * 25, 1500);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PUL1, OUTPUT);
  pinMode(DIR1, OUTPUT);
  pinMode(PUL2, OUTPUT);
  pinMode(DIR2, OUTPUT);
  pinMode(PUL3, OUTPUT);
  pinMode(DIR3, OUTPUT);
  myServo.attach(SERVO_PIN);
  servoTutup();
  Serial.println("[Arduino] Siap menerima perintah");
}

void loop() {
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "AMBIL") {
      ambilTomat();
      Serial.println("DONE_AMBIL");
    }
    else if (cmd.startsWith("POS")) {
      int pos = cmd.substring(3).toInt();
      goPos(pos);
      Serial.println("DONE_POS");
    }
    else if (cmd == "M") {
      buangTomatMentah();
      Serial.println("DONE_M");
    }
    else if (cmd == "G") {
      tomatMatang();
      Serial.println("DONE_G");
    }
    else if (cmd.startsWith("HOME")) {
      int pos = cmd.substring(4).toInt();
      goHome(pos);
      Serial.println("DONE_HOME");
    }
  }
}
