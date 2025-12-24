void goToBall(int speed){
  goAngle(angleIR, angleIR + angleGyro, speed);
  Serial.print(angleIR);
  Serial.print("\t");
  Serial.print(angleIR + angleGyro);
  Serial.print("\t");
  Serial.println(angleGyro);
}