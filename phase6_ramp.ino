int WHITE_SURFACE_SPEED = 255;
int RAMP_SPEED = 255;
int RAMP_CLIMB_TIME = 500;

unsigned long FIRST_LINE_IGNORE_TIME = 300;
unsigned long FIRST_LINE_TIMEOUT = 4000;

unsigned long SECOND_LINE_IGNORE_TIME = 600;
unsigned long SECOND_LINE_TIMEOUT = 6000;


bool phase6_ramp() {
  static bool approachEdgeDone;
  static bool centerAlignmentDone;
  static bool rampReached;
  static bool rampClimbed;
  static bool parked;

  // if (!approachEdgeDone) {
  //   approachEdgeDone = followJunctions(1, false, CROSS_JUNCTION);
  //   return false;
  // }

  if (!centerAlignmentDone) {
    alignSideSensorsBeforeRotation();
    centerAlignmentDone = true;
    return false;
  }

  if(!rampReached) {
    driveUntilHorizontalLine(WHITE_SURFACE_SPEED, FIRST_LINE_IGNORE_TIME, FIRST_LINE_TIMEOUT, 3);

    rampReached = true;
    return false;
  }

  Serial.println("climbing ramp now");

  if (!rampClimbed) {
    setMotorSpeed(RAMP_SPEED, RAMP_SPEED);
    delay(RAMP_CLIMB_TIME);
  }

  if (!parked) {
    driveUntilHorizontalLine(WHITE_SURFACE_SPEED, FIRST_LINE_IGNORE_TIME, FIRST_LINE_TIMEOUT, 1);

    stopBot();
    delay(100);

    centerOnHorizontalLineUsingSideSensors();
    return true;
  }

  return true;
}
