#include <Servo.h>

Servo servos[6];

int servoPins[6] = {2, 3, 4, 5, 6, 7};
int currentAngle[6] = {90, 90, 90, 90, 90, 90};

const int trigPin = 8;
const int echoPin = 9;

const float minDistance = 15.0;
const float maxDistance = 18.0;
const int requiredDetections = 4;

const int stepSize = 3;
const int stepDelay = 100;
const int movementGap = 1500;

int detectionCount = 0;
bool taskCompleted = false;


// ===================================
// SERVO MOVEMENT FUNCTION
// ===================================

void moveServo(int servoNumber, int target) {

  // Block all movement commands for Servo 2
  if (servoNumber == 2) {
    return;
  }

  int i = servoNumber - 1;

  // Smooth movement for servos 1, 3 and 5
  if (servoNumber == 1 ||
      servoNumber == 3 ||
      servoNumber == 5) {

    while (currentAngle[i] != target) {

      if (currentAngle[i] < target) {

        currentAngle[i] += stepSize;

        if (currentAngle[i] > target) {
          currentAngle[i] = target;
        }

      } else {

        currentAngle[i] -= stepSize;

        if (currentAngle[i] < target) {
          currentAngle[i] = target;
        }
      }

      servos[i].write(currentAngle[i]);
      delay(stepDelay);
    }

  } else {

    // Normal movement for servos 4 and 6
    servos[i].write(target);
    currentAngle[i] = target;
  }

  Serial.print("Servo ");
  Serial.print(servoNumber);
  Serial.print(" -> ");
  Serial.println(target);

  delay(movementGap);
}


// ===================================
// ULTRASONIC SENSOR
// ===================================

float getDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}


// ===================================
// PICK AND PLACE SEQUENCE
// ===================================

void pickAndPlace() {

  // STEP 1: Pickup position

  Serial.println("STEP 1: Pickup position");

  moveServo(1, 125);
  moveServo(5, 25);
  moveServo(3, 145);
  moveServo(4, 90);
  moveServo(6, 130);

  delay(1000);


  // STEP 2: Hold the box

  Serial.println("STEP 2: Box held");

  moveServo(5, 15);

  delay(1000);


  // STEP 3: Move to destination

  Serial.println("STEP 3: Moving to destination");

  moveServo(1, 10);

  // Servo 2 movement removed

  moveServo(3, 120);
  moveServo(4, 90);
  moveServo(6, 130);

  delay(1000);


  // STEP 4: Drop the box

  Serial.println("STEP 4: Dropping box");

  moveServo(6, 110);

  delay(1000);


  // STEP 5: Stop and hold position

  Serial.println("TASK COMPLETED");

  taskCompleted = true;
}


// ===================================
// SETUP
// ===================================

void setup() {

  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  for (int i = 0; i < 6; i++) {

    servos[i].write(90);
    servos[i].attach(servoPins[i]);

    delay(500);
  }

  delay(2000);

  Serial.println("Robot ready");
  Serial.println("Servo 2 fixed at 90 degrees");
  Serial.println("Waiting for object at 15-18 cm");
}


// ===================================
// MAIN LOOP
// ===================================

void loop() {

  if (taskCompleted) {
    return;
  }

  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance >= minDistance &&
      distance <= maxDistance) {

    detectionCount++;

    Serial.print("Detection count: ");
    Serial.print(detectionCount);
    Serial.println("/4");

  } else {

    detectionCount = 0;

    Serial.println("Object outside range. Count reset.");
  }

  if (detectionCount >= requiredDetections) {

    Serial.println("Object confirmed!");
    Serial.println("Starting robotic arm");

    pickAndPlace();
  }

  delay(300);
}
