/**
  ******************************************************************************
  * @file    GPIO/IOToggle/stm32f10x_it.c 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and peripherals
  *          interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
// 中断相关头文件与电机控制接口
#include "stm32f10x_it.h" 
#include "motor.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
extern u16 Read_Encoder(u8 num);
static const long kEncoderPeriodCounts = 2000; // TODO: 如有需要，可改为实际 ARR+1
static const long kEncoderHalfPeriod = kEncoderPeriodCounts / 2;
static const long kIntegralLimit = 1000000;
static const short kPidOutputLimit = 500;
float pidProportionalGain = 1;
float pidIntegralGain = 0.0005f;
long errorIntegral = 0;
static int ComputePidOutput(long error)
{
  int pidOutput = 0;
  errorIntegral += error;
  if (errorIntegral > kIntegralLimit)
  {
    errorIntegral = kIntegralLimit;
  }
  else if (errorIntegral < -kIntegralLimit)
  {
    errorIntegral = -kIntegralLimit;
  }

  pidOutput = (pidProportionalGain * error) + (pidIntegralGain * errorIntegral);
  if (pidOutput > kPidOutputLimit)
  {
    pidOutput = kPidOutputLimit;
  }
  else if (pidOutput < -kPidOutputLimit)
  {
    pidOutput = -kPidOutputLimit;
  }
  return pidOutput;
}

/*
long类型范围：?2147483648~2147483647 -2^31~2^31-1
*/
long absolutePositionTicks = 0;
long previousPositionTicks = 0;
long positionIncrementtemp = 0;
long positionIncrement = 0;
long revolutionCounter = 0;
u32 currentTimerCounter = 0;
short targetSpeed = -20;  //-100-100
long actualSpeed = 0;
short speedError = 0;
uint8_t ControlMode = 1; // 1: Closed loop control, 0: Open loop control
uint16_t TIM3Counter = 0;
uint8_t DebugMode=0;
uint16_t pwmValue;
/* 新增: 10ms窗口内脉冲累计（绝对值） */
static long pulseAccum10ms = 0;

/*
(PSC+1)×(ARR+1)/TimerClk = 3600 / 72MHz = 50?s
*/

 void TIM3_IRQHandler(void)//50us 中断周期：50us
 {
    if (TIM_GetITStatus(TIM3 , TIM_IT_Update) != RESET )
    {
        TIM3Counter++;
        TIM_ClearITPendingBit(TIM3 , TIM_FLAG_Update);

        /* 方向控制：仅依赖目标速度符号 */
        if (targetSpeed > 0)
        {
            motor1_L = 1;
            motor1_R = 0;
        }
        else if (targetSpeed < 0)
        {
            motor1_L = 0;
            motor1_R = 1;
        }
        else
        {
            motor1_L = 0;
            motor1_R = 0;
        }

        /* 编码器脉冲累计：第一拍仅对齐基准，不计算增量 */
        if (TIM3Counter == 1)
        {
            previousPositionTicks = TIM2->CNT;
            pulseAccum10ms = 0; /* 重置窗口累计 */
        }
        else
        {
            const long kTim2CountsPerRev = 65536;          /* TIM2->CNT 0~65535 */
            const long kTim2HalfCounts   = kTim2CountsPerRev / 2; /* 32768 */

            long currentTicks = (long)TIM2->CNT;
            long diff = currentTicks - previousPositionTicks;

            /* 回绕处理：根据差值阈值判断方向并修正 */
            if (diff < -kTim2HalfCounts)
            {
                diff += kTim2CountsPerRev; /* 正向跨界 */
            }
            else if (diff > kTim2HalfCounts)
            {
                diff -= kTim2CountsPerRev; /* 反向跨界 */
            }

            previousPositionTicks = currentTicks;
            /* 只累计绝对脉冲数，方向由 targetSpeed 单独决定 */
            if (diff < 0)
            {
                diff = -diff;
            }
            pulseAccum10ms += diff; /* 累计本 50us 内的脉冲 */
        }

        /* 10ms（200 次 50us）到，进行速度计算与控制 */
        if (TIM3Counter >= 200)
        {
            TIM3Counter = 0;

            /* 将累计结果写入 positionIncrement，语义：最近 10ms 内的总脉冲数 */
            positionIncrement = pulseAccum10ms;
            pulseAccum10ms = 0; /* 准备下一窗口 */

            /* 标定：最大速度 1990 ticks / 10ms 对应 targetSpeed=100 */
            actualSpeed = (positionIncrement / 1990.0) * 100.0; /* 单位：与 targetSpeed 同标度 */
            speedError = (abs(targetSpeed) / 100.0) * 1990 - positionIncrement; /* 以脉冲数为度量的误差 */

            if (ControlMode == 0) /* 开环控制 */
            {
                pwmValue = 3600 * abs((int)targetSpeed) / 100;
                TIM3->CCR2 = pwmValue;
            }
            else /* 闭环控制：PI 调节 PWM */
            {
                pwmValue = TIM3->CCR2;
                pwmValue = pwmValue + ComputePidOutput(speedError);
                if (pwmValue >= 3599)
                {
                    pwmValue = 3599;
                }
                else if (pwmValue <= 0)
                {
                    pwmValue = 0;
                }
                TIM3->CCR2 = pwmValue;
                if (DebugMode == 1)
                {
                    printf("Target: %f, Pulses: %ld, Error:%d, PWM:%d \r\n", (abs(targetSpeed)/100.0)*1990, positionIncrement, speedError, pwmValue);
                }
            }

            /* 清零旧变量（兼容旧代码逻辑） */
            positionIncrement = 0;
            revolutionCounter = 0;
        }
    }
 }

 
void NMI_Handler(void)
{
}
 
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}
 
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

 
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}
 
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}
 
void SVC_Handler(void)
{
}
 
void DebugMon_Handler(void)
{
}
 
void PendSV_Handler(void)
{
}
 
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*                 STM32F10x Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f10x_xx.s).                                            */
/******************************************************************************/
/*
void TIM3_IRQHandler(void) 
{
	if ( TIM_GetITStatus(TIM3 , TIM_IT_Update) != RESET ) //确保产生了TIM3中断
	{	
		
    TIM_ClearITPendingBit(TIM3 , TIM_FLAG_Update); //清除中断标志位	
	
    if(ControlMode==1)    //Closed loop control
    {
      // PI 校正：基于编码器计数计算速度并进行闭环控制
    currentTimerCounter = TIM2->CNT; // Read_Encoder(2);
    absolutePositionTicks = (revolutionCounter * kEncoderPeriodCounts) + currentTimerCounter;
    positionIncrement = absolutePositionTicks - previousPositionTicks;
    // 处理定时器计数回绕（跨圈判断）
    if (positionIncrement < -kEncoderHalfPeriod)
    {
      revolutionCounter++;
      actualSpeed = positionIncrement + kEncoderPeriodCounts;
    }
    else if (positionIncrement > kEncoderHalfPeriod)
    {
      revolutionCounter--;
      actualSpeed = positionIncrement - kEncoderPeriodCounts;
    }
    else
    {
      actualSpeed = positionIncrement;
    }
    previousPositionTicks = absolutePositionTicks;
    speedError = targetSpeed - actualSpeed;
    // 改进：将“方向控制”和“控制量计算”解耦
    // 说明：方向只依赖于目标速度 targetSpeed，这样反转时行为更稳定，
    //      也避免“实际速度方向”噪声导致方向频繁抖动。
    if (targetSpeed >= 0)
    {
      motor1_L = 1;
      motor1_R = 0;
      motor2_L = 0;
      motor2_R = 1;
    }
    else
    {
      motor1_L = 0;
      motor1_R = 1;
      motor2_L = 1;
      motor2_R = 0;
    }

    // 使用 PI 输出更新 PWM，占空比写 CCR2
    // 改进：使用绝对值作为占空比，符号由方向脚决定
    {
      short pidOutput = ComputePidOutput(speedError);
      if (pidOutput < 0)
      {
        pidOutput = -pidOutput;
      }
      TIM3->CCR2 = pidOutput;
    }
    }
    else    //Open loop control
    {
      // 开环：按目标速度正负设置方向，幅值按比例映射到 PWM
      if (targetSpeed >= 0)
      {
        motor1_L = 1;
        motor1_R = 0;
      }
      else
      {
        motor1_L = 0;
        motor1_R = 1;
      }
      TIM3->CCR2=3600*abs((int)targetSpeed)/100;
      //printf("Open loop control, PWM=%d\r\n",TIM3->CCR2);
    }
	}
    
}
*/