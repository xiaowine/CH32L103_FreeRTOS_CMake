#pragma once

#include "stdio.h"
#include "ch32l103.h"


/* UART Printf Definition */
#define DEBUG_UART1 1
#define DEBUG_UART2 2
#define DEBUG_UART3 3

// /* DEBUG UATR Definition */
// #ifndef DEBUG
// #define DEBUG DEBUG_UART2
// #endif


#ifndef SDI_PRINT
#define SDI_PRINT 0
#endif

#if (defined(DEBUG) && (DEBUG != 0)) || (defined(SDI_PRINT) && (SDI_PRINT != 0))
/* 至少有一个为非 0，启用打印 */
#define PRINT(fmt, ...) printf ((fmt), ##__VA_ARGS__)
#else
/* 全部为 0，禁用打印 — 定义为空操作，避免编译期错误 */
#define PRINT(...) ((void)0)
#endif

#ifndef IT_FUN
/* 定义中断函数的宏 */
#define IT_FUN(name) void __attribute__ ((interrupt ("WCH-Interrupt-fast"))) name (void)
#endif

#ifndef ALIGN4
/* 定义对齐 4 字节的宏 */
#define ALIGN4 __attribute__ ((aligned (4)))
#endif

#ifndef WEAK
/* 定义弱引用的宏 */
#define WEAK __attribute__ ((weak))
#endif

#ifndef USED
#define USED __attribute__ ((used))
#endif

#ifndef SET_CCM_LEVEL
/* 定义对齐 4 字节的宏 */
// 配置比较器参考电平（清除旧设置 + 写入新值）
// REG  : 比较器寄存器，例如 USBPD->PORT_CC1/PORT_CC2
// CMP  : CC_CMP_xx 宏，例如 CC_CMP_22、CC_CMP_66
#define SET_CCM_LEVEL(REG, CMP)                                 \
    do {                                                        \
        REG &= ~(CC_CE | PA_CC_AI); /* 清除旧配置 */       \
        REG |= (CMP);               /* 写入新比较电平 */ \
    } while (0)
#endif

#ifndef CHECK_CCM_FLAG
// 根据寄存器位检测比较器输出，如果为高则设置标志
// REG     : 比较器寄存器，例如 USBPD->PORT_CC1/PORT_CC2
// FLAG    : bCC_CMP_xx 对应的软件标志
// RESULT  : 变量名，例如 cmp_cc1/cc2
#define CHECK_CCM_FLAG(REG, FLAG, RESULT) \
    do {                                  \
        Delay_Us (2);                     \
        if ((REG) & (PA_CC_AI)) {         \
            (RESULT) |= (FLAG);           \
        }                                 \
    } while (0)
#endif

#ifndef IS_IO_LOW
#define IS_IO_LOW(GPIOX, PIN) (((GPIOX)->INDR & (PIN)) == Bit_RESET)
#endif

extern u32 OPA_Trim;  /* 运算放大器校准值 */
extern u16 ADC_Trim;  /* ADC 校准值 */
extern u32 TS_Val;    /* 温度传感器采样值 */
extern u32 CHIPID;    /* 芯片唯一ID */
extern u16 USBPD_CFG; /* USB-PD 配置寄存器值 */


void Delay_Init (void);
void Delay_Us (u32 n);
void Delay_Ms (u32 n);
void USART_Printf_Init (u32 baudrate);
void SDI_Printf_Enable (void);
