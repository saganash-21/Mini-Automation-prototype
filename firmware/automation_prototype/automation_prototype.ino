#include <Servo.h>

Servo myServo;

// Shift register pins
const int dataPin = 10;   // DS
const int latchPin = 11;  // ST_CP
const int clockPin = 12;  // SH_CP

// Ultrasonic pins
const int trigPin = 8;
const int echoPin = 9;

// Buzzer pin
const int buzzerPin = 6;

// Servo pin
const int servoPin = 5;

// RGB LED pins (common cathode)
const int redPin = 2;
const int greenPin = 3;
const int bluePin = 4;

// LED patterns for columns
byte ledPatterns[] = {
  B00000000, // No LEDs lit
  B00000011, // Red
  B00001111, // Red + Blue
  B00111111, // Red + Blue + Yellow
  B11111111  // All LEDs
};

unsigned long lastBeep = 0;
int beepInterval = 0;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  pinMode(dataPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  myServo.attach(servoPin);
}

void loop() {
  // Measure distance
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH, 30000); // timeout to detect "no object"
  if (duration == 0) {
    distance = 1000; // treat as very far
  } else {
    distance = duration * 0.034 / 2; // cm
  }

  // LED bar logic
  int level;
  if (distance > 30) level = 0;       // no object
  else if (distance > 20 && distance < 31) level = 1;  // Red
  else if (distance > 10 && distance < 21) level = 2;  // Red + Blue
  else if (distance > 5 && distance < 11) level = 3;  // Red + Blue + Yellow
  else level = 4;                     // All LEDs

  updateShiftRegister(ledPatterns[level]);

  // === RGB LED logic ===
  if (distance > 30) {
    setRGB(0, 0, 0); // Idle color: off
  } else if (distance > 20 && distance < 31) {
    setRGB(255, 0, 0); // Red
  } else if (distance > 10 && distance < 21) {
    setRGB(0, 0, 255); // blue
  } else if (distance > 5 && distance < 11) {
    setRGB(0, 255, 0); // Green
  } else {
    setRGB(255, 0, 255); // purple
  }

  // Servo control
  if (distance > 30) {
    myServo.write(90); // STOP to save power
  } else if (distance > 20) {
    myServo.write(105); // forward
  } else if (distance > 10) {
    myServo.write(120); // faster forward
  } else if (distance > 5) {
    myServo.write(130); // even faster forward
  } else {
    myServo.write(145); // fastest forward
  }

  // Buzzer speed control
  if (distance > 30) {
    beepInterval = 0; // no beep when far
  } else if (distance > 20) {
    beepInterval = 500; // slow beep
  } else if (distance > 10) {
    beepInterval = 250; // slow beep
  } else if (distance > 5) {
    beepInterval = 150; // medium beep
  } else {
    beepInterval = 100; // fast beep
  }

  // Beep timing
  if (beepInterval > 0 && millis() - lastBeep >= (unsigned long)beepInterval) {
    tone(buzzerPin, 1000, 50); // 50ms beep
    lastBeep = millis();
  }
}

void updateShiftRegister(byte data) {
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, data);
  digitalWrite(latchPin, HIGH);
}

// Set RGB LED color
void setRGB(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}
