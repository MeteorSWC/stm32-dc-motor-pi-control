#ifndef __ENCODER_H
#define __ENCODER_H

#include "sys.h"

typedef struct
{
	short Encoder_Left;
	short Encoder_Right;
}ENCODER_INFO;

extern ENCODER_INFO encoder_info;

void TIM2_EncoderInit(void);
void TIM4_EncoderInit(void);
u16 Read_Encoder(u8 num);
#endif
