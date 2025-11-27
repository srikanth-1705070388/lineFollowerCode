#include<AFMotor_R4.h>

AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

const int leftSensor = 7;
const int rightSensor = 4;

int baseSpeed = 100;
int turnSpeed = 140;
void setup() {
  pinMode(leftSensor,INPUT);
  pinMode(rightSensor,INPUT);
}


void loop() {
  // put your main code here, to run repeatedly:
  bool left = digitalRead(leftSensor);
  bool right = digitalRead(rightSensor);
  if(left == HIGH && right == HIGH){forward();}
  else if(left == HIGH && right == LOW){stop();release();turnLeft();}
  else if(left == LOW && right == HIGH){stop();release();turnRight();}
  else{forwardSlow();}
  forward();
  delay(10);
}

void forward(){
  motor1.setSpeed(baseSpeed);
  motor2.setSpeed(baseSpeed);
  motor3.setSpeed(baseSpeed);
  motor4.setSpeed(baseSpeed);
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}
void backward(){
  motor1.setSpeed(baseSpeed);
  motor2.setSpeed(baseSpeed);
  motor3.setSpeed(baseSpeed);
  motor4.setSpeed(baseSpeed);
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}
void turnLeft(){
  motor1.setSpeed(turnSpeed);
  motor2.setSpeed(turnSpeed + 20);
  motor3.setSpeed(turnSpeed + 20);
  motor4.setSpeed(turnSpeed);
  motor1.run(BACKWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(BACKWARD);
}
void turnRight(){
  motor1.setSpeed(turnSpeed + 20);
  motor2.setSpeed(turnSpeed);
  motor3.setSpeed(turnSpeed);
  motor4.setSpeed(turnSpeed + 20);
  motor1.run(FORWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(FORWARD);
}
void stop(){
  motor1.run(BRAKE);
  motor2.run(BRAKE);
  motor3.run(BRAKE);
  motor4.run(BRAKE);
}
void release(){
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
void forwardSlow(){
  motor1.setSpeed(80);
  motor2.setSpeed(80);
  motor3.setSpeed(80);
  motor4.setSpeed(80);
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}