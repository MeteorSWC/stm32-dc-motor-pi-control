#ifndef __TMR_H
#define __TMR_H

#include "sys.h"



#define PWM_L			TIM3->CCR2
#define PWM_R			TIM3->CCR1

void TIMER3_Init(u32 arr,u32 psc);
void PWM_SetPercent(float left_pct, float right_pct);
#endif
