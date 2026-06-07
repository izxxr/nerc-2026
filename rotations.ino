// Rotation using side sensors
int ROTATE_SPEED = 170;
int ROTATE_SLOW_SPEED = 80;
int ROTATION_TIMEOUT = 4000;
int ROTATION_BRAKE_TIME = 40;

void rotateRight(int speed) {
  setMotorSpeed(speed, -speed);
}

void rotateLeft(int speed) {
  setMotorSpeed(-speed, speed);
}

void brakeRotation(int direction) {
  /*
    direction = -1 means robot was rotating left
    direction =  1 means robot was rotating right

    To brake, briefly rotate in the opposite direction.
  */

  if (direction < 0) {
    // Was rotating left, brake right
    rotateRight(ROTATE_SLOW_SPEED);
  } 
  else {
    // Was rotating right, brake left
    rotateLeft(ROTATE_SLOW_SPEED);
  }

  delay(ROTATION_BRAKE_TIME);
  stopBot();
}

void rotateLeft90() {
  rotateUsingSideSensors(-1, 1);
}

void rotateRight90() {
  rotateUsingSideSensors(1, 1);
}

void rotateLeft180() {
  rotateUsingSideSensors(-1, 2);
}

void rotateRight180() {
  rotateUsingSideSensors(1, 2);
}


void alignSideSensorsBeforeRotation() {
  unsigned long startTime = millis();

  int ALIGN_SPEED = 60;
  int ALIGN_TIMEOUT = 1200;

  while (!sideSensorsOnLine(true, CROSS_JUNCTION)) {
    int lx = digitalRead(LX_IR);
    int rx = digitalRead(RX_IR);

    if (lx == BLACK && rx == WHITE) {
      // One side has reached the line, other has not.
      // Try a small correction.
      (phase == 2) ? rotateRight(ALIGN_SPEED) : rotateLeft(ALIGN_SPEED);
    }
    else if (lx == WHITE && rx == BLACK) {
      // Opposite side has reached the line.
      (phase == 2) ? rotateLeft(ALIGN_SPEED) : rotateRight(ALIGN_SPEED);
    }
    else {
      // Both are white: likely overshot or not centered.
      // Move backward very slowly to search for the junction line again.
      setMotorSpeed(-60, -60);
    }

    if (millis() - startTime > ALIGN_TIMEOUT) {
      Serial.println("PRE-ROTATION ALIGNMENT TIMEOUT");
      break;
    }
  }

  stopBot();
  delay(100);
}


void leaveCurrentAxisBeforeRotation(int direction) {
  unsigned long startTime = millis();

  int CLEAR_SPEED = 90;
  int CLEAR_TIMEOUT = 1200;

  // First, if either side sensor is on line, rotate until both are white.
  while (sideSensorsOnLine(false, CROSS_JUNCTION)) {
    if (direction < 0) {
      rotateLeft(CLEAR_SPEED);
    } else {
      rotateRight(CLEAR_SPEED);
    }

    if (millis() - startTime > CLEAR_TIMEOUT) {
      Serial.println("CLEAR OLD AXIS TIMEOUT");
      break;
    }
  }

  // Extra tiny clearance so we do not instantly re-detect the same line edge.
  unsigned long clearStart = millis();
  while (millis() - clearStart < 120) {
    if (direction < 0) {
      rotateLeft(CLEAR_SPEED);
    } else {
      rotateRight(CLEAR_SPEED);
    }
  }

  stopBot();
  delay(50);
}


void rotateUsingSideSensors(int direction, int requiredHits) {
  /*
    direction:
      -1 = rotate left
       1 = rotate right

    requiredHits:
      1 = 90 degree turn
      2 = 180 degree turn

    Assumption:
    The robot starts centered on a junction.
    LX/RX may already be on the current line, so first we leave
    the current line, then count the next detected line axis.
  */

  unsigned long startTime = millis();

  int hits = 0;

  // Make sure rotation starts from a stable centered state
  alignSideSensorsBeforeRotation();

  // Make sure the old junction line is fully cleared
  leaveCurrentAxisBeforeRotation(direction);

  bool wasOnAxis = false;

  // Step 2: rotate slowly and count new line axes
  while (hits < requiredHits) {
    if (direction < 0) {
      rotateLeft(ROTATE_SLOW_SPEED);
    } 
    else {
      rotateRight(ROTATE_SLOW_SPEED);
    }

    bool currentlyOnAxis = sideSensorsOnLine(false, CROSS_JUNCTION);

    if (currentlyOnAxis && !wasOnAxis) {
      hits++;

      Serial.print("ROTATION AXIS HIT: ");
      Serial.println(hits);

      stopBot();

      if (hits >= requiredHits) {
        // brakeRotation(direction);
        stopBot();
        delay(150);
        return;
      }

      // For 180-degree rotation, clear this intermediate axis
      leaveCurrentAxisBeforeRotation(direction);
      wasOnAxis = false;
    }

    wasOnAxis = currentlyOnAxis;

    if (millis() - startTime > ROTATION_TIMEOUT) {
      Serial.println("ROTATION TIMEOUT");
      stopBot();
      return;
    }
  }

  stopBot();
  delay(150);
}
