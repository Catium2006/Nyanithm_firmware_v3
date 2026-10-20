# 项目概览与代码地图

## 用途

这是一个用于 Nyanithm/CHUNITHM 风格控制器的 RP2040 固件。它采集 32 路触摸滑条和最多 6 路 Air 测距输入，并通过 USB HID 键盘、USB CDC 自定义协议向主机提供输入；同时驱动 31 颗 WS2812 灯。

## 目录职责

| 路径 | 职责 |
| --- | --- |
| `src/Nyanithm.cpp` | 程序入口，仅负责 USB 初始化和进入启动流程 |
| `src/boot_mode.cpp` | 读取配置、初始化硬件、选择普通/4K/6K 模式 |
| `src/usb_device.cpp` | TinyUSB 初始化、双核 Core 1 任务、CDC stdio 适配 |
| `src/usb_descriptors.c` | USB 设备、HID、CDC 和字符串描述符 |
| `src/serial_io.cpp` | CDC 主机命令、输入数据包和键盘 HID 上报 |
| `src/psoc.cpp` | PSoC UART 帧解析、基线、触摸滤波与阈值 |
| `src/hw_devices.cpp` | I2C、PCA954X、VL53L0X、触摸/Air 聚合 |
| `src/lamp_array.cpp` | HID LampArray 报告和灯阵更新 |
| `src/other_modes.cpp` | 4K/6K 键盘映射和测试灯效 |
| `src/rainbow.cpp` | 普通模式下的空闲彩虹灯效 |
| `src/ws2812.cpp/.pio` | PIO 驱动 WS2812 |
| `src/vl53l0x.cpp` | 基于 Pololu 库改写的 VL53L0X 驱动 |
| `src/controller_config.cpp` | Flash 配置轮换存储和校验 |
| `include/share/nyanithm_shared.h` | 配置结构、功能位、模式和 CDC 命令常量 |

## 主要全局状态

- `ControllerConfig`：当前控制器配置。
- `touchData32[32]`：归一化后的 32 路触摸强度，范围通常为 `0..200`。
- `airKeys[6]`：6 个 Air 按键的布尔状态。
- `game_connected`：最近 2 秒内是否收到 CDC 命令；用于切换灯效控制权。
- `inputState`：CDC `CMD_GET_INPUT` 返回的 33 字节输入结构。

