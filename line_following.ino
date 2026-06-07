// Line following tuning
int BASE_SPEED = 200;
int MAX_SPEED = 255;
int TURN_SPEED = 170;
int Kp = 45;


// Centering
// Centering using side sensors
int CENTERING_SPEED = 120;
int CENTERING_TIMEOUT = 2000;

int lastError = 0;

int calculateLineError(int l2, int l1, int c, int r1, int r2) {
  int sensorCount = l2 + l1 + c + r1 + r2;

  if (sensorCount == 0) {
    return lastError;
  }

  return ((l2 * -2) + (l1 * -1) + (c * 0) + (r1 * 1) + (r2 * 2)) / sensorCount;
}


void followLineStep(int speed) {
  int l2 = digitalRead(L2_IR);
  int l1 = digitalRead(L1_IR);
  int c  = digitalRead(C_IR);
  int r1 = digitalRead(R1_IR);
  int r2 = digitalRead(R2_IR);

  int sensorCount = l2 + l1 + c + r1 + r2;

  if (sensorCount > 0) {
    int error = calculateLineError(l2, l1, c, r1, r2);

    lastError = error;

    int correction = Kp * error;

    int leftSpeed = speed + correction;
    int rightSpeed = speed - correction;

    leftSpeed = constrain(leftSpeed, 0, MAX_SPEED);
    rightSpeed = constrain(rightSpeed, 0, MAX_SPEED);

    setMotorSpeed(leftSpeed, rightSpeed);
  } 
  else {
    // If line is lost, recover using last known error
    if (lastError < 0) {
      setMotorSpeed(-TURN_SPEED, TURN_SPEED);
    } 
    else if (lastError > 0) {
      setMotorSpeed(TURN_SPEED, -TURN_SPEED);
    } 
    else {
      setMotorSpeed(speed, speed);
    }
  }
}


bool isCrossJunctionDetected(int l2, int l1, int c, int r1, int r2) {
  int sensorCount = l2 + l1 + c + r1 + r2;

  if (sensorCount >= 4) {
    return true;
  }

  if (l1 == BLACK && c == BLACK && r1 == BLACK) {
    return true;
  }

  return false;
}

// bool isLeftSideJunctionDetected(int l2, int l1, int c, int r1, int r2) {
//   /*
//     Detect left-side junction early.

//     Typical left-side junction patterns:
//       1 0 1 0 0
//       1 1 1 0 0
//       1 1 0 0 0

//     We require L2 black because it is the extreme left sensor.
//     We also require the right side to be mostly white to avoid confusing it
//     with a full cross junction.
//   */

//   int leftSideCount = l2 + l1 + c;
//   int rightSide = r1 + r2;

//   // bool leftEdgeBlack = (l2 == BLACK);
//   // bool rightSideClear = (r1 == WHITE && r2 == WHITE);

//   // Serial.print("Left edge black: "); Serial.print(leftEdgeBlack); Serial.print(" ");
//   // Serial.print("Right side white: "); Serial.println(rightSideClear);

//   bool detected = (leftSideCount >= 2) && (rightSide <= 1);

//   if (detected) {
//     Serial.println("Debug - Detected Left Junction");
//   }

//   return detected;
// }


bool isLeftSideJunctionDetected(int l2, int l1, int c, int r1, int r2) {
  /*
    Left-side junction phase only.

    We detect the side branch when the extreme-left sensor L2 sees black
    while the bot is still generally following the main path.

    This is less dependent on L1/C also being black at the exact same instant.
  */

  bool leftBranchSeen = (l2 == BLACK);

  // At least one of L1/C/R1 should still see the main line,
  // otherwise L2 alone may just be noise or edge drift.
  bool mainLineStillSeen = (l1 == BLACK || c == BLACK || r1 == BLACK);

  // Rightmost sensor should not be black, otherwise pattern is too wide/noisy.
  bool notFullWideLine = (r2 == WHITE);

  bool detected = leftBranchSeen && mainLineStillSeen && notFullWideLine;

  // if (detected) {
  //   Serial.println("Debug - Detected Left Junction");
  // }

  return detected;
}


bool isRightSideJunctionDetected(int l2, int l1, int c, int r1, int r2) {
  bool rightEdgeBlack = (r2 == BLACK);
  bool leftSideClear = (l1 == WHITE && l2 == WHITE);

  return rightEdgeBlack && leftSideClear;
}

bool isJunctionByMode(int l2, int l1, int c, int r1, int r2, JunctionMode mode) {
  if (mode == CROSS_JUNCTION) {
    return isCrossJunctionDetected(l2, l1, c, r1, r2);
  }

  if (mode == LEFT_SIDE_JUNCTION) {
    return isLeftSideJunctionDetected(l2, l1, c, r1, r2);
  }

  if (mode == RIGHT_SIDE_JUNCTION) {
    return isRightSideJunctionDetected(l2, l1, c, r1, r2);
  }

  if (mode == ANY_SIDE_JUNCTION) {
    return isCrossJunctionDetected(l2, l1, c, r1, r2) ||
           isLeftSideJunctionDetected(l2, l1, c, r1, r2) ||
           isRightSideJunctionDetected(l2, l1, c, r1, r2);
  }

  return false;
}

bool sideSensorsOnLine(bool strict, JunctionMode mode) {
  int lx = digitalRead(LX_IR);
  int rx = digitalRead(RX_IR);

  Serial.print(lx); Serial.print(" "); Serial.println(rx);

  if (mode == CROSS_JUNCTION) {
    return strict ? (lx == BLACK && rx == BLACK) : (lx == BLACK || rx == BLACK);
  }
  else if (mode == LEFT_SIDE_JUNCTION) {
    return rx == BLACK;
  }
  else if (mode == RIGHT_SIDE_JUNCTION) {
    return lx == BLACK;
  } else {
    return false; 
  }
}


void centerOnJunctionUsingSideSensors(JunctionMode mode) {
  unsigned long startTime = millis();

  /*
    Front sensors have detected the target junction.
    Now move forward until LX and RX detect the junction line.

    Important:
    This still follows the line while centering.
    It does not blindly move forward.
  */

  while (!sideSensorsOnLine(true, mode)) {
    followLineStep(CENTERING_SPEED);

    if (millis() - startTime > CENTERING_TIMEOUT) {
      Serial.println("CENTERING TIMEOUT");
      break;
    }
  }

  stopBot();
  delay(150);
}


bool followJunctions(int targetJunctions, bool center, JunctionMode mode) {
  static int junctions = 0;
  static bool wasOnJunction = false;

  int l2 = digitalRead(L2_IR);
  int l1 = digitalRead(L1_IR);
  int c  = digitalRead(C_IR);
  int r1 = digitalRead(R1_IR);
  int r2 = digitalRead(R2_IR);

  bool isJunction = isJunctionByMode(l2, l1, c, r1, r2, mode);

  if (isJunction) {
    if (!wasOnJunction) {
      junctions++;

      Serial.print("NEW JUNCTION COUNTED: ");
      Serial.println(junctions);

      // Check target immediately after counting
      if (junctions >= targetJunctions) {
        Serial.println("TARGET JUNCTION REACHED");

        wasOnJunction = true;
        stopBot();

        if (center) {
          Serial.println("CENTERING ON JUNCTION");
          centerOnJunctionUsingSideSensors(mode);
          Serial.println("CENTERED ON JUNCTION");
        }
        // Reset junction count for next use,
        // but keep wasOnJunction true because physically we may still be on it.
        junctions = 0;
        lastError = 0;

        return true;
      }
    }

    wasOnJunction = true;

    // Non-target junction: keep moving forward
    setMotorSpeed(BASE_SPEED, BASE_SPEED);
    lastError = 0;

    return false;
  }

  // Only unlock next junction count after actually leaving junction
  wasOnJunction = false;

  followLineStep(BASE_SPEED);

  // Serial.print(l2); Serial.print(" ");
  // Serial.print(l1); Serial.print(" ");
  // Serial.print(c);  Serial.print(" ");
  // Serial.print(r1); Serial.print(" ");
  // Serial.print(r2); Serial.print(" | Junctions: ");
  // Serial.println(junctions);

  return false;
}
