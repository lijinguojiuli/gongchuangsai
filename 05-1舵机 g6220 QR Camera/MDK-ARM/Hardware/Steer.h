#ifndef __STEER_H
#define __STEER_H

#include "tim.h"

#define Steer_Freq         50      
#define Steer_DutyRange    20000   

typedef enum {
    Steer1 = 0
} Steer_TypeDef;

void Steer_Init(void);
void Steer_SetDuty(Steer_TypeDef Steerx, float Duty);
void Steer_SetAngle(Steer_TypeDef Steerx, uint8_t angle);

void Steer_zhuazhu(void);
void Steer_songkai(void);

#endif
