void colibrateGyro(){
  static uint32_t tmr;
  if (millis() - tmr >= 11) {  // таймер на 11 мс (на всякий случай)
    if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) {
      // переменные для расчёта (ypr можно вынести в глобал)
      Quaternion q;
      VectorFloat gravity;
      float euler[3];
      // расчёты
      mpu.dmpGetQuaternion(&q, fifoBuffer);
      mpu.dmpGetEuler(euler, &q);
      Serial.print("calEuler\t");
      errAngleGyro = (180-euler[0] * 180 / M_PI);
      Serial.print(errAngleGyro);//180- 
      Serial.print("\t");
      Serial.println(millis()/1000);
      tmr = millis();  // сброс таймера
    }
  }
}


void readGyro(){
  static uint32_t tmr;
  if (millis() - tmr >= 11) {  // таймер на 11 мс (на всякий случай)
    if (mpu.dmpGetCurrentFIFOPacket(fifoBuffer)) {
      // переменные для расчёта (ypr можно вынести в глобал)
      Quaternion q;
      VectorFloat gravity;
      float euler[3];
      // расчёты
      mpu.dmpGetQuaternion(&q, fifoBuffer);
      mpu.dmpGetEuler(euler, &q);
      //Serial.print("euler\t");
      angleGyro = (180-euler[0] * 180 / M_PI) - errAngleGyro;
      angleGyro = protectionAngle(angleGyro, errAngleGyro);
      //Serial.print(angleGyro);//180- 
      //Serial.println();
      tmr = millis();  // сброс таймера
      Serial.print(angleGyro);
      Serial.print("\t");
      Serial.println(errAngleGyro);
    }
  }
}


void readIR(){
  static uint32_t tmr;
  if (millis() - tmr >= 11) {  // таймер на 11 мс (на всякий случай)
    InfraredResult IRData = IRSeeker.ReadAC();
    angleIR = (IRData.Direction-5)*30;
    distanceIR = 236-IRData.Strength;
    /*Serial.print("Direction: ");
    Serial.print(angleIR);
    Serial.print(", strenght: ");
    Serial.println(distanceIR);*/
  }
}


int8_t communication(){//от -128 до 127
  int8_t message;
  if (Serial.available()) {
    message = Serial.read();
    Serial.println(message);  // печать int!
  }
  return message;
}