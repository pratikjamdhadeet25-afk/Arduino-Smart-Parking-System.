#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Arduino UNO Smart Parking System
// Assumptions: 3 parking-slot IR sensors, 1 entry IR sensor,
// 1 exit IR sensor, one servo gate, I2C 16x2 LCD.
// Most IR obstacle modules output LOW when an object is detected.

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

const byte TOTAL_SLOTS = 3;

// IR sensor pins
const byte slotSensorPins[TOTAL_SLOTS] = {2, 3, 4};
const byte entrySensorPin = 5;
const byte exitSensorPin  = 6;

// LED pins: one green (available) and one red (occupied) per slot
const byte greenLedPins[TOTAL_SLOTS] = {7, 8, 9};
const byte redLedPins[TOTAL_SLOTS]   = {10, 11, 12};

// Servo signal pin
const byte servoPin =  A0;

const int GATE_CLOSED_ANGLE = 0;
const int GATE_OPEN_ANGLE   = 90;
const unsigned long GATE_OPEN_TIME_MS = 2500;

bool slotOccupied[TOTAL_SLOTS] = {false, false, false};

bool sensorDetected(byte pin) {
  return digitalRead(pin) == LOW; // Change to HIGH if your sensor is active-HIGH
}

void updateSlots() {
  for (byte i = 0; i < TOTAL_SLOTS; i++) {
    slotOccupied[i] = sensorDetected(slotSensorPins[i]);
    digitalWrite(greenLedPins[i], slotOccupied[i] ? LOW : HIGH);
    digitalWrite(redLedPins[i], slotOccupied[i] ? HIGH : LOW);
  }
}

byte availableSlots() {
  byte available = 0;
  for (byte i = 0; i < TOTAL_SLOTS; i++) {
    if (!slotOccupied[i]) available++;
  }
  return available;
}

void openGate() {
  gateServo.write(GATE_OPEN_ANGLE);
}

void closeGate() {
  gateServo.write(GATE_CLOSED_ANGLE);
}

void showStatus() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");
  lcd.setCursor(0, 1);
  lcd.print("Free Slots: ");
  lcd.print(availableSlots());
}

void handleEntry() {
  updateSlots();

  lcd.clear();
  if (availableSlots() > 0) {
    lcd.setCursor(0, 0);
    lcd.print("Slot Available");
    lcd.setCursor(0, 1);
    lcd.print("Gate Opening...");
    openGate();

    // Keep gate open while entry sensor sees a vehicle, then allow it to pass.
    unsigned long startTime = millis();
    while (sensorDetected(entrySensorPin) &&
           millis() - startTime < 8000UL) {
      updateSlots();
      delay(50);
    }
    delay(GATE_OPEN_TIME_MS);
    closeGate();
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Parking Full!");
    lcd.setCursor(0, 1);
    lcd.print("Please Wait");
    delay(2000);
  }
}

void handleExit() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Exit Detected");
  lcd.setCursor(0, 1);
  lcd.print("Gate Opening...");
  openGate();

  unsigned long startTime = millis();
  while (sensorDetected(exitSensorPin) &&
         millis() - startTime < 8000UL) {
    delay(50);
  }
  delay(GATE_OPEN_TIME_MS);
  closeGate();
}

void setup() {
  for (byte i = 0; i < TOTAL_SLOTS; i++) {
    pinMode(slotSensorPins[i], INPUT_PULLUP);
    pinMode(greenLedPins[i], OUTPUT);
    pinMode(redLedPins[i], OUTPUT);
  }

  pinMode(entrySensorPin, INPUT_PULLUP);
  pinMode(exitSensorPin, INPUT_PULLUP);

  gateServo.attach(servoPin);
  closeGate();

  lcd.init();
  lcd.backlight();

  updateSlots();
  showStatus();
}

void loop() {
  updateSlots();

  if (sensorDetected(entrySensorPin)) {
    handleEntry();
  }

  if (sensorDetected(exitSensorPin)) {
    handleExit();
  }

  updateSlots();
  showStatus();
  delay(250);
}
