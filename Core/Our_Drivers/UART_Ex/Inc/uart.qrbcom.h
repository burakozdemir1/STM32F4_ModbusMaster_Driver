/*
 * uart.qrbcom.h
 *
 *  Created on: Jan 11, 2026
 *      Author: burak
 */

#ifndef OUR_DRIVERS_UART_EX_INC_UART_QRBCOM_H_
#define OUR_DRIVERS_UART_EX_INC_UART_QRBCOM_H_

#include "uart_ex.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFF_SIZE			1024

void UARTx_Cell_Comm_Initialization(void);
int UARTx_Printf(const char *format,...);

#endif /* OUR_DRIVERS_UART_EX_INC_UART_QRBCOM_H_ */
