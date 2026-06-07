void stopBot() {
  analogWrite(FL_LPWM, 0); analogWrite(FL_RPWM, 0);
  analogWrite(RL_LPWM, 0); analogWrite(RL_RPWM, 0);
  analogWrite(FR_LPWM, 0); analogWrite(FR_RPWM, 0);
  analogWrite(RR_LPWM, 0); analogWrite(RR_RPWM, 0);
}


// leftSpeed and rightSpeed can be from -255 to +255
// Positive = forward, Negative = backward
void setMotorSpeed(int leftSpeed, int rightSpeed) {
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  // Left motors: FL and RL
  if (leftSpeed >= 0) {
    analogWrite(FL_LPWM, leftSpeed);
    analogWrite(RL_LPWM, leftSpeed);
    analogWrite(FL_RPWM, 0);
    analogWrite(RL_RPWM, 0);
  } 
  else {
    leftSpeed = -leftSpeed;
    analogWrite(FL_LPWM, 0);
    analogWrite(RL_LPWM, 0);
    analogWrite(FL_RPWM, leftSpeed);
    analogWrite(RL_RPWM, leftSpeed);
  }

  // Right motors: FR and RR
  if (rightSpeed >= 0) {
    analogWrite(FR_RPWM, rightSpeed);
    analogWrite(RR_RPWM, rightSpeed);
    analogWrite(FR_LPWM, 0);
    analogWrite(RR_LPWM, 0);
  } 
  else {
    rightSpeed = -rightSpeed;
    analogWrite(FR_RPWM, 0);
    analogWrite(RR_RPWM, 0);
    analogWrite(FR_LPWM, rightSpeed);
    analogWrite(RR_LPWM, rightSpeed);
  }
}
