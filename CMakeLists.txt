#############################################################[Chinese Manual]###################################################################
# *****工程路径不要包含中文字符和空格,否则可能会报错！*****
# 第一步： 确认机器上已经安装了MRS的工具链(假设当前平台为Linux,工具链路径为"/path/to/toolchain/RISC-V Embedded GCC12",工具链相关前缀为"riscv-wch-elf-")
# 第二步: 设置工具链路径,例如修改替换下方的set(TOOLCHAIN_FOLDER "/path/to/toolchain/RISC-V Embedded GCC12")
# 第三步: 设置工具链中相关可执行文件的前缀,例如修改替换下方的set(TOOLCHAIN_PREFIX "riscv-wch-elf-")
# 第四步: 执行 cd your/path/of/project
# 第五步: 执行 cmake -B build -G "Unix Makefiles"
# 第六步: 执行 cmake --build build
# 注意: 在Windows平台运行,需要a.安装GNU MAKE并将其路径(bin目录)添加到系统环境变量,之后执行cmake -B build -G "Unix Makefiles"(推荐)
#       或者b.安装MinGW,将其路径(bin目录)添加到系统环境变量,之后执行cmake -B build -G "MinGW Makefiles"
# 如有相关疑问,可通过support@mounriver.com联系我们
#################################################################################################################################################


#############################################################[English Manual]###################################################################
# Step 1: Confirm that the MRS toolchain has been installed on the machine. Assuming the current platform is Linux, 
#         the toolchain path is "/path/to/toolchain/RISC-V Embedded GCC12", and the toolchain-related prefix is "riscv-wch-elf-"
# Step 2: Set the toolchain path, for example, modify and replace the following "set (TOOLCHAIN_FOLDER "/path/to/toolchain/RISC-V Embedded GCC12")"
# Step 3: Set the prefix of the executable files in the toolchain,for example, modify and replace the following "set(TOOLCHAIN_PREFIX "riscv-wch-elf-")"
# Step 4: Call "cd your/path/of/project"
# Step 5: Call "cmake -B build -G "Unix Makefiles""
# Step 6: Call "cmake --build build"
# Note:   To run on Windows, you need: a. Install GNU MAKE and add its path (the bin directory) to the system environment PATH. 
#         Then call the execution of "cmake -B build -G "Unix Makefiles""(Recommanded).
#         or b. Install MinGW and add its path (the bin directory) to the system environment PATH. 
#         Then call the execution of "cmake -B build -G "MinGW Makefiles"".
# If you have any questions, please contact us at support@mounriver.com
#################################################################################################################################################


# Set CMake minimum require
cmake_minimum_required(VERSION 3.16)

# Set CMake sysytem name
set(CMAKE_SYSTEM_NAME Generic)


# Skipping compiler detection and use custom toolchain
SET(CMAKE_C_COMPILER_WORKS TRUE)
SET(CMAKE_CXX_COMPILER_WORKS FALSE)
SET(CMAKE_ASM_COMPILER_WORKS TRUE)

# Use MRS toolchian to compile
set(TOOLCHAIN_FOLDER "f:/MounRiver/MounRiver_Studio2/resources/app/resources/win32/components/WCH/Toolchain/RISC-V Embedded GCC")
set(TOOLCHAIN_PREFIX "riscv-none-embed-")
set(CMAKE_C_COMPILER "${TOOLCHAIN_FOLDER}/bin/riscv-none-embed-gcc.exe")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_FOLDER}/bin/riscv-none-embed-g++.exe")
set(CMAKE_ASM_COMPILER "${TOOLCHAIN_FOLDER}/bin/riscv-none-embed-gcc.exe")
set(CMAKE_OBJCOPY "${TOOLCHAIN_FOLDER}/bin/${TOOLCHAIN_PREFIX}objcopy.exe")
set(CMAKE_OBJDUMP "${TOOLCHAIN_FOLDER}/bin/riscv-none-embed-objdump.exe")
set(CMAKE_SIZE "${TOOLCHAIN_FOLDER}/bin/${TOOLCHAIN_PREFIX}size.exe")
set(CMAKE_AR "${TOOLCHAIN_FOLDER}/bin/${TOOLCHAIN_PREFIX}ar.exe")

set(PROJECT_NAME "FreeRTOS")
set(TARGET_ARTIFACT "${PROJECT_NAME}")

set(CMAKE_C_OUTPUT_EXTENSION .o)
set(CMAKE_CXX_OUTPUT_EXTENSION .o)

project("${PROJECT_NAME}" LANGUAGES C ASM CXX)

# Use relative path
add_compile_options(-fmacro-prefix-map=${CMAKE_SOURCE_DIR}=..)


include_directories(
        "Core"
        "User/Inc"
        "Peripheral/inc"
        "FreeRTOS"
        "FreeRTOS/include"
        "FreeRTOS/portable"
        "FreeRTOS/portable/Common"
        "FreeRTOS/portable/GCC/RISC-V"
        "FreeRTOS/portable/GCC/RISC-V/chip_specific_extensions/RV32I_PFIC_no_extensions"
        "FreeRTOS/portable/MemMang"
)

add_executable("${TARGET_ARTIFACT}"
        "User/Src/ch32l103_it.c"
        "User/Src/main.c"
        "User/Src/system_ch32l103.c"
        "Startup/startup_ch32l103.S"
        "FreeRTOS/portable/MemMang/heap_4.c"
        "FreeRTOS/portable/GCC/RISC-V/port.c"
        "FreeRTOS/portable/GCC/RISC-V/portASM.S"
        "FreeRTOS/croutine.c"
        "FreeRTOS/event_groups.c"
        "FreeRTOS/list.c"
        "FreeRTOS/queue.c"
        "FreeRTOS/stream_buffer.c"
        "FreeRTOS/tasks.c"
        "FreeRTOS/timers.c"
        "Peripheral/src/ch32l103_adc.c"
        "Peripheral/src/ch32l103_bkp.c"
        "Peripheral/src/ch32l103_can.c"
        "Peripheral/src/ch32l103_crc.c"
        "Peripheral/src/ch32l103_dbgmcu.c"
        "Peripheral/src/ch32l103_dma.c"
        "Peripheral/src/ch32l103_exti.c"
        "Peripheral/src/ch32l103_flash.c"
        "Peripheral/src/ch32l103_gpio.c"
        "Peripheral/src/ch32l103_i2c.c"
        "Peripheral/src/ch32l103_iwdg.c"
        "Peripheral/src/ch32l103_lptim.c"
        "Peripheral/src/ch32l103_misc.c"
        "Peripheral/src/ch32l103_opa.c"
        "Peripheral/src/ch32l103_pwr.c"
        "Peripheral/src/ch32l103_rcc.c"
        "Peripheral/src/ch32l103_rtc.c"
        "Peripheral/src/ch32l103_spi.c"
        "Peripheral/src/ch32l103_tim.c"
        "Peripheral/src/ch32l103_usart.c"
        "Peripheral/src/ch32l103_wwdg.c"
        "User/src/debug.c"
        "Core/core_riscv.c"
)


target_link_options("${TARGET_ARTIFACT}" PRIVATE
        # 架构相关（需要传递给链接器）
        "-march=rv32imacxw"
        "-mabi=ilp32"

        # 链接器脚本
        "-T${CMAKE_CURRENT_SOURCE_DIR}/Ld/Link.ld"

        # 特殊选项
        "-nostartfiles"
        "-Xlinker"
        "--gc-sections"

        # 生成map文件
        "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/FreeRTOS.map"

        # 规格文件
        "--specs=nano.specs"
        "--specs=nosys.specs"

        # 其他链接优化
        "-Wl,--print-memory-usage"
        "-Wl,--cref"
)


#target_link_libraries("${TARGET_ARTIFACT}")


# RISC-V嵌入式开发编译器标志集
set(RISCV_EMBEDDED_FLAGS
        # --- 架构配置 ---
        "-march=rv32imacxw"    # 32位RISC-V with I/M/A/C/XW扩展
        "-mabi=ilp32"          # ABI: int/long/pointer为32位

        # --- 代码大小优化 ---
        "-msmall-data-limit=8"  # 小数据优化（使用gp寄存器）
        "-msave-restore"        # 使用库函数保存/恢复寄存器（减小中断处理代码）
        "-ffunction-sections"   # 每个函数独立section（便于链接时删除未使用函数）
        "-fdata-sections"       # 每个数据独立section（便于链接时删除未使用数据）
        "-fno-common"           # 禁止未初始化变量放入common段

        # --- 编译控制 ---
        "-fmax-errors=5"        # 最多显示5个错误后停止
        "-fmessage-length=0"    # 错误信息不换行
        "-fsigned-char"         # char类型为有符号

        # --- 警告设置 ---
        "-Wunused"              # 所有未使用警告
        "-Wall"                 # 所有常见警告（建议添加）
        "-Wextra"               # 额外警告（建议添加）

        # --- 嵌入式特定 ---
        "-nostdlib"             # 不使用标准库（通常嵌入式用）
        "-ffreestanding"        # 独立环境编译
)

# 为目标设置编译选项（结构化版本）
target_compile_options(${TARGET_ARTIFACT} PRIVATE
        # [1] 公共架构标志
        ${RISCV_EMBEDDED_FLAGS}

        # [2] 语言特定标志
        ## C语言
        $<$<COMPILE_LANGUAGE:C>:-std=gnu99>                    # C99标准（GNU扩展）
        $<$<COMPILE_LANGUAGE:C>:-u_printf_float>              # 链接时包含浮点printf

        ## C++语言（如果有）
        $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++17>               # C++17标准
        $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>            # 禁用异常（嵌入式常用）
        $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>                  # 禁用RTTI

        ## 汇编语言
        $<$<COMPILE_LANGUAGE:ASM>:-I${CMAKE_CURRENT_SOURCE_DIR}/Startup>  # 汇编包含路径
        $<$<COMPILE_LANGUAGE:ASM>:-x>                                    # 指定为汇编
        $<$<COMPILE_LANGUAGE:ASM>:assembler-with-cpp>                    # 使用C预处理器

        # [3] 构建配置优化
        ## Debug配置 - 调试友好
        $<$<CONFIG:Debug>:-O0>                                # 无优化
        $<$<CONFIG:Debug>:-g3>                                # 完整调试信息
        $<$<CONFIG:Debug>:-DDEBUG=DEBUG_UART2>                            # 定义DEBUG宏

        ## Release配置 - 性能优先
        $<$<CONFIG:Release>:-O3>                              # 最高优化级别
        $<$<CONFIG:Release>:-DNDEBUG>                         # 禁用断言
)


add_custom_command(TARGET "${TARGET_ARTIFACT}" POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} ARGS -O ihex "${PROJECT_NAME}.elf" "${PROJECT_NAME}.hex"
        COMMAND ${CMAKE_OBJDUMP} ARGS --all-headers --demangle --disassemble -M xw "${PROJECT_NAME}.elf" > "${PROJECT_NAME}.lst"
        COMMAND ${CMAKE_SIZE} ARGS --format=berkeley "${PROJECT_NAME}.elf"
)

# 添加一个专门分析内存使用的自定义目标
add_custom_target(memory_usage
        COMMAND ${CMAKE_COMMAND} -E echo "项目: ${PROJECT_NAME}"
        COMMAND ${CMAKE_COMMAND} -E echo "目标文件: ${TARGET_ARTIFACT}"
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "===== Berkeley格式 ====="
        COMMAND ${CMAKE_SIZE} --format=berkeley "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf"
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "===== 详细段信息 ====="
        COMMAND ${CMAKE_SIZE} --format=sysv "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf"
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "===== 带总计 ====="
        COMMAND ${CMAKE_SIZE} --format=berkeley --totals "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf"
        COMMAND ${CMAKE_COMMAND} -E echo ""
        COMMAND ${CMAKE_COMMAND} -E echo "===== Common段大小 ====="
        COMMAND ${CMAKE_SIZE} --common "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.elf"
        DEPENDS "${TARGET_ARTIFACT}"
        COMMENT "分析内存使用情况"
)