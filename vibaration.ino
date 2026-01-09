const int motorPin = 9;  // 震动马达控制引脚，连接到 D9（PWM）

// 根据频率定义不同的 PWM 强度
const int LOW_PWM  = 80;  // 低频震动强度
const int MID_PWM  = 200;  // 中频震动强度
const int HIGH_PWM = 255;  // 高频震动强度

bool done = false;

void setup() {
  pinMode(motorPin, OUTPUT);
}

void loop() {
  if (!done) {
    // —— 在下面取消注释你想测试的模式 —— //
    // lowFreq1();    // 0.3s 1次短震
    // lowFreq2();    // 0.5s×2次，2s 间隔
    // lowFreq3();    // 1s×3次，2s 间隔
    // lowFreq4();    // 3s 持续震动  

    // midFreq2();    // 1s×3次，1s 间隔
    //midFreq3();    // 2s×2次，0.3s 间隔

    // highFreq1();   // 3s 持续震动
    // highFreq3();   // 1s×3次，0.5s 间隔

    //other1();      // 曲线渐强再渐弱
    // other2();      // 持续渐强 2s 完成
    // other3();      // 持续渐弱 2s 完成

    done = true;
  }
}

// ========== 低频震动 Low Frequency ==========

// 1：路径校准成功 — 0.3秒×2次短震
void lowFreq1() {
  for (int i = 0; i < 2; i++) {
    analogWrite(motorPin, LOW_PWM);
    delay(50);
    analogWrite(motorPin, 0);
  }
}

// 2：到达目的地附近 — 0.5秒×2次，2秒间隔
void lowFreq2() {
  for (int i = 0; i < 2; i++) {
    analogWrite(motorPin, LOW_PWM);
    delay(500);
    analogWrite(motorPin, 0);
    delay(500);
  }
}

// 3：交通工具到站 — 1秒×3次，2秒间隔
void lowFreq3() {
  for (int i = 0; i < 3; i++) {
    analogWrite(motorPin, LOW_PWM);
    delay(500);
    analogWrite(motorPin, 0);
    delay(500);
  }
}

// 4：可以通行 — 3秒持续震动
void lowFreq4() {
  analogWrite(motorPin, LOW_PWM);
  delay(3000);
  analogWrite(motorPin, 0);
}

// ========== 中频震动 Mid Frequency ==========

// 2：需减速 — 1秒×3次，1秒间隔
void midFreq2() {
  for (int i = 0; i < 3; i++) {
    analogWrite(motorPin, MID_PWM);
    delay(1000);
    analogWrite(motorPin, 0);
    delay(1000);
  }
}

// 3：静态障碍物 — 2秒×2次，0.3秒间隔
void midFreq3() {
  for (int i = 0; i < 2; i++) {
    analogWrite(motorPin, MID_PWM);
    delay(2000);
    analogWrite(motorPin, 0);
    delay(300);
  }
}

// ========== 高频震动 High Frequency ==========

// 1：动态障碍物 — 3秒持续震动
void highFreq1() {
  analogWrite(motorPin, HIGH_PWM);
  delay(3000);
  analogWrite(motorPin, 0);
}

// 3：停止通行 — 1秒×3次，0.5秒间歇
void highFreq3() {
  for (int i = 0; i < 3; i++) {
    analogWrite(motorPin, HIGH_PWM);
    delay(1000);
    analogWrite(motorPin, 0);
    delay(500);
  }
}

// ========== 其他震动 Other ==========

// 1：路径偏移 曲线渐强再渐弱震动
void other1() {
  const int duration = 2000;  // 总时间缩短为2秒更贴合注释
  const int steps = 100;
  const float pi = 3.14159;

  for (int i = 0; i <= steps; i++) {
    float angle = (pi * i) / steps;
    int pwm = (int)(sin(angle) * HIGH_PWM);
    analogWrite(motorPin, pwm);
    delay(duration / steps);
  }

  analogWrite(motorPin, 0);
}

// 2：上楼梯 — 持续渐强
void other2() {
  for (int pwm = 0; pwm <= HIGH_PWM; pwm += 5) {
    analogWrite(motorPin, pwm);
    delay(2000 / (HIGH_PWM / 5));
  }
  analogWrite(motorPin, 0);
}

// 3：下楼梯 — 持续渐弱
void other3() {
  for (int pwm = HIGH_PWM; pwm >= 0; pwm -= 5) {
    analogWrite(motorPin, pwm);
    delay(2000 / (HIGH_PWM / 5));
  }
  analogWrite(motorPin, 0);
}