#ifndef __LED_H
#define __LED_H

#include "gpio.h"
#include "main.h"

void LED_Init(void);
void LED_ON(void);
void LED_OFF(void);
void LED_Turn(void);

static void LEDN_Init(void);
void LEDN_ON(uint8_t N);
void LEDN_OFF(uint8_t N);
void LEDN_Turn(uint8_t N);


#endif
