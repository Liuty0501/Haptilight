// 引脚定义
const uint8_t IN_A     = 9;      // PWM 控制正转
const uint8_t IN_B     = 0;      // 反转固定低（不用管脚，可写死为 LOW）
const uint8_t speedVal = 128;    // 0–255，占空比 128 约 50% 速度
const unsigned long runTime = 3000;  // 运行时长：3 秒

void setup() {
  pinMode(IN_A, OUTPUT);
  // IN-B 直接接 GND，不用 pinMode／analogWrite
}

void loop() {
  // 正转：IN-A 输出 PWM，IN-B=LOW
  analogWrite(IN_A, speedVal);
  delay(runTime);

  // 停止电机
  analogWrite(IN_A, 0);

  // 只运行一次，停在此处
  while (true) { }
}
                                                                               
                                                                                                                                                                                                