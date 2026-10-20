# Nyanithm Controller v3

**此固件仅适用于 `v3` 硬件**

若要编译此固件，建议在 `Visual Studio Code` 中安装 [【树莓派Pico插件】](https://marketplace.visualstudio.com/items?itemName=raspberry-pi.raspberry-pi-pico)，并导入这个项目, 点击`Compile`即可编译

编译出来的固件在 `build` 目录, 并有副本在`./distribute/`

主控板子上有一个BOOT按钮, 按住按钮再插数据线可以进入下载模式, 电脑上会识别一个存储设备插入, 把编译得到的`uf2`文件放进去即可烧录

## 文档

项目维护文档见 [`docs/README.md`](./docs/README.md)，包括架构、硬件连接、输入处理、USB/CDC 协议、配置存储和构建刷写说明。

## License

此仓库的大部分文件现使用 `MPL2.0` 许可。

不适用 `MPL2.0` 的文件，请参照 [NOTICE](./NOTICE.md)

## Library

### [vl53l0x-arduino](https://github.com/pololu/vl53l0x-arduino)
