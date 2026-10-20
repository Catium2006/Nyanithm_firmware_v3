# Nyanithm Controller v3 文档

本文档按当前源码整理，目标是帮助维护者理解固件的数据流、硬件依赖和主机协议。

## 快速导航

- [项目概览与代码地图](./overview.md)
- [运行架构与启动流程](./architecture.md)
- [硬件连接与设备驱动](./hardware.md)
- [输入处理与灯效](./input-and-lights.md)
- [USB、CDC 与主机协议](./protocol.md)
- [配置结构与 Flash 持久化](./configuration.md)
- [构建、刷写与排障](./build-and-flash.md)
- [已知限制与维护注意事项](./known-issues.md)

## 代码版本基准

- 工程：`Nyanithm_v3`
- 目标：Raspberry Pi Pico / RP2040
- Pico SDK：`2.2.0`
- C++：`17`
- 配置版本：`CONTROLLER_CONFIG_VERSION = 0x04`
- 主机 API：`NYANITHM_API_LEVEL = 0x21`

文档中的“当前实现”均指源码行为，不代表未实现的配置位或未来硬件规划。
