/*
 * DHT11_TEST.ino
 * 实验：DHT11 温湿度传感器读取与串口输出
 *
 * 硬件接线（以 Arduino UNO 为例）：
 *   DHT11 VCC  -> 5V
 *   DHT11 GND  -> GND
 *   DHT11 DATA -> D2（本程序使用的引脚，可按需修改 DHT_PIN）
 *   建议在 DATA 与 VCC 之间接一个 4.7k~10k 上拉电阻；模块板通常已内置。
 *
 * 说明：
 *   本程序不依赖任何第三方库，直接用 micros() 解码 DHT11 的单总线时序，
 *   在任何 Arduino IDE 版本上都能直接编译，无需额外安装库文件。
 */

#define DHT_PIN     2      // DHT11 DATA 引脚
#define LED_PIN     13     // 板载 LED，读取成功时闪一下
#define READ_PERIOD 2000   // 采样周期（毫秒），DHT11 建议不低于 1 秒

// DHT11 一次上报 5 个字节：湿度整数、湿度小数、温度整数、温度小数、校验和
byte data[5];

void setup() {
  Serial.begin(9600);
  pinMode(DHT_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println(F("=== DHT11 Test Start ==="));
  Serial.println(F("Humidity(%)  Temperature(C)"));
  delay(1000);   // DHT11 上电后需要约 1 秒稳定时间
}

void loop() {
  if (readDHT11()) {
    int humidity    = data[0];          // 湿度整数部分
    int temperature = data[2];          // 温度整数部分

    Serial.print(humidity);
    Serial.print(F("%          "));
    Serial.print(temperature);
    Serial.println(F("C"));

    digitalWrite(LED_PIN, HIGH);
    delay(50);
    digitalWrite(LED_PIN, LOW);
  } else {
    Serial.println(F("Read failed, check wiring or pull-up resistor."));
  }

  delay(READ_PERIOD);
}

/* 读取一次 DHT11，成功返回 true 并写入全局 data[] */
bool readDHT11() {
  // 1. 主机起始信号：拉低总线至少 18ms，然后释放并等待 DHT11 应答
  pinMode(DHT_PIN, OUTPUT);
  digitalWrite(DHT_PIN, LOW);
  delay(20);
  digitalWrite(DHT_PIN, HIGH);
  pinMode(DHT_PIN, INPUT_PULLUP);

  // 2. DHT11 应答：拉低约 80us，再拉高约 80us
  if (!waitLevel(LOW, 200))  return false;   // 等低电平到来
  if (!waitLevel(HIGH, 200)) return false;   // 等应答低电平结束

  // 3. 逐位读取 40 个数据位
  for (int i = 0; i < 40; i++) {
    if (!waitLevel(LOW, 200))  return false; // 每位以 50us 低电平开始
    if (!waitLevel(HIGH, 200)) return false; // 低电平结束，高电平开始

    // 高电平持续时间决定该位是 0 还是 1：
    // 约 26~28us 为 0，约 70us 为 1。这里用 40us 作为判决门限。
    unsigned long t = pulseIn(DHT_PIN, LOW, 200);
    if (t == 0) return false;

    int idx = i / 8;
    data[idx] <<= 1;
    if (t > 40) data[idx] |= 1;
  }

  // 4. 校验：前四个字节之和的低 8 位应等于校验和
  byte sum = data[0] + data[1] + data[2] + data[3];
  return (sum == data[4]);
}

/* 等待总线出现指定电平，超时返回 false */
bool waitLevel(int level, unsigned long timeout) {
  unsigned long start = micros();
  while (digitalRead(DHT_PIN) != level) {
    if (micros() - start > timeout) return false;
  }
  return true;
}
