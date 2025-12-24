void goAngle(float goAngle, float seeAngle, int speed) {//угол на который надо поехать по гироскопу, скорость
  float speedMotor1 = 0, speedMotor2 = 0;
  float err = 0, speedRotate = 0;
  err = angleGyro - seeAngle;
  speedRotate = PDcubeDriving(err);
  goAngle *= 0.017453;
  speedMotor1 = speed * cosf(0.785 + goAngle)/* + speedRotate*/; //45
  speedMotor2 = speed * cosf(2.36 + goAngle)/* - speedRotate*/;//45
  motor1.setSpeed(speedMotor1 - speedRotate);
  motor2.setSpeed(-speedMotor1 - speedRotate);
  motor3.setSpeed(speedMotor2 - speedRotate);
  motor4.setSpeed(-speedMotor2 - speedRotate);
  Serial.println(speedRotate);
  //Serial.println(speedRotate);
}

int solin(bool flag){ 
  digitalWrite(pinsolin, flag); 
}

