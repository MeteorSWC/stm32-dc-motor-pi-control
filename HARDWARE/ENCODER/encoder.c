#include "encoder.h"

ENCODER_INFO encoder_info;

void TIM2_EncoderInit(void)
{
	GPIO_InitTypeDef GPIO_Initstructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstructure;
	TIM_ICInitTypeDef TIM_ICInitstructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	
	TIM_TimeBaseInitstructure.TIM_ClockDivision=0;
	TIM_TimeBaseInitstructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitstructure.TIM_Period=65535;
	TIM_TimeBaseInitstructure.TIM_Prescaler=0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitstructure);
	
	TIM_ICInitstructure.TIM_Channel=TIM_Channel_1|TIM_Channel_2;
	TIM_ICInitstructure.TIM_ICFilter=10;
	TIM_ICInitstructure.TIM_ICPolarity=0;
	TIM_ICInitstructure.TIM_ICPrescaler=0;
	TIM_ICInitstructure.TIM_ICSelection=TIM_ICSelection_DirectTI;
	TIM_ICInit(TIM2,&TIM_ICInitstructure);
	
	TIM_EncoderInterfaceConfig(TIM2,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
	
	TIM_Cmd(TIM2,ENABLE);
}

void TIM4_EncoderInit(void)
{
	GPIO_InitTypeDef GPIO_Initstructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstructure;
	TIM_ICInitTypeDef TIM_ICInitstructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_Initstructure);
	
	TIM_TimeBaseInitstructure.TIM_ClockDivision=0;
	TIM_TimeBaseInitstructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitstructure.TIM_Period=65535;
	TIM_TimeBaseInitstructure.TIM_Prescaler=0;
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitstructure);
	
	TIM_ICInitstructure.TIM_Channel=TIM_Channel_1|TIM_Channel_2;
	TIM_ICInitstructure.TIM_ICFilter=10;
	TIM_ICInitstructure.TIM_ICPolarity=0;
	TIM_ICInitstructure.TIM_ICPrescaler=0;
	TIM_ICInitstructure.TIM_ICSelection=TIM_ICSelection_DirectTI;
	TIM_ICInit(TIM4,&TIM_ICInitstructure);
	
	TIM_EncoderInterfaceConfig(TIM4,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
	
	TIM_Cmd(TIM4,ENABLE);
}
u16 Read_Encoder(u8 num)
{
	u16 Encoder_TIM;
	switch(num)
	 {
	   case 2:  Encoder_TIM= (short)TIM2 -> CNT; ;break;
		 case 3:  Encoder_TIM= (short)TIM3 -> CNT; ;break;	
		 case 4:  Encoder_TIM= (short)TIM4 -> CNT;  ;break;	
		 default:  Encoder_TIM=0;
	 }
		return Encoder_TIM;
}

