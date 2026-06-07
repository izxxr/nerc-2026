int FL_LPWM = 12;
int FL_RPWM = 13;
int FL_L_EN = 51;
int FL_R_EN = 50;

int FR_LPWM = 8;
int FR_RPWM = 9;
int FR_L_EN = 28;
int FR_R_EN = 29;

int RL_LPWM = 10;
int RL_RPWM = 11;
int RL_L_EN = 47;
int RL_R_EN = 46;

int RR_LPWM = 6;
int RR_RPWM = 7;
int RR_L_EN = 24;
int RR_R_EN = 25;

// Front 5 IR sensors
int L2_IR = 41;
int L1_IR = 40;
int C_IR  = 39;
int R1_IR = 38;
int R2_IR = 37;

// Side sensors near robot center axis
int LX_IR = 36;
int RX_IR = 42;

// Colors
int BLACK = 1;
int WHITE = 0;

// Phase
int phase = 2;


enum JunctionMode {
  CROSS_JUNCTION,
  LEFT_SIDE_JUNCTION,
  RIGHT_SIDE_JUNCTION,
  ANY_SIDE_JUNCTION
};


void setup() {
  pinMode(FR_LPWM, OUTPUT); pinMode(FR_RPWM, OUTPUT);
  pinMode(FR_L_EN, OUTPUT); pinMode(FR_R_EN, OUTPUT);

  pinMode(RR_LPWM, OUTPUT); pinMode(RR_RPWM, OUTPUT);
  pinMode(RR_L_EN, OUTPUT); pinMode(RR_R_EN, OUTPUT);

  pinMode(FL_LPWM, OUTPUT); pinMode(FL_RPWM, OUTPUT);
  pinMode(FL_L_EN, OUTPUT); pinMode(FL_R_EN, OUTPUT);

  pinMode(RL_LPWM, OUTPUT); pinMode(RL_RPWM, OUTPUT);
  pinMode(RL_L_EN, OUTPUT); pinMode(RL_R_EN, OUTPUT);

  pinMode(L2_IR, INPUT);
  pinMode(L1_IR, INPUT);
  pinMode(C_IR, INPUT);
  pinMode(R1_IR, INPUT);
  pinMode(R2_IR, INPUT);

  pinMode(LX_IR, INPUT);
  pinMode(RX_IR, INPUT);

  digitalWrite(FR_L_EN, HIGH); digitalWrite(FR_R_EN, HIGH);
  digitalWrite(RR_L_EN, HIGH); digitalWrite(RR_R_EN, HIGH);
  digitalWrite(FL_L_EN, HIGH); digitalWrite(FL_R_EN, HIGH);
  digitalWrite(RL_L_EN, HIGH); digitalWrite(RL_R_EN, HIGH);

  Serial.begin(9600);
}


void print_debug_info() {
  int l2 = digitalRead(L2_IR);
  int l1 = digitalRead(L1_IR);
  int c  = digitalRead(C_IR);
  int r1 = digitalRead(R1_IR);
  int r2 = digitalRead(R2_IR);
  int lx = digitalRead(LX_IR);
  int rx = digitalRead(RX_IR);

  Serial.print(l2); Serial.print(" ");
  Serial.print(l1); Serial.print(" ");
  Serial.print(c);  Serial.print(" ");
  Serial.print(r1); Serial.print(" ");
  Serial.print(r2); Serial.print(" | Side: ");
  Serial.print(lx); Serial.print(" ");
  Serial.println(rx);
}


void loop() {
  bool isPhaseDone = false;

  if (phase == 0) {
    isPhaseDone = phase1_start_lane();
  }
  else if (phase == 1) {
    isPhaseDone = phase2_enter_second_lane();
  }
  else if (phase == 2) {
    isPhaseDone = phase3_traverse_second_lane();
  }
  else if (phase == 3) {
    isPhaseDone = phase4_traverse_third_lane();
  }
  else if (phase == 4) {
    isPhaseDone = phase5_align_ramp();
  }
  else if (phase == 5) {
    isPhaseDone = phase6_ramp();
  }

  if (isPhaseDone) {
    phase++;
    Serial.print("Phase "); Serial.print(phase + 1); Serial.print(" ");
    Serial.println("starting...");
  }

  // print_debug_info();
}

// void loop() {
//   static bool done = false;
//   if (!done) {
//     rotateRight90();
//     done = true;
//     // Serial.println(done);
//   }
// }
