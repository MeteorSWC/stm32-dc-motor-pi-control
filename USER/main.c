// 基本头文件与外设驱动
#include "sys.h"
#include "delay.h"
#include "usart2.h"
#include "led.h"
#include "motor.h"
#include "tmr.h"
#include "encoder.h"
#include <stdio.h>
#include <string.h>

// 从其他模块引入的控制相关变量（在对应的 .c 文件中定义）
extern float pidProportionalGain;
extern float pidIntegralGain;
extern uint8_t ControlMode;
extern long errorIntegral;
extern short targetSpeed;
extern uint8_t DebugMode;
// 处理“speed”命令：读取串口输入的目标速度，做范围检查、方向切换时的安全过渡，并写入 targetSpeed
uint8_t Speed()
{
  char ReceivedBuffer[32];
  short SpeedtoSet=0;
  // 读取一段无空格字符串作为速度文本
  scanf("%s", ReceivedBuffer);
  delay_ms(10);
  printf("Speed2 Received command: %s\r\n", ReceivedBuffer);
  // 将文本解析为 short（-100~100）
  sscanf(ReceivedBuffer, "%hd", &SpeedtoSet);
  if (SpeedtoSet<-100 || SpeedtoSet>100)
  {
    printf("Invalid speed value\r\n");
    return 3; // invalid speed value
  }
  else
  {
    printf("Setting target speed to %d percent.\r\n That is %d rpm\r\n", SpeedtoSet, SpeedtoSet*161/100);
    errorIntegral=0; // 切换目标速度时清零积分误差
    if (SpeedtoSet<targetSpeed)
    {
      for(;targetSpeed>SpeedtoSet;)
      {
        targetSpeed-=1;
        delay_ms(10);
      }
    }
    else if (SpeedtoSet>targetSpeed)
    {
      for(;targetSpeed<SpeedtoSet;)
      {
        targetSpeed+=1;
        delay_ms(10);
      }
    }
    else
    {
      printf("The speed to set equal to the current speed");
    }
    targetSpeed=SpeedtoSet;
    printf("Target speed set to %d\r\n", targetSpeed);
    return 0; // success
  }
}



 int main(void)
 {
  char ReceivedBuffer[32];
  // 基础外设与功能初始化
	delay_init();    	// 延时函数初始化	  
	LED_Init();		  	// 初始化与 LED 连接的硬件接口
  Motor_Init();
  USART2_Init(115200); 
  TIM2_EncoderInit(); // 编码器接口初始化（TIM2 和 TIM4 可选其一）
  //TIM4_EncoderInit(); // 如需改用 TIM4，可取消注释
  TIMER3_Init(3599,0); // 定时器 3 初始化：用于 PWM/调度等（根据工程配置）
  /*
  PWM周期是(PSC+1)×(ARR+1)/72 MHz = 3600/72 MHz=20kHz
  PSC:Prescaler ARR:Auto reloader register
  占空比  ：当 CNT < CCR2 时输出为高电平；当 CNT >= CCR2 时输出为低电平
  占空比  ：CCR2 / (ARR+1)
  */
  TIM3->CCR2=0;  // 初始占空比 0%
  printf("System initialized\r\n");
  // 上电后输出当前控制参数与模式
  printf("Control Mode:%d \r\n Target speed: %d\r\n Kp:%f\r\n Ki:%f\r\n",
    ControlMode, targetSpeed,
    pidProportionalGain,pidIntegralGain);
	while(1)
	{
    // 命令行接口：逐条读取指令并分派处理
    scanf("%s", ReceivedBuffer);
    delay_ms(10);
    printf("Received command: %s\r\n", ReceivedBuffer);
    if (strcmp(ReceivedBuffer,"speed")==0)
    {
      Speed(); // 设置目标速度
    }
    else if(strcmp(ReceivedBuffer,"status")==0)
    {
      if (ControlMode==1)
      {
        // 闭环模式状态查询
        printf("Status:\r\n Control Mode: Closed loop \r\n Target speed: %d\r\n Kp:%f\r\n Ki:%f\r\n", 
          targetSpeed,pidProportionalGain,pidIntegralGain);
      }
      else
      {
        // 开环模式状态查询
        printf("Status:\r\n Control Mode: Open loop \r\n Target speed: %d\r\n Kp:%f\r\n Ki:%f\r\n", targetSpeed,pidProportionalGain,pidIntegralGain);
      }
      
    }
    else if(strcmp(ReceivedBuffer,"open")==0)
    {
      ControlMode=0; // 切换至开环控制
      printf("Switched to Open Loop Control Mode\r\n");
    }
    else if(strcmp(ReceivedBuffer,"closed")==0)
    {
      ControlMode=1; // 切换至闭环控制
      printf("Switched to Closed Loop Control Mode\r\n");
    }
    else if (strcmp(ReceivedBuffer,"Kp")==0)
    {
      char KpBuffer[16];
      float KpValue=0.0f;
      // 读取并解析比例增益（浮点数）
      scanf("%s", KpBuffer);
      delay_ms(10);
      sscanf(KpBuffer, "%f", &KpValue);
      pidProportionalGain=(u16)KpValue;
      printf("Proportional Gain Kp set to %f\r\n", KpValue);
      printf("Kp: %f ", KpValue);
      printf("Ki: %f\r\n", pidIntegralGain);
    }
    else if (strcmp(ReceivedBuffer,"Ki")==0)
    {
      char KiBuffer[16];
      float KiValue=0.0f;
      // 读取并解析积分增益（浮点数）
      scanf("%s", KiBuffer);
      delay_ms(10);
      sscanf(KiBuffer, "%f", &KiValue);
      pidIntegralGain=KiValue;
      printf("Integral Gain Ki set to %f\r\n", pidIntegralGain);
      printf("Kp: %f ", pidProportionalGain);
      printf("Ki: %f\r\n", pidIntegralGain);
    }
    else if (strcmp(ReceivedBuffer,"debug")==0)
    {
      if(DebugMode==0)
      {
        DebugMode=1;
      }
      else
      {
        DebugMode=0;
      }
    }
    else if (strcmp(ReceivedBuffer,"encoder")==0)
    {
      printf("Entering encoder test mode.");
      targetSpeed=0;
      while(1)
      {
          uint16_t encoderCount=TIM2->CNT;
          printf("Encoder Count: %ld \r\n", encoderCount);
          delay_ms(500);
      }
    }
    else
    {
      printf("Unknown command\r\n"); // 未知命令提示
    }
  }
}
 
