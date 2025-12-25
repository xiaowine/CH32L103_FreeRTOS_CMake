/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2023/12/26
 * Description        : Main program body.
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*
 *@Note
 *task1 and task2 alternate printing
 */

#include <sys/types.h>

#include "../Inc/debug.h"
#include "FreeRTOS.h"
#include "task.h"

/* Global define */
#define TASK1_TASK_PRIO     5
#define TASK1_STK_SIZE      256
#define TASK2_TASK_PRIO     5
#define TASK2_STK_SIZE      256

/* Global Variable */
TaskHandle_t Task1Task_Handler;
TaskHandle_t Task2Task_Handler;


/*********************************************************************
 * @fn      GPIO_Toggle_INIT
 *
 * @brief   Initializes GPIOA.0/1
 *
 * @return  none
 */
void GPIO_Toggle_INIT(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOA, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}


void task1_task(void* pvParameters)
{
    // ReSharper disable once CppDFAEndlessLoop
    for (;;)
    {
        PRINT("task1 entry\r\n");
        GPIO_SetBits(GPIOA, GPIO_Pin_7);
        vTaskDelay(250);
        GPIO_ResetBits(GPIOA, GPIO_Pin_7);
        vTaskDelay(250);
    }
}

void task2_task(void* pvParameters)
{
    // ReSharper disable once CppDFAEndlessLoop
    for (;;)
    {
        PRINT("task2 entry\r\n");
        GPIO_ResetBits(GPIOA, GPIO_Pin_5);
        vTaskDelay(500);
        GPIO_SetBits(GPIOA, GPIO_Pin_5);
        vTaskDelay(500);
    }
}

void main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();
    USART_Printf_Init(115200);
    PRINT("SystemClk:%d\r\n", (uint)SystemCoreClock);

    GPIO_Toggle_INIT();

    xTaskCreate(task2_task,
                "task2",
                TASK2_STK_SIZE,
                NULL,
                TASK2_TASK_PRIO,
                &Task2Task_Handler);

    xTaskCreate(task1_task,
                "task1",
                TASK1_STK_SIZE,
                NULL,
                TASK1_TASK_PRIO,
                &Task1Task_Handler);
    vTaskStartScheduler();
}
