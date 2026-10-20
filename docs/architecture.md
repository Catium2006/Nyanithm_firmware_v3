# 运行架构与启动流程

## 双核职责

### Core 0

`main()` 调用 `initUSBDevice()` 后进入 `boot_flow()`。Core 0 随后负责：

1. 从 Flash 读取配置。
2. 点亮启动状态灯。
3. 约 200 ms 内处理早期 CDC 握手。
4. 初始化 I2C、PCA954X、VL53L0X 和 PSoC。
5. 采集 8 次、每次间隔约 15 ms 的触摸基线。
6. 根据 `controller_mode` 进入普通、4K 或 6K 永久循环。

### Core 1

`multicore_entry()` 每 500 us 执行一次：

1. `tud_task()` 处理 USB 栈。
2. `hid_task_kb_input()` 每 2 ms 尝试发送键盘报告。
3. `unpackPsoc()` 消费 PSoC UART 字节流。

## 普通模式循环

普通模式每轮执行 `updateInputState()` 和 `serialCommunicate()`。当 CDC 主机未连接且未启用 LampArray 时，额外运行彩虹灯效；CDC 主机连接后，主机可通过 `CMD_SET_LED` 接管灯光。

LampArray 的 HID 回调运行在 TinyUSB 任务上下文中，更新后立即写入 WS2812 缓冲并刷新。

## 模式

| 模式 | 输入 | 输出 |
| --- | --- | --- |
| `MODE_NORMAL` | 32 路滑条 + 6 路 Air | CDC 原始输入、可选键盘 HID、普通灯效/LampArray |
| `MODE_4K` | 32 路滑条分为 4 组，每组 8 路 | D/F/J/K 键盘 HID和分区灯效 |
| `MODE_6K` | 6 个固定分区 | A/S/D/J/K/L 键盘 HID 和分区灯效 |

