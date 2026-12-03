# STM32 + ESP8266 手机点灯

STM32F103C8T6 通过 ESP8266 AT 固件提供局域网 TCP 控制，控制板载 LED 与 8 颗 WS2812。原始工程快照保留在 `ESP8266手机点灯.zip`，日常维护使用已展开的 `firmware/`。

## 编译与使用

1. 将 `firmware/HARDWARE/ESP8266/wifi_config.example.h` 复制为同目录的 `wifi_config.h`，填写自己的 Wi-Fi 名称和密码。本地配置不会提交到 Git。
2. 用 Keil 打开 `firmware/USER/STM32_CGMCU.uvprojx`。工程记录的目标为 STM32F103C8，编译器为 ARM Compiler 5.06 update 7。
3. 核对实物连线并编译、烧录。ESP8266 使用 USART2：PA2 TX、PA3 RX，115200 baud；复位/使能宏在 `esp8266.h`，部分 GPIO 初始化在原程序中被注释，应沿用原实物接法。
4. 手机连接同一局域网，使用 TCP 客户端连接 ESP8266 的 IP 和端口 `8288`，发送下表的单字节命令。

| 命令 | 动作 |
| --- | --- |
| `a` / `x` | LED 开 / 关 |
| `w` / `g` / `b` | WS2812 白 / 绿 / 蓝 |
| `y` / `p` / `c` | WS2812 黄 / 紫 / 青 |
| `o` | WS2812 熄灭 |

## 验证

在仓库根目录运行 `python -m unittest discover -s tests -v`，需要 Python 3 和 C99 编译器（默认 `cc`，可通过 `CC` 指定）。测试在电脑上编译实际 AT 辅助函数，模拟串口应答，不访问真实设备。

改动、来源和板测步骤见 [维护记录](docs/MAINTENANCE_2026-12-03.md)。完整固件尚未在本环境使用 Keil 编译或烧录。第三方源码中的原作者与版权声明原样保留。
