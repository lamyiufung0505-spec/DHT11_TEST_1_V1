// Example testing sketch for various DHT humidity/temperature sensors
// Written by ladyada, public domain

#include "DHT.h"

#define DHTPIN 2     // DHT11 数据引脚接 2 号
#define DHTTYPE DHT11   // 传感器型号

DHT dht(DHTPIN, DHTTYPE);

// ================= 新增/修改部分 =================
#define ONBOARD_LED LED_BUILTIN // 使用板载 L 灯（UNO 为 13 脚）
int groupNumber = 1;            // 【修改这里】改成你们组的组号

unsigned long previousMillis = 0; // 记录上次时间（备用，当前版本未使用）
int blinkInterval = 500;          // 闪烁间隔，初始值
int ledState = LOW;               // 当前 LED 状态
// ================================================

void setup() {
  Serial.begin(9600);
  Serial.println(F("DHTxx test!"));

  dht.begin();
  
  // 初始化板载 LED 引脚
  pinMode(ONBOARD_LED, OUTPUT); 
}

void loop() {
  // DHT11 需要间隔读取，保留 2 秒延时
  delay(2000); 

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);

  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }

  // ================= 修改点 1：计算闪烁间隔 =================
  // 将温度映射为闪烁时间：20℃ -> 1000ms(慢)，35℃ -> 100ms(快)
  // 如果实验室温度不在这个范围，请调整 20 和 35 这两个数字
  int safeTemp = constrain(t, 20, 35); 
  blinkInterval = map(safeTemp, 20, 35, 1000, 100); 
  // =========================================================

  float hif = dht.computeHeatIndex(f, h);
  float hic = dht.computeHeatIndex(t, h, false);

  // ================= 修改点 2：串口输出前增加组号 =================
  Serial.print(F("Group: "));
  Serial.print(groupNumber);
  Serial.print(F(" | "));
  // ================================================================

  // 原串口输出代码
  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("°C "));
  Serial.print(f);
  Serial.print(F("°F  Heat index: "));
  Serial.print(hic);
  Serial.print(F("°C "));
  Serial.print(hif);
  Serial.println(F("°F"));

  // ================= 修改点 3：执行 LED 闪烁 =================
  // 为了让闪烁效果在串口刷新的 2 秒间隔内能被观察到
  // 这里根据计算出的频率，循环闪 3 次
  for (int i = 0; i < 3; i++) { 
    digitalWrite(ONBOARD_LED, HIGH);
    delay(blinkInterval / 2);
    digitalWrite(ONBOARD_LED, LOW);
    delay(blinkInterval / 2);
  }
}