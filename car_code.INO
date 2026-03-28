#define ENA 9;
#define ENB 10;
#define IN1 7;
#define IN2 8;
#define IN3 5;
#define IN4 6;

#define SENSOR_LEFT A5;
#define SENSOR_MIDDLE A4;
#define SENSOR_RIGHT A3;

#define REMOTEXY_MODE__HARDSERIAL
#define REMOTEXY_SERIAL Serial
#define REMOTEXY_SERIAL_SPEED 9600

#include <RemoteXY.h>

#pragma pack(push, 1)  
uint8_t RemoteXY_CONF[] =   // 68 bytes
  { 255,4,0,0,0,61,0,19,0,0,0,0,119,2,106,200,200,84,1,1,
  3,0,2,6,7,23,52,80,5,46,18,0,2,26,31,31,79,78,0,79,
  70,70,0,5,242,43,143,143,19,29,50,50,32,2,26,31,4,83,88,7,
  86,149,26,14,48,0,2,26 };
  
struct {

  uint8_t switch_01;
  int8_t joystick_01_x; 
  int8_t joystick_01_y; 
  int8_t slider_01; 
  uint8_t connect_flag; 
} RemoteXY;   
#pragma pack(pop)

void stopMotors();
void moveForward(int speed);
void moveBackward(int speed);
void turnLeft(int speed);
void turnRight(int speed);
void trackLine();
int getSpeed();
void printSensors();

void setup() {
  RemoteXY_Init(); 

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(SENSOR_LEFT, INPUT);
  pinMode(SENSOR_MIDDLE, INPUT);
  pinMode(SENSOR_RIGHT, INPUT);

  Serial.begin(9600); }

void loop() { 
  RemoteXY_Handler();

  int speed = getSpeed();

  if (RemoteXY.switch_01 == 0) {
    trackLine();
    return;
  }

  if (RemoteXY.joystick_01_x < -50) {
    turnRight(speed);
  } else if (RemoteXY.joystick_01_x > 50) {
    turnLeft(speed);
  } else if (RemoteXY.joystick_01_y < -50) {
    moveBackward(speed);
  } else if (RemoteXY.joystick_01_y > 50) {
    moveForward(speed);
  } else {
    stopMotors();}

   printSensors();
  delay(1000); }

int getSpeed() {
  return map(RemoteXY.slider_01, 0, 100, 0, 255); }
void trackLine() {
  int leftSensor = analogRead(SENSOR_LEFT);
  int middleSensor = analogRead(SENSOR_MIDDLE);
  int rightSensor = analogRead(SENSOR_RIGHT);

  int speed = getSpeed(); 
  int blackMin = 60; 
  int blackMax = 85;

  bool isLeftBlack = (leftSensor >= blackMin && leftSensor <= blackMax);
  bool isMiddleBlack = (middleSensor >= blackMin && middleSensor <= blackMax);
  bool isRightBlack = (rightSensor >= blackMin && rightSensor <= blackMax);

  if (isMiddleBlack && !isLeftBlack && !isRightBlack) {
    moveForward(speed); 
  } else if (isLeftBlack && !isMiddleBlack) {
    turnLeft(speed); 
  } else if (isRightBlack && !isMiddleBlack) {
    turnRight(speed);
  } else {
    stopMotors(); 
  }
}
void printSensors() {
  int analogLeft = analogRead(SENSOR_LEFT);
  int analogMiddle = analogRead(SENSOR_MIDDLE);
  int analogRight = analogRead(SENSOR_RIGHT);

  Serial.println("Sensor Values:");
  Serial.print("Left Sensor -> Analog: ");
  Serial.println(analogLeft);

  Serial.print("Middle Sensor -> Analog: ");
  Serial.println(analogMiddle);

  Serial.print("Right Sensor -> Analog: ");
  Serial.println(analogRight);
  Serial.println("-----------------------------");
}
void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
void moveForward(int speed) {
  analogWrite(ENA, speed); 
  analogWrite(ENB, speed); 
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void moveBackward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}
void turnLeft(int speed) {
  analogWrite(ENA, speed / 2); 
  analogWrite(ENB, speed); 
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
void turnRight(int speed) {
  analogWrite(ENA, speed); 
  analogWrite(ENB, speed / 2); 
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}
