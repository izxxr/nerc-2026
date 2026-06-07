bool phase5_align_ramp() {
  static bool faceLaneRotationDone;
  static bool lineFollowingDone;
  static bool faceRampRotationDone;

  if (!faceLaneRotationDone) {
    faceLaneRotationDone = _phase5_face_lane_rotate();
    return false;
  }

  if (!lineFollowingDone) {
    lineFollowingDone = _phase5_line_following();
    return false;
  }

  faceRampRotationDone = _phase5_face_ramp_rotate();
  return faceRampRotationDone;
}

bool _phase5_face_lane_rotate() {
  Serial.println("ROTATING RIGHT 90 - face lane");
  delay(200);

  rotateRight90();
  Serial.println("ROTATION COMPLETE. STOPPING. - face lane");

  return true;
}

bool _phase5_line_following() {
  Serial.println("Following line.");
  return followJunctions(2, true, CROSS_JUNCTION);
}


bool _phase5_face_ramp_rotate() {
  Serial.println("ROTATING RIGHT 90 - face ramp");
  delay(200);

  rotateRight90();
  Serial.println("ROTATION COMPLETE. STOPPING. - face ramp");

  return true;
}
