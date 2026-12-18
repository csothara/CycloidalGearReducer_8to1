#include <Wire.h>
#include <AccelStepper.h>

#define STEP_PIN 2
#define DIR_PIN  3

#define AS5600_ADDRESS 0x36
#define REG_ANGLE_HIGH 0x0C

AccelStepper stepper1(
  AccelStepper::DRIVER,
  STEP_PIN,
  DIR_PIN
);

// Motor
const float MAX_SPEED = 5000.0;

const unsigned long COMMAND_CYCLE_DELAY = 8000;
unsigned long lastCommandChange = 0;

// test, cycle angles
float offset = 0.0;
float angleCommandsArray[3] = {
  90.0 + offset,
  180.0 + offset,
  270.0 + offset
};

byte angleCommandIndex = 0;
float angleCommand = angleCommandsArray[angleCommandIndex];

// PID
float Kp = 150.0;
float Ki = 5.0;
float Kd = 10.0;

float error = 0.0;
float previousError = 0.0;
float integral = 0.0;

unsigned long previousPIDTime = 0;
const unsigned long PID_PERIOD = 50;

// AS5600
// -------------------------
float orientation = 0.0;
float filteredOrientation = 0.0;
bool filterInitialized = false;

const float FILTER_ALPHA = 0.3;

// -------------------------
float motorCommand = 0.0;

// Command converted for plotting: 0 to 360
float commandPlot = 180.0;

// -------------------------
// Read the AS5600 angle
// -------------------------
uint16_t readAS5600Angle() {
  Wire.beginTransmission(AS5600_ADDRESS);
  Wire.write(REG_ANGLE_HIGH);
  Wire.endTransmission(false);

  Wire.requestFrom(AS5600_ADDRESS, 2);

  if (Wire.available() == 2) {
    uint8_t highByte = Wire.read();
    uint8_t lowByte = Wire.read();

    return ((highByte << 8) | lowByte) & 0x0FFF;
  }

  return 0;
}

// Return the shortest angular error between -180° and +180°
float angularError(float targetAngle, float measuredAngle) {
  float error = targetAngle - measuredAngle;

  while (error > 180.0) {
    error -= 1.0;
  }

  while (error < -180.0) {
    error += 1.0;
  }

  return error;
}

void setup() {
  Serial.begin(115200);

  Wire.begin(); // SDA = 20  SCL = 21 on the Mega 2560

  stepper1.setMaxSpeed(MAX_SPEED);
  stepper1.setSpeed(0);

  lastCommandChange = millis();
  previousPIDTime = millis();

  // Serial.println("Time;Orientation;Setpoint;Command");
}

void loop() {
  stepper1.runSpeed();

  unsigned long currentTime = millis();

  // Cycle through the three target angles
  if (currentTime - lastCommandChange >= COMMAND_CYCLE_DELAY) {
    lastCommandChange = currentTime;

    angleCommandIndex++;

    if (angleCommandIndex >= 3) {
      angleCommandIndex = 0;
    }

    angleCommand = angleCommandsArray[angleCommandIndex];

    // Prevent excessive integral accumulation
    integral = 0.0;
  }

  // PID calculation
  if (currentTime - previousPIDTime >= PID_PERIOD) {
    float dt = (currentTime - previousPIDTime) / 1000.0;
    previousPIDTime = currentTime;

    uint16_t rawAngle = readAS5600Angle();
    float measuredAngle = rawAngle * 360.0 / 4096.0;

    if (!filterInitialized) {
      filteredOrientation = measuredAngle;
      filterInitialized = true;
    } else {
      // Shortest angular difference
      float difference = angularError(
        measuredAngle,
        filteredOrientation
      );

      // Low-pass filter
      filteredOrientation += FILTER_ALPHA * difference;

      // Keep the value within [0, 360)
      if (filteredOrientation >= 360.0) {
        filteredOrientation -= 360.0;
      }

      if (filteredOrientation < 0.0) {
        filteredOrientation += 360.0;
      }
    }

    orientation = filteredOrientation;

    // Angular error in [-180, +180]
    error = angularError(angleCommand, orientation);

    // Integral term, with limits
    integral += error * dt;
    integral = constrain(integral, -1000.0, 1000.0);

    // Derivative term
    float derivative = (error - previousError) / dt;
    previousError = error;

    // PID update
    motorCommand =
      Kp * error +
      Ki * integral +
      Kd * derivative;

    // Limit the motor command
    motorCommand = constrain(
      motorCommand,
      -MAX_SPEED,
      MAX_SPEED
    );

    stepper1.setSpeed(-motorCommand);

    // Convert for display in the range [0, 360]
    // -5000 steps/s -> 0°
    //     0 steps/s -> 180°
    // +5000 steps/s -> 360°
    commandPlot =
      ((motorCommand / MAX_SPEED) * 180.0) + 180.0;

    commandPlot = constrain(commandPlot, 0.0, 360.0);

    // Serial plot output
    // Serial.print("Time:");
    // Serial.print(currentTime);
    // Serial.print(",");

    Serial.print("Effector_Angle:");
    Serial.print(orientation, 2);
    Serial.print(",");

    Serial.print("Target_Angle:");
    Serial.print(angleCommand, 2);
    Serial.print(",");

    Serial.print("PID:");
    Serial.println(commandPlot, 2);
  }
}
