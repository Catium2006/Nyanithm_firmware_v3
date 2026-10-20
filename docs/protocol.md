# USB、CDC 与主机协议

## USB 设备

设备描述符使用 VID `0xCAFE`，产品名为 `Nyanithm Controller V3`。TinyUSB 开启：

- HID interface 0：键盘
- HID interface 1：LampArray
- CDC ACM：游戏/配置串口

USB HID 和 CDC 的描述符在 `src/usb_descriptors.c`。CDC stdio 适配在 `src/usb_device.cpp`，因此业务代码可以使用 `getchar()`/`putchar()`。

## CDC 命令

CDC 是 USB CDC ACM 字节流，不是带包头的消息协议。每条请求的第一个字节是命令码，后续参数紧跟在命令码后发送。固件在 `tud_cdc_available()` 非零时连续取字节，因此主机必须严格按照命令规定的长度发送，不能插入文本换行、JSON 或额外的调试字符。

设备不会返回通用的状态码或错误码。没有响应通常表示：命令本身没有响应、参数尚未收齐、设备已进入刷写模式，或 CDC 输出被主机断开。

命令是单字节，定义在 `include/share/nyanithm_shared.h`：

| 命令 | 值 | 请求后行为 |
| --- | ---: | --- |
| `CMD_GET_API_LEVEL` | `0xAF` | 返回 `0x21` |
| `CMD_DEV_DETECT` | `0xB0` | 原样返回 `0xB0` |
| `CMD_GET_INPUT` | `0xB1` | 返回 33 字节输入结构 |
| `CMD_SET_LED` | `0xB2` | 读取灯光数据并刷新 31 灯 |
| `CMD_CFG_READ` | `0xB3` | 返回 128 字节配置 |
| `CMD_CFG_SAVE` | `0xB4` | 保存当前配置 |
| `CMD_CFG_ERASE` | `0xB5` | 擦除配置区域 |
| `CMD_CFG_SET` | `0xB6` | 读取并校验 128 字节配置 |
| `CMD_FLASHING` | `0xB7` | 进入 RP2040 USB BOOTSEL |
| `CMD_RESET_PSOC` | `0xB8` | 拉动 PSoC 复位信号 |

### 连接与握手

设备枚举为一个 USB CDC ACM 接口。打开端口后建议按以下顺序操作：

1. 等待端口枚举完成，不要假定打开端口就代表固件已经进入普通模式。
2. 发送 `AF`，应收到单字节 `21`，确认 API 版本。
3. 发送 `B0`，应收到单字节 `B0`，确认设备仍在线。
4. 周期性发送 `B1` 获取输入，或发送 `B2` 更新灯光。

任意命令被接收都会将 `game_connected` 置为 `true`；约 2 秒没有收到命令后恢复为 `false`。这会影响彩虹灯和 LampArray 的灯光控制权。

示例（十六进制）：

```text
主机 ->  AF
设备 ->  21
主机 ->  B0
设备 ->  B0
主机 ->  B1
设备 ->  [33 bytes: slider[32] + air]
```

`CMD_GET_INPUT` 数据布局：

```text
offset 0..31  slider[32]，每路强度 0..200
offset 32     air，bit 0..5 对应 6 个 Air 按键
```

`slider[]` 是无符号字节，通常范围为 `0..200`，并不是按键位图。是否触发按键由阈值决定；主机若需要显示原始强度，应保留完整字节值。`air` 的 bit 6 和 bit 7 当前未使用，应忽略。

## 各命令详细说明

### `AF` / `CMD_GET_API_LEVEL`

```text
请求：AF
响应：21
```

响应值来自 `NYANITHM_API_LEVEL`。当前值 `0x21` 是协议版本标识，不是 USB 的 `bcdDevice`。

### `B0` / `CMD_DEV_DETECT`

```text
请求：B0
响应：B0
```

这是最简单的在线检测命令。响应只表示固件读到了命令，不代表 VL53L0X、PSoC 或灯阵初始化一定成功。

### `B1` / `CMD_GET_INPUT`

```text
请求：B1
响应长度：33
响应布局：
  byte 0..31  slider[32]
  byte 32     air
```

固件先将当前触摸帧写入延迟环形缓冲，再返回 `latency` 对应的历史帧。Air 状态不经过该延迟，直接从当前 `airKeys[6]` 组合。

命令没有时间戳、帧号或校验和。主机应自行按固定轮询周期读取，并按 CDC 读取结果累计缓冲，直到收满 33 字节。

### `B2` / `CMD_SET_LED`

```text
请求：B2 + 96 bytes
响应：无
```

实际使用的前 93 字节为 31 组，每组 3 字节：

```text
group 0: B0 R0 G0
group 1: B1 R1 G1
...
group 30: B30 R30 G30
```

第 94 到 96 字节会被读取但不会参与显示，建议发送 `00 00 00` 填充。固件随后执行：

1. 按 `lightLimit` 缩放每个通道。
2. 若 `cfg0 bit 1` 置位且逻辑灯号为奇数，再除以 4。
3. 将逻辑灯 `i` 映射到物理灯 `30 - i`。
4. 以 WS2812 的 GRB 顺序刷新。

命令处理是阻塞式的：固件会调用 `getchar()` 等待全部 96 字节。主机必须一次发送完整 payload，不能只发送 93 字节后等待响应。

### `B3` / `CMD_CFG_READ`

```text
请求：B3
响应长度：128
响应：当前 ControllerConfig 的原始内存布局
```

响应没有额外的版本、长度或校验字段。字段布局和 XOR 规则见[配置文档](./configuration.md)。主机应先检查 `magic == 0x88`、`cfgVer == 0x04`，再校验最后一个字节。

### `B4` / `CMD_CFG_SAVE`

```text
请求：B4
响应：无
```

保存当前 RAM 中的 `ControllerConfig`。该命令不会接收配置数据，也不会重新计算 XOR；主机应先使用合法的 `B6` payload 更新配置，再发送 `B4`。

### `B5` / `CMD_CFG_ERASE`

```text
请求：B5
响应：无
```

擦除配置 Flash 区域并将页指针重置。擦除后下一次启动或读取配置会生成默认配置并保存。此操作不可依赖 CDC 响应确认，主机应等待设备重新处理后续命令。

### `B6` / `CMD_CFG_SET`

```text
请求：B6 + 128 bytes
响应：成功或失败时输出 ASCII 文本
```

固件阻塞读取恰好 `sizeof(controller_config)` 个字节，然后检查：

```text
config[0] == 0x88
config[1] == 0x04
XOR(config[0..126]) == config[127]
```

成功时会通过 CDC 输出：

```text
read 128 bytes. check ok. config changed.\n
```

失败时输出：

```text
read 128 bytes. illegal config.\n
config will not be changed\n
```

这是当前实现中唯一会主动输出可读文本的协议命令，因此主机处理 `B6` 时不要把响应当作固定二进制状态码。

### `B7` / `CMD_FLASHING`

```text
请求：B7
响应：无
后续：设备重启到 RP2040 BOOTSEL 模式
```

固件先将控制灯设为红色，然后调用 `rom_reset_usb_boot(0, 0)`。CDC 端口会消失，主机应停止读写并寻找新的 BOOTSEL 大容量存储设备。

### `B8` / `CMD_RESET_PSOC`

```text
请求：B8
响应：无
```

固件将 GPIO14 置高 10 ms，再置低。该命令不清空触摸基线，也不返回 PSoC 状态；复位后应等待 PSoC 重新开始发送 `0xBB` 帧。

## LampArray HID

LampArray 逻辑上有 31 灯，报告 ID 为 `1..6`：属性、属性请求、属性响应、多灯更新、范围更新、控制。更新报告只接受 Feature report。灯光控制在 `CFG0_BIT_ENABLE_LAMPARRAY` 未启用时不会应用到硬件。

## 主机实现建议

- 使用二进制模式打开 CDC，不要启用换行转换。
- 写命令后按该命令的预期长度读取；不要假设每次 USB write 对应一次 USB read。
- `B1`、`B3` 等二进制响应可能被 USB 分割成多个包，必须循环读取直到收满。
- 对无响应命令设置超时，但不要在超时后立即重发破坏性命令（尤其是 `B5`、`B7`）。
- 配置更新建议采用 `B6 -> 等待文本响应 -> B4 -> B3 回读` 流程。
- 收到未知命令时固件会静默忽略，不会返回错误码；主机应通过超时或重新握手发现协议不匹配。

