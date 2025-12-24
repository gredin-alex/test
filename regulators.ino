double PDcubeDriving(float err) {
  double u = 0;                                                  //Переменная управляющего воздействия
  u = KP * err + KD * (err - err_old) + KC * (err * err * err);  //Вычисляем управл.возд.
  err_old = err;

  return u;
}

float protectionAngle(float angle, float errAngle) {
  while (abs(angle)>180) {
    if (angle > 180) {
      errAngle += 360;
      angle = angle - 360;
    }
    if (angle < -180) {
      errAngle -= 360;
      angle = angle + 360;
    }
  }
  return angle;
}