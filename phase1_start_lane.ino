bool phase1_start_lane() {
  static bool lineFollowingDone;
  
  lineFollowingDone = _phase1_line_following();

  if (lineFollowingDone) {
    return _phase1_rotate();
  }

  return lineFollowingDone;
}

bool _phase1_line_following() {
  // TODO: fix undershooting (-1) here
  return followJunctions(3, true, CROSS_JUNCTION);
}

bool _phase1_rotate() {
  Serial.println("ROTATING RIGHT 90");
  delay(200);

  rotateRight90();
  Serial.println("ROTATION COMPLETE. STOPPING.");

  return true;
}
