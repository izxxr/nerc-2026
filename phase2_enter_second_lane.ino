
bool phase2_enter_second_lane() {
  static bool lineFollowingDone;

  lineFollowingDone = _phase2_line_following();

  if (lineFollowingDone) {
    return _phase2_rotate();
  }

  return lineFollowingDone;
}

bool _phase2_line_following() {
  return followJunctions(2, true, CROSS_JUNCTION);
}

bool _phase2_rotate() {
  Serial.println("ROTATING RIGHT 90");
  delay(200);

  rotateRight90();
  Serial.println("ROTATION COMPLETE. STOPPING.");

  return true;
}
