# 硬件连接与设备驱动

## GPIO 与总线

| 信号 | GPIO/参数 | 源码位置 |
| --- | --- | --- |
| I2C1 SDA | GPIO6 | `include/config/gpio_def.h` |
| I2C1 SCL | GPIO7 | `include/config/gpio_def.h` |
| 控制器 WS2812 | GPIO8，31 颗 | `src/hw_devices.cpp` |
| 板载状态灯 WS2812 | GPIO16，1 颗 | `src/hw_devices.cpp` |
| PSoC UART0 RX | GPIO13，115200 8N1 | `src/psoc.cpp` |
| PSoC RESET | GPIO14 | `src/psoc.cpp` |
| I2C 速率 | 400 kHz | `include/config/i2c_config.h` |

## I2C 拓扑

Pico 的 I2C1 连接 PCA954X（地址 `0x70`）。每个 VL53L0X 默认地址都是 `0x29`，通过 PCA954X 通道 0 到 5 逐个选择，因此不需要修改传感器地址。

启动时每个传感器进入连续测距：通道 0 到 3 的测量预算为 20 ms，通道 4 和 5 为 30 ms。当前代码对第 6 个传感器无条件初始化，硬件版本判断仍是注释状态。

## WS2812

`WS2812` 类使用 PIO 状态机发送 24 位 GRB 数据。控制器物理灯索引在主机协议中按逻辑灯号反向映射：逻辑灯 `i` 写入物理索引 `30 - i`。

## PSoC UART 帧

每个通道帧为 4 字节：

```text
0xBB | channel | value_low | value_high
```

PSoC 提供 32 个通道，固件保存为 `psoc_raw[32]`。启动基线来自 8 次采样的平均值。

