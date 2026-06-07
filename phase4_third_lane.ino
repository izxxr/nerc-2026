bool phase4_traverse_third_lane() {
  static bool lineFollowingDone;

  lineFollowingDone = _phase4_line_following();

  if (lineFollowingDone) {
    return _phase4_rotate();
  }

  return lineFollowingDone;
}


bool _phase4_line_following() {
  return followJunctions(5, true, CROSS_JUNCTION);
}


bool _phase4_rotate() {
  Serial.println("ROTATING RIGHT 90");
  delay(200);

  rotateRight90();
  Serial.println("ROTATION COMPLETE. STOPPING.");

  return true;
}
