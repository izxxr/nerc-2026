int RAMP_CENTERING_SPEED = 120;
int RAMP_CENTERING_TIMEOUT = 2000;


bool isHorizontalLineDetected() {
  int l2 = digitalRead(L2_IR);
  int l1 = digitalRead(L1_IR);
  int c  = digitalRead(C_IR);
  int r1 = digitalRead(R1_IR);
  int r2 = digitalRead(R2_IR);

  int sensorCount = l2 + l1 + c + r1 + r2;

  // Full horizontal line: most front sensors see black
  return sensorCount >= 4;
}


void moveStraightNoLine(int speed) {
  setMotorSpeed(speed, speed);
}


bool driveUntilHorizontalLine(int speed, unsigned long ignoreTime, unsigned long timeout, int times) {
  unsigned long startTime = millis();
  int lines = 0;
  bool wasOnLine = false;

  while (true) {
    moveStraightNoLine(speed);

    unsigned long elapsed = millis() - startTime;
    bool detected = isHorizontalLineDetected();

    if (elapsed > ignoreTime && detected && !wasOnLine) {
      lines++;
      wasOnLine = true;

      if (lines >= times) {
        return true;
      }
    }

    if (!detected) {
      wasOnLine = false;
    }

    if (elapsed > timeout) {
      stopBot();
      Serial.println("HORIZONTAL LINE TIMEOUT");
      return false;
    }
  }
}


void centerOnHorizontalLineUsingSideSensors() {
  unsigned long startTime = millis();

  while (!sideSensorsOnLine(true, CROSS_JUNCTION)) {
    moveStraightNoLine(RAMP_CENTERING_SPEED);

    if (millis() - startTime > RAMP_CENTERING_TIMEOUT) {
      Serial.println("HORIZONTAL CENTERING TIMEOUT");
      break;
    }
  }

  stopBot();
  delay(150);
}

