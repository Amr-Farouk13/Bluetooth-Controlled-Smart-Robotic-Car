#include <Wire.h>
#include <Adafruit_INA219.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <SoftwareSerial.h>

Adafruit_INA219 ina219;
Adafruit_MPU6050 mpu;

// HC-05 Bluetooth connection (RX, TX)
// Arduino pin 5 receives from HC-05 TX; Arduino pin 6 transmits to HC-05 RX.
SoftwareSerial BT(5, 6);

float voltageReading = 0.0;
float currentReading = 0.0;
float pitch = 0.0;
float roll = 0.0;

//Motor A
const int dirA1 = 2;
const int dirA2 = 3;
const int pwmA = 9;

//Motor B
const int dirB1 = 4;
const int dirB2 = 7;
const int pwmB = 10;

//LEDs
const int ledR = 13;
const int ledB = 12;
const int ledG = 8;

int speed = 0; 
int speedLevel = 0; 
String inputString = "";
String currentCommand = "S";

//MOVEMENT FUNCTIONS
void forward(){
  digitalWrite(dirA1, HIGH);
  digitalWrite(dirA2, LOW);
  digitalWrite(dirB1, HIGH);
  digitalWrite(dirB2, LOW);
  analogWrite(pwmA, speed);
  analogWrite(pwmB, speed);
  currentCommand = "F";
}

void backwards(){
  digitalWrite(dirA1, LOW);
  digitalWrite(dirA2, HIGH);
  digitalWrite(dirB1, LOW);
  digitalWrite(dirB2, HIGH);
  analogWrite(pwmA, speed);
  analogWrite(pwmB, speed);
  currentCommand = "B";
}

void turnLeft(){
  digitalWrite(dirA1, HIGH);
  digitalWrite(dirA2, LOW);
  digitalWrite(dirB1, LOW);
  digitalWrite(dirB2, LOW);
  analogWrite(pwmA, speed);
  analogWrite(pwmB, 0);
  currentCommand = "L";
}

void turnRight(){
  digitalWrite(dirA1, LOW);
  digitalWrite(dirA2, LOW);
  digitalWrite(dirB1, HIGH);
  digitalWrite(dirB2, LOW);
  analogWrite(pwmA, 0);
  analogWrite(pwmB, speed);
  currentCommand = "R";
}

void stop(){
  digitalWrite(dirA1, LOW);
  digitalWrite(dirA2, LOW);
  digitalWrite(dirB1, LOW);
  digitalWrite(dirB2, LOW);
  analogWrite(pwmA, 0);
  analogWrite(pwmB, 0);
  currentCommand = "S";
}

//SPEED CONTROL
void speedControl(int newSpeedLevel){
  speedLevel = newSpeedLevel;
  speed = map(speedLevel, 0, 9, 0, 255);
  Serial.print("Speed adjusted to: ");
  Serial.println(speed);

  if (currentCommand == "F") {forward();} 
  else if (currentCommand == "B") {backwards();} 
  else if (currentCommand == "L") {turnLeft();} 
  else if (currentCommand == "R") {turnRight();} 
}

//MOVEMENT COMMANDS
void commands(String cmd){
  if (cmd == "F") {
    forward();
    Serial.println("Forward");
  }
  else if (cmd == "B") {
    backwards();
    Serial.println("Backward");
  }
  else if (cmd == "L") {
    turnLeft();
    Serial.println("Left");
  }
  else if (cmd == "R") {
    turnRight();
    Serial.println("Right");
  }
  else if (cmd == "S") {
    stop();
    Serial.println("Stop");
  }
  else if (cmd.toInt() >= 0 && cmd.toInt() <= 9 && isDigit(cmd[0])) {
    speedLevel = cmd.toInt();                 // save speed level
    speed = map(speedLevel, 0, 9, 0, 255);    // map to PWM value
    Serial.print("Speed set to ");
    Serial.println(speedLevel);
  }
  else {
    Serial.print("Invalid: ");
    Serial.println(cmd);
  }
}

void LEDs(){
  // LED indication based on speed level
  if (speedLevel <= 3) {
    digitalWrite(ledG, HIGH);
    digitalWrite(ledB, LOW);
    digitalWrite(ledR, LOW);
  }
  else if (speedLevel <= 5) {
    digitalWrite(ledB, HIGH);
    digitalWrite(ledG, LOW);
    digitalWrite(ledR, LOW);
  }
  else if (speedLevel <= 9) {
    digitalWrite(ledR, HIGH);
    digitalWrite(ledG, LOW);
    digitalWrite(ledB, LOW);
  }
}

void SENSORS(){
  //Reading from the INA219 sensor
  voltageReading = ina219.getBusVoltage_V();
  currentReading = ina219.getCurrent_mA() / 1000.0;

  //Reading from the MPU6050 sensor
  sensors_event_t a,g, temp;
  mpu.getEvent(&a, &g, &temp);

  //Accelerometer readings
  float x = a.acceleration.x;
  float y = a.acceleration.y;
  float z = a.acceleration.z;

  //Calculating pitch & roll
  float pitch = (atan2(ny, sqrt(x * x + z * z))) * 180.0 / PI; 
  float roll = -(atan2(x,z)) * 180.0 / PI;

  // Print sensor data
  Serial.print("V=");
  Serial.print(voltageReading);
  Serial.print("V | I=");
  Serial.print(currentReading);
  Serial.print("A | Pitch=");
  Serial.print(pitch);
  Serial.print("° | Roll=");
  Serial.print(roll);
  Serial.println("°");
}

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(dirA1, OUTPUT);
  pinMode(dirA2, OUTPUT);
  pinMode(pwmA, OUTPUT);
  pinMode(dirB1, OUTPUT);
  pinMode(dirB2, OUTPUT);
  pinMode(pwmB, OUTPUT);

  pinMode(ledR, OUTPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledB, OUTPUT);

  Wire.begin();

  //INA219 INITIALIZATION
  if(!ina219.begin()){
    Serial.println("Failed to find INA219 chip.");
    while(1){
      delay(10);
    }
  }
  Serial.println("INA219 Sensor found.");

  //MPU6050 INTITIALIZATION
  if(!mpu.begin()){
    Serial.println("Failed to find MPU6050 chip.");
    while(1) {
      delay(10);
    }
  }
  Serial.println("MPU6050 Sensor found.");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("Sensor setup complete.");
  delay(100);

  Serial.print("Default speed set to: ");
  Serial.println(speedLevel);
  Serial.println("Ready? Type: F, B, L, R, or S to control movement. Or a number to control speed.");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    commands(cmd);   // process command
  }

  // Check Bluetooth commands using the same existing command logic
  if (BT.available()) {
    String cmd = BT.readStringUntil('\n');
    cmd.trim();
    commands(cmd);
  }

  SENSORS();

  // Send live readings to the Bluetooth application in the existing data format
  BT.print(speedLevel);
  BT.print("||");
  BT.print(voltageReading);
  BT.print("||");
  BT.print(currentReading);
  BT.print("||(");
  BT.print(pitch);
  BT.print(",");
  BT.print(roll);
  BT.println(")");

  LEDs();

  delay(100);
}