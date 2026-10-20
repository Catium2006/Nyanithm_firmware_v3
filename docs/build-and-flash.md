# 构建、刷写与排障

## 环境

- Raspberry Pi Pico SDK `2.2.0`
- ARM GCC toolchain `14_2_Rel1`
- CMake `3.13+`
- Ninja 或等价 CMake 构建工具
- Raspberry Pi Pico / RP2040

`CMakeLists.txt` 默认目标为 `PICO_BOARD=pico`，并链接 `pico_stdlib`、TinyUSB、PIO、I2C、SPI、双核和 Flash 支持。

## 构建

如果环境变量 `PICO_SDK_PATH` 已配置：

```sh
cmake -S . -B build -DPICO_BOARD=pico -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

构建会生成 `build/Nyanithm_v3.uf2`、`.elf`、`.bin`、`.hex` 等文件，并将 UF2 复制到 `distribute/Nyanithm_v3.uf2`。

也可以使用 VS Code 的 Raspberry Pi Pico 扩展导入项目后执行 Compile。

## 刷写

1. 按住主控板 BOOT 按钮并插入 USB。
2. 设备应以 RP2040 BOOTSEL 大容量存储设备出现。
3. 将 `Nyanithm_v3.uf2` 拷贝到该设备。
4. 设备会自动重启进入固件。

运行时发送 CDC `CMD_FLASHING` 也会调用 `rom_reset_usb_boot(0, 0)` 进入同一刷写模式。

## 基本排障

- 无 USB 设备：确认 RP2040 供电、BOOTSEL 进入方式和 USB 线支持数据传输。
- 无输入：检查 PSoC UART GPIO13、115200 8N1、帧头 `0xBB`，以及启动时不要触碰滑条以免污染基线。
- Air 全部异常：检查 PCA954X 地址 `0x70`、I2C1 GPIO6/7、传感器供电和 `airLow/airHigh`。
- 灯不亮：检查 GPIO8、WS2812 电源/地线、`lightLimit` 以及 CDC/LampArray 是否获得灯光控制权。

