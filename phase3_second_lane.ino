bool phase3_traverse_second_lane() {
  static bool lineFollowingDone;

  lineFollowingDone = _phase3_line_following();

  if (lineFollowingDone) {
    return _phase3_rotate();
  }

  return lineFollowingDone;
}


bool _phase3_line_following() {
  // TODO: fix junction one-overshooting here
  return followJunctions(3, true, JunctionMode::LEFT_SIDE_JUNCTION);
}


bool _phase3_rotate() {
  Serial.println("ROTATING RIGHT 90");
  delay(200);

  rotateLeft90();
  Serial.println("ROTATION COMPLETE. STOPPING.");

  return true;
}
