# 配置结构与 Flash 持久化

## 配置结构

`controller_config` 当前为 128 字节：

| 字段 | 大小 | 说明 |
| --- | ---: | --- |
| `magic` | 1 | 固定 `0x88` |
| `cfgVer` | 1 | 当前为 `0x04` |
| `hwVer` | 1 | `HW_27_V2/HW_32_V2/HW_27_V3/HW_32_V3` |
| `cfg0` | 1 | 灯效/LampArray 等功能位 |
| `cfg1` | 1 | 键盘、IIR、拍缝功能位 |
| `cfg2..cfg3` | 2 | 当前保留 |
| `controller_mode` | 1 | 普通、4K、6K |
| `airHigh/airLow` | 4 | Air 判定范围，毫米 |
| `heightOffset[6]` | 12 | 6 个测距补偿值 |
| `lightLimit` | 1 | 灯光亮度上限 |
| `latency` | 1 | CDC 触摸输入延迟帧数，最多 31 |
| `threshold[32]` | 32 | 每个触摸通道阈值 |
| `threshold_mg` | 1 | 拍缝合并阈值 |
| `reserved[68]` | 68 | 保留 |
| `xorSum` | 1 | 前 127 字节 XOR |

## 功能位

| 位 | 含义 |
| --- | --- |
| `cfg0 bit 0` | 强制 16 灯模式（当前代码未使用） |
| `cfg0 bit 1` | 降低间隙灯亮度 |
| `cfg0 bit 2` | 启用 LampArray |
| `cfg0 bit 3` | 触摸反射灯效（当前代码未使用） |
| `cfg1 bit 0` | 滑条键盘输入 |
| `cfg1 bit 1` | Air 键盘输入 |
| `cfg1 bit 2` | 反向触摸（当前代码未使用） |
| `cfg1 bit 3` | IIR 触摸滤波 |
| `cfg1 bit 4` | 拍缝合并 |

## Flash 存储

配置区域从 Flash 末尾向前保留 4 个 sector。保存采用追加写入：每次写一个 256 字节 page，最多使用 page `0..31`；到 page 31 后擦除 2 个 sector 并从 page 0 重新开始。Flash 操作通过 `flash_safe_execute()`，以便暂停另一核心的执行。

启动读取从 page 0 顺序扫描到 page 30，选取最后一个 magic 和版本匹配的配置。若找不到，则生成默认配置并立即保存。

`CMD_CFG_SET` 会校验 magic、版本和 XOR；`readConfig()` 从 Flash 读取时当前只检查 magic 和版本，未再次验证 XOR。

