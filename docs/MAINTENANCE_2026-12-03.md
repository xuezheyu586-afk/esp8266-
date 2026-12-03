# 2026-12-03 维护记录

本轮检查了 STM32 主程序、ESP8266 AT 辅助函数、中断共享状态与工程引用。

## 源码整理

将 `ESP8266手机点灯.zip` 中的源文件、标准外设库、启动和 Keil 工程输入展开到 `firmware/`。原压缩包未改写，作为历史快照；后续维护以展开源码为准。原作者和第三方版权注释保留。

新源码的 Wi-Fi 参数从固件头文件移到本地 `wifi_config.h`；从同目录 `wifi_config.example.h` 复制并填写参数后再编译。原压缩包中的历史配置没有被改写。未导入原编译输出和 IDE 个人会话。

## 修复

- `firmware/HARDWARE/ESP8266/esp8266.c`：`ESP8266_Enable_MultipleId()` 根据 ENABLE/DISABLE 发送 `AT+CIPMUX=1/0`，旧实现把 `%d` 原样发出。主程序原来的启动路径直接使用 `AT+CIPMUX=1`，该路径保持原样。
- `firmware/USER/main.c` 和 `stm32f10x_it.h`：中断写入、主循环读取的 `flag` 在定义和声明中均标为 `volatile`，使编译器按共享状态读取。

## 验证

`python -m unittest discover -s tests -v`：1 个测试方法通过，覆盖启用、禁用和失败应答透传。测试编译实际 AT 辅助函数并捕获指令；旧实现无法通过指令内容断言。Keil 相对源文件引用全部存在。`volatile` 修饰通过定义/声明一致性检查确认，未进行硬件中断测试。

## 板测

复制并填写本地 Wi-Fi 配置，用原 Keil 工具链编译、烧录，确认联网与端口 8288，再依次发送 `a/x/w/g/b/y/p/c/o` 核对 LED 和 WS2812。波特率、引脚、颜色命令和控制流程没有调整；本环境没有完整固件编译或板测。

## 原始归档校验

| 文件 | SHA-256 |
| --- | --- |
| `ESP8266手机点灯.zip` | `9ec19af3a97985f7c7399432af81c525d12abb4a64fabd25a5cda398f1b96954` |
