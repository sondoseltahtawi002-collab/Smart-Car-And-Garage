#include <Servo.h>
#include <LiquidCrystal_I2C.h>

// ===== LCD =====
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===== Servo =====
Servo gate;

// ===== Motor Driver Pins =====
int in1 = 8;
int in2 = 9;
int in3 = 10;
int in4 = 11;

// ===== Ultrasonic Pins =====
int trigGate = 6;
int echoGate = 7;

int trigSlot1 = 12;
int echoSlot1 = 13;

int trigSlot2 = A0;
int echoSlot2 = A1;

// ===== Variables =====
char data;
int totalSlots = 2;
int freeSlots = 0;

// ===== Setup =====
void setup() {
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);

  pinMode(trigGate, OUTPUT); pinMode(echoGate, INPUT);
  pinMode(trigSlot1, OUTPUT); pinMode(echoSlot1, INPUT);
  pinMode(trigSlot2, OUTPUT); pinMode(echoSlot2, INPUT);

  gate.attach(5);
  gate.write(0);

  lcd.init();
  lcd.backlight();

  Serial.begin(9600); // Bluetooth
}

// ===== Loop =====
void loop() {
  bluetoothControl();
  garageGate();
  parkingSystem();
}

// ===== Bluetooth Control =====
void bluetoothControl() {
  if (Serial.available()) {
    data = Serial.read();

    if (data == 'F') forward();
    else if (data == 'B') backward();
    else if (data == 'L') left();
    else if (data == 'R') right();
    else if (data == 'S') stopCar();
  }
}

// ===== Garage Gate =====
void garageGate() {
  int distance = getDistance(trigGate, echoGate);

  if (distance <= 10) {
    gate.write(90);
    delay(3000);
  } else {
    gate.write(0);
  }
}

// ===== Parking System =====
void parkingSystem() {
  int d1 = getDistance(trigSlot1, echoSlot1);
  int d2 = getDistance(trigSlot2, echoSlot2);

  freeSlots = 0;
  if (d1 > 10) freeSlots++;
  if (d2 > 10) freeSlots++;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Free: ");
  lcd.print(freeSlots);

  lcd.setCursor(0, 1);
  lcd.print("Full: ");
  lcd.print(totalSlots - freeSlots);

  delay(1000);
}

// ===== Ultrasonic Function =====
int getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long duration = pulseIn(echo, HIGH);
  int distance = duration * 0.034 / 2;
  return distance;
}

// ===== Motor Functions =====
void forward() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void backward() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void left() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void right() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void stopCar() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}