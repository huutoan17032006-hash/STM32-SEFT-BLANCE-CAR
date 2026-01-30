/* ECE100 - Exploring Electrical & Electronic Engineering
   2024-2025 Quarter 2
   Composed by LAT
   Reference DTH
*/
int debug_servo = false;

#include <Servo.h>
#include <NoDelay.h>

void choose_logic();  //Must declare function before noDelay, function can not take arguments

noDelay noDelay_choose_logic(200, choose_logic);  //Creats a noDelay varible set to 1000ms, will call ledBlink function

#define SW1 7
#define SW2 7
#define SW3 12
#define BUZZER 9

// Khai báo chân kết nối
#define DIR1 2
#define PWM1 3 //(công suất động cơ )
#define DIR3 4
#define PWM3 5
#define LED 13

#define DIR_LEFT DIR3
#define PWM_LEFT PWM3
#define DIR_RIGHT DIR1
#define PWM_RIGHT PWM1

#define ServoPin 6
Servo myServo;

int angle;

int sensorPins[8];
int sensorValues[8] = { 0 };
int sensorValuesDigital[8] = { 0 };

int whiteCalibration[8][5];
int ThresholdWhite[8] = { 0 };

int blackCalibration[8][5];
int ThresholdBlack[8] = { 0 };



void readSensors() {
  for (int i = 0; i < 8; i++) {
    sensorValues[i] = analogRead(i);
  }
}

void storeSensorValues(int pressCount, int calibrationArray[8][5]) {
  for (int i = 0; i < 8; i++) {
    calibrationArray[i][pressCount] = sensorValues[i];
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(" Value: ");
    Serial.println(sensorValues[i]);
  }
}
// --------------------------------
// White Threshold Calib
// --------------------------------
void white_threshold_calibration() {
  Serial.println();
  Serial.println("Press SW1 to enter White calibration mode.");

  while (digitalRead(SW1) == HIGH) {
  }
  delay(1500);
  Serial.println("Press SW1 5 times to start white calibration.");
  int pressCount = 0;

  while (pressCount < 5) {
    if (digitalRead(SW1) == LOW) {
      delay(200);
      readSensors();
      storeSensorValues(pressCount, whiteCalibration);
      Serial.print("SW1 pressed: Calibration round ");
      Serial.println(pressCount + 1);
      pressCount++;
    }
  }

  for (int i = 0; i < 8; i++) {
    int minValue = whiteCalibration[i][0];
    int maxValue = whiteCalibration[i][0];

    for (int j = 1; j < 5; j++) {
      if (whiteCalibration[i][j] < minValue) {
        minValue = whiteCalibration[i][j];
      }
      if (whiteCalibration[i][j] > maxValue) {
        maxValue = whiteCalibration[i][j];
      }
    }

    ThresholdWhite[i] = minValue;
  }

  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(300);
    digitalWrite(BUZZER, LOW);
    delay(300);
  }

  Serial.println("*** White Calibration Complete! Thresholds: ***");
  for (int i = 0; i < 8; i++) {
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(" Threshold: ");
    Serial.println(ThresholdWhite[i]);
  }
}

// --------------------------------
// Black Threshold Calib
// --------------------------------
void black_threshold_calibration() {
  Serial.println();
  Serial.println("Press SW2 to enter White calibration mode.");

  while (digitalRead(SW2) == HIGH) {
  }
  delay(1500);
  Serial.println("Press SW2 5 times to start white calibration.");
  int pressCount = 0;

  while (pressCount < 5) {
    if (digitalRead(SW2) == LOW) {
      delay(200);
      readSensors();
      storeSensorValues(pressCount, whiteCalibration);
      Serial.print("SW2 pressed: Calibration round ");
      Serial.println(pressCount + 1);
      pressCount++;
    }
  }

  for (int i = 0; i < 8; i++) {
    int minValue = blackCalibration[i][0];
    int maxValue = blackCalibration[i][0];

    for (int j = 1; j < 5; j++) {
      if (blackCalibration[i][j] < minValue) {
        minValue = blackCalibration[i][j];
      }
      if (blackCalibration[i][j] > maxValue) {
        maxValue = blackCalibration[i][j];
      }
    }

    ThresholdBlack[i] = maxValue;
  }

  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(300);
    digitalWrite(BUZZER, LOW);
    delay(300);
  }

  Serial.println("*** Black Calibration Complete! Thresholds: ***");
  for (int i = 0; i < 8; i++) {
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(" Threshold: ");
    Serial.println(ThresholdBlack[i]);
  }
}

void sensor_conversion() {



  // Reference: Slide 25
  for (int i = 0; i < 8; i++) {
    // Serial.print("Sensor ");
    // Serial.print(i);
    // Serial.print("= ");
    // Serial.print(sensorValues[i]);

    // Serial.print("   Thres ");
    // Serial.print(i);
    // Serial.print("= ");
    // Serial.println(ThresholdWhite[i]);

    if (sensorValues[i] < (ThresholdWhite[i] - 50)) {  // 50 ??????
      sensorValuesDigital[i] = 0;
    } else {
      sensorValuesDigital[i] = 1;
    }
  }
  // Serial.print("Sensor Digital: ");
  // for (int i = 0; i < 8; i++) {
  //   Serial.print(sensorValuesDigital[i]);
  //   Serial.print(" ");
  // }
  //   Serial.println("");
}
void setup() {
  Serial.begin(9600);

  xoay_servo(50);
  myServo.attach(ServoPin);

  pinMode(PWM1, OUTPUT);
  pinMode(DIR1, OUTPUT);
  pinMode(PWM3, OUTPUT);
  pinMode(DIR3, OUTPUT);

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);

  for (int i = 0; i < 10; i++) {
    digitalWrite(LED, !digitalRead(LED));
    delay(100);
  }

  white_threshold_calibration();
}
// ----------------------
// Logic Cases
// ----------------------
int CCASE = 0;
const int CCENTER = 1;
const int SLRIGHT = 2;
const int SIRIGHT = 3;
const int SLLEFT = 4;
const int SILEFT = 5;


void choose_logic() {

  if ((sensorValuesDigital[0] == 0) &&  // Sensor 1
      (sensorValuesDigital[1] == 0) &&  // Sensor 2
      (sensorValuesDigital[2] == 0) &&  // Sensor 3
      (sensorValuesDigital[3] == 1) &&  // Sensor 4
      (sensorValuesDigital[4] == 1) &&  // Sensor 5
      (sensorValuesDigital[5] == 0) &&  // Sensor 6
      (sensorValuesDigital[6] == 0) &&  // Sensor 7
      (sensorValuesDigital[7] == 0))    // Sensor 8
  {
    CCASE = CCENTER;
  } else if ((sensorValuesDigital[0] == 0) &&  // Sensor 1
             (sensorValuesDigital[1] == 1) &&  // Sensor 2
             (sensorValuesDigital[2] == 1) &&  // Sensor 3
             (sensorValuesDigital[3] == 0) &&  // Sensor 4
             (sensorValuesDigital[4] == 0) &&  // Sensor 5
             (sensorValuesDigital[5] == 0) &&  // Sensor 6
             (sensorValuesDigital[6] == 0) &&  // Sensor 7
             (sensorValuesDigital[7] == 0))    // Sensor 8
  {
    CCASE = SLRIGHT;
  } else if ((sensorValuesDigital[0] == 1) &&  // Sensor 1
             (sensorValuesDigital[1] == 0) &&  // Sensor 2
             (sensorValuesDigital[2] == 0) &&  // Sensor 3
             (sensorValuesDigital[3] == 0) &&  // Sensor 4
             (sensorValuesDigital[4] == 0) &&  // Sensor 5
             (sensorValuesDigital[5] == 0) &&  // Sensor 6
             (sensorValuesDigital[6] == 0) &&  // Sensor 7
             (sensorValuesDigital[7] == 0))    // Sensor 8
  {
    CCASE = SIRIGHT;
  } else if ((sensorValuesDigital[0] == 0) &&  // Sensor 1
             (sensorValuesDigital[1] == 0) &&  // Sensor 2
             (sensorValuesDigital[2] == 0) &&  // Sensor 3
             (sensorValuesDigital[3] == 0) &&  // Sensor 4
             (sensorValuesDigital[4] == 0) &&  // Sensor 5
             (sensorValuesDigital[5] == 1) &&  // Sensor 6
             (sensorValuesDigital[6] == 1) &&  // Sensor 7
             (sensorValuesDigital[7] == 0))    // Sensor 8
  {
    CCASE = SLLEFT;
  } else if ((sensorValuesDigital[0] == 0) &&  // Sensor 1
             (sensorValuesDigital[1] == 0) &&  // Sensor 2
             (sensorValuesDigital[2] == 0) &&  // Sensor 3
             (sensorValuesDigital[3] == 0) &&  // Sensor 4
             (sensorValuesDigital[4] == 0) &&  // Sensor 5
             (sensorValuesDigital[5] == 0) &&  // Sensor 6
             (sensorValuesDigital[6] == 0) &&  // Sensor 7
             (sensorValuesDigital[7] == 1))    // Sensor 8
  {
    CCASE = SILEFT;
  }

  Serial.print("Case: ");
  Serial.println(CCASE);

  switch (CCASE) {
    // delay(500);
    case CCENTER:
      // Di Thang
      steer_center();
      break;
    case SLRIGHT:
      // Di qua Trai it
      steer_left_slight();
      break;
    case SIRIGHT:
      // Di qua Trai nhieu
      steer_left_significant();
      break;
    case SLLEFT:
      // Di qua Phai it
      steer_right_slight();
      break;
    case SILEFT:
      // Di qua Phai nhieu
      steer_right_significant();
      break;
    default:
      // statements
      break;
  }
}

// ----------------------
// Servo Control
// ----------------------
void xoay_servo(int angle) {
  // Reference: Slide 9 -> Goc Xoay Servo
  int map_angle = 0;
  //----------------------------------------
  // if (angle >= 0 && angle <= 180) {
  //   myServo.write(angle);  // Điều khiển servo đến góc nhập vào
  //   Serial.print("Servo moved to Angle: ");
  //   Serial.println(angle);
  // } else {
  //   // Serial.println("Angle is incorrect, please input from 0 - 180.");
  // }
  //----------------------------------------
  if (angle >= 0 && angle <= 100) {
    map_angle = map(angle, 0, 100, 100, 80);  // 110 70
    myServo.write(map_angle);                 // Điều khiển servo đến góc nhập vào
    if (debug_servo == true) {
      Serial.print("Servo moved to Angle: ");
      Serial.println(map_angle);
    }
  } else {
    // Serial.println("Angle is incorrect, please input from 0 - 180.");
  }
  // 83 o giua
}

void steer_center() {
  xoay_servo(50);
}
void steer_right_significant() {
  xoay_servo(100);
}
void steer_right_slight() {
  xoay_servo(75);
}
void steer_left_significant() {
  xoay_servo(0);
}
void steer_left_slight() {
  xoay_servo(25);
}
// ----------------------
// DC Motor Control
// ----------------------
void BanhTrai_Forward(int speed) {
  digitalWrite(DIR_LEFT, HIGH);
  analogWrite(PWM_LEFT, speed);
}
void BanhTrai_Backward(int speed) {
  digitalWrite(DIR_LEFT, LOW);
  analogWrite(PWM_LEFT, speed);
}
void BanhPhai_Forward(int speed) {
  digitalWrite(DIR_RIGHT, HIGH);
  analogWrite(PWM_RIGHT, speed);
}
void BanhPhai_Backward(int speed) {
  digitalWrite(DIR_RIGHT, LOW);
  analogWrite(PWM_RIGHT, speed);
}

void BanhTraiPhaiStop() {
  analogWrite(PWM_LEFT, 0);
  analogWrite(PWM_RIGHT, 0);
}

void BanhTraiPhaiForward(int speed) {
  digitalWrite(DIR_LEFT, HIGH);
  analogWrite(PWM_LEFT, speed);

  digitalWrite(DIR_RIGHT, HIGH);
  analogWrite(PWM_RIGHT, speed);
}

void queo_trai(int speed) {
  BanhTrai_Forward(0);
  BanhPhai_Forward(speed);
}
void loop() {
  // Reference: Slide 19
  readSensors();
  sensor_conversion();
  
  noDelay_choose_logic.update();

  BanhTraiPhaiForward(30);

  // Logic

  // choose_logic();
}
