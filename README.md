# DHT11_TEST

《开源平台与创新实践》实验项目：使用 Arduino UNO 读取 DHT11 温湿度传感器，并通过串口输出测量结果。

本仓库同时用于练习 Git 本地版本管理与 GitHub 推送的完整流程。

## 本版本实现的功能

基于 Arduino 官方示例 `DHTtester` 修改，使用 **DHT sensor library** 库（`DHT.h`），在原始温湿度输出基础上新增两项实验要求：

1. **温度 → 板载 LED 闪烁快慢**：温度越高闪烁越快（映射区间 20–35℃，20℃ 时约 1000ms/次，35℃ 时约 100ms/次），温度下降则变慢。实验室温度不在该区间时可调整代码里 `map()` 的 20 和 35 两个数字。
2. **串口输出前打印组号**：每行数据前加 `Group: <组号> |`。

## 硬件清单

| 元件 | 数量 | 说明 |
|---|---|---|
| Arduino UNO（或兼容板） | 1 | 主控 |
| DHT11 温湿度传感器模块 | 1 | 数字单总线输出 |
| 杜邦线 | 3 | 连接 VCC / GND / DATA |

## 接线方式

| DHT11 | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| DATA（S） | D2 |

若使用裸元件（非模块板），需在 DATA 与 VCC 之间接 4.7k~10k 上拉电阻。

## 依赖库

- **DHT sensor library**（Adafruit DHT sensor library）—— Arduino IDE 菜单「工具 → 管理库」搜索安装，或使用实验准备包里的压缩包。

## 使用方法

1. 按上表完成接线，用 USB 线连接开发板与电脑。
2. Arduino IDE 选择开发板型号（UNO）与对应串口。
3. 打开 `DHT11_TEST.ino`：「验证」编译 →「上传」烧录。
4. 打开串口监视器，波特率设为 **9600**。
5. 每 2 秒输出一行，格式：`Group: 1 | Humidity: xx% Temperature: xx°C ...`；板载 LED（D13）按当前温度快慢闪烁。

## 修改组号

打开 `DHT11_TEST.ino`，找到这一行，把 `1` 改成你们组的组号：

```cpp
int groupNumber = 1;            // 【修改这里】改成你们组的组号
```

## 目录结构

```
DHT11_TEST_1_V1/
├── DHT11_TEST.ino   主程序（基于 DHTtester 修改）
├── .gitignore       忽略编译产物（*.hex / *.elf / *.bin / build/ 等）
└── README.md        本说明文件
```
