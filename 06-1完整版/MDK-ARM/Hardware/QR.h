#ifndef __QR_H
#define __QR_H

#include "zpc_zxc_Parameter.h"
#include "zpc_zxc_Typedef.h"
#include "Delay.h"
#include <stdint.h>
#include <string.h>
#include "usart.h"

void QR_Init(void);
void QR_Scan(void);
void QR_Callback(uint16_t Size);

#endif
