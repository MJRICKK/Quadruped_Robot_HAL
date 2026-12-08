# STM32F103C8T6 四足机器人（STM32CubeMX + HAL库 + VSCode CMake 工程）

本工程由原版 Keil 标准外设库（StdPeriph）1:1 完整迁移至 **STM32CubeMX (V6.18.1) + STM32F1xx HAL库 (V1.8.7) + VSCode (CMake + Ninja + ARM GCC)** 架构。所有硬件引脚、时钟频率、开机粒子动画时长（约 2.85 秒）、8 路舵机步态动作、HC-SR04 超声波 1.5 秒冷却避障逻辑及蓝牙 `@指令#*` 通信协议均与原版严格保持一致。

## 一、工程目录结构

```text
Quadruped_Robot_HAL/
├── Quadruped_Robot_HAL.ioc     # STM32CubeMX 配置文件（可直接双击在 CubeMX 中打开查看/重新生成）
├── CMakeLists.txt              # 顶层 CMake 构建脚本（串联 Core + System + Hardware + HAL Drivers）
├── CMakePresets.json           # Debug / Release CMake 构建预设
├── STM32F103xx_FLASH.ld        # STM32F103C8T6 Flash/SRAM 链接脚本（64KB Flash / 20KB RAM）
├── startup_stm32f103xb.s       # Cortex-M3 汇编启动文件与中断向量表
├── .vscode/                    # VSCode 编译任务(tasks.json)、ST-LINK调试(launch.json)与智能提示配置
├── cmake/                      # ARM GCC 工具链文件与 CubeMX 子模块构建脚本
├── Core/                       # CubeMX 核心外设初始化层 (main/gpio/tim/usart/it/hal_msp)
├── System/                     # 系统服务层：基于 72MHz DWT 硬件周期计数器的精确延时模块 (Delay.c/h)
├── Hardware/                   # 板级硬件驱动层：BOO / LED / Input / PWM / Servo / Serial / UltraSonic / OLED
└── Drivers/                    # CMSIS 内核头文件与 STM32F1xx HAL 官方驱动库源码
```

## 二、VSCode 编译、烧录与调试快速上手

1. 使用 **VSCode** 打开 `Quadruped_Robot_HAL` 文件夹。
2. 按 `Ctrl + Shift + B`（或运行任务 `STM32: Build Debug`），将自动调用 CMake + Ninja 编译并在 `build/Debug/` 下生成：
   - `Quadruped_Robot_HAL.elf`
   - `Quadruped_Robot_HAL.hex`
   - `Quadruped_Robot_HAL.bin`
3. 连接 ST-LINK 调试器（SWD 四线：`3.3V`、`GND`、`SWDIO(PA13)`、`SWCLK(PA14)`）：
   - **一键烧录**：`Ctrl + Shift + P` -> `Tasks: Run Task` -> `STM32: Flash via ST-LINK`
   - **在线断点调试**：按 `F5` 启动 `STM32F103C8: Debug (ST-LINK)`

## 三、蓝牙串口协议速查（波特率 9600，8-N-1）

帧格式：`@指令#*`（大小写不敏感）

| 蓝牙发送帧 | 功能说明 | 蓝牙发送帧 | 功能说明 |
| :--- | :--- | :--- | :--- |
| `@REST#*` | 全局复位初始收拢站立姿态并关蜂鸣器 | `@UP#*` | 对角步态前进 (`State 5~8`) |
| `@ZK#*` | 四腿 90° 展开标准站立姿态 | `@BACK#*` | 对角步态后退 (`State 9~12`) |
| `@ZX#*` | 坐下姿态 | `@LEFT#*` | 对角步态原地左转 (`State 25~28`) |
| `@YB#*` | 左右摇摆动作 (`State 1~4`) | `@RIGHT#*` | 对角步态原地右转 (`State 29~32`) |
| `@ZS#*` | 招手动作切换开/关 (`State 21~22`) | `@LED#*` | 双路 LED 交替闪烁开/关切换 |
| `@TJ#*` | 抬腿动作切换开/关 | `@CSB#*` | 超声波自动避障总开关切换 |
