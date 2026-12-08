cmake_minimum_required(VERSION 3.22)

# C语言标准配置
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# 默认构建类型配置
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# 工程名称定义
set(CMAKE_PROJECT_NAME Quadruped_Robot_HAL)

# 导出 compile_commands.json 供 VSCode / clangd 智能代码索引使用
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# 初始化工程与语言支持
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})
enable_language(C ASM)

# 创建可执行固件目标
add_executable(${CMAKE_PROJECT_NAME})

# 引入 STM32CubeMX 生成的底层驱动与 Core 子目录配置
add_subdirectory(cmake/stm32cubemx)

# 添加用户系统层与硬件驱动层源文件
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/System/Delay.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/BOO.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/Input.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/LED.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/OLED.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/OLED_Data.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/PWM.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/Serial.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/Servo.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware/UltraSonic.c
)

# 添加用户系统层与硬件驱动层头文件搜索路径
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/System
    ${CMAKE_CURRENT_SOURCE_DIR}/Hardware
)

# 移除冗余的隐式库依赖
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# 链接 STM32CubeMX 驱动库与数学库
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
)

# 编译完成后自动生成 .hex 与 .bin 烧录固件文件并打印固件体积
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${CMAKE_PROJECT_NAME}>
    COMMENT "Generating HEX and BIN firmware files"
)
