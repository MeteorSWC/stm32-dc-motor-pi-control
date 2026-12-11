#ifndef __MOTOR_H
#define __MOTOR_H

#include "sys.h"

#define motor1_L PBout(13)
#define motor1_R PBout(14)
#define motor2_L PBout(12)
#define motor2_R PBout(15)

void Motor_Init(void);

#endif
