/*
 * modbus_ex.h
 *
 *  Created on: Jan 12, 2026
 *      Author: Burak Ozdemir
 */

#ifndef OUR_DRIVERS_MODBUS_EX_INC_MODBUS_EX_H_
#define OUR_DRIVERS_MODBUS_EX_INC_MODBUS_EX_H_

#include "main.h"
#include <stdbool.h>
#include "modbus_crc16.h"
#include "timer_ex.h"
#include "ring_buffer.h"

#define bitRead(x, y)			(uint8_t)((x & (1 << y)) >> y) // İstenilen verideki istenilen biti bulur

#define MODBUS_RX_MAX_SIZE		64		// şimdilik böyle
#define MODBUS_TX_MAX_SIZE		252		// max 252 mesaj gönderilebilir
#define LSB(x)					(uint8_t)(x & 0xFF)
#define MSB(x)					(uint8_t)(x >> 8)

// en çok kullanılan fonk. kodları
typedef enum
{
	Read_Coil_Status			= 0x01,
	Read_Input_Status			= 0x02,
	Read_Holding_Registers		= 0x03,
	Read_Input_Registers		= 0x04,
	Write_Single_Coil			= 0x05,
	Write_Single_Register		= 0x06,
	Write_Multiple_Coils		= 0x0F,
	Write_Multiple_Registers	= 0x10
}Modbus_Funciton_Code_t;

typedef enum
{
	ASCII,
	RTU
}Modbus_Mode_t;

typedef struct
{
	uint8_t 				slaveAddress;
	Modbus_Funciton_Code_t	funtionCode;
	uint16_t 				startAddress;
	uint16_t				numOfRegisters;
	uint16_t				writeData[MODBUS_TX_MAX_SIZE];
	uint8_t					messageLength;
	uint8_t					txData[MODBUS_TX_MAX_SIZE];
	uint8_t					txIndex; // hangi indexlere ne yazılacağını belirtlemek için
	uint16_t				crc16;
	bool					newSendMessageStatus;	// bir mesaj gönderilip gönderilmeyeceğini kontrol etmek için
}Modbus_Tx_Message_t;


typedef struct
{
	uint8_t 				slaveAddress;
	uint8_t					functionCode;
	uint8_t					rxData[MODBUS_RX_MAX_SIZE];
	uint8_t					rxIndex;
	uint8_t					messageLength;
	Tick_Timer_t			rxTime;			// mesaj alındığında alınma süresi
	uint16_t				crc16;
	bool					newReceiveMessageStatus;	// yeni bir mesaj geldiğinde bu mesajın geldiğini ifade etmek için
}Modbus_Rx_Message_t;

typedef enum
{
	Idle					= 0,
	Send_Request			= 1,	//istek gönderme
	Waiting_For_Reply		= 2,
	Processing_Reply		= 3,	// cevap doğru geldiyse
	Processing_Error		= 4		// yanlış bir durum varsa
}Modbus_State_t;
typedef enum
{
	No_Error				= 0,
	Invalid_Function_Code	= 1,
	Invalid_Data_Address	= 2,
	Invalid_Data_Value	 	= 3,
	Slave_Device_Error		= 4,
	Info_Message			= 5,
	Invalid_CRC				= 6,
	Timeout					= 7,
}Modbus_Error_Code_t;

typedef enum // Modbus_Write_Single_Coil de örneğin led i yakmak için 0xff00 kapatmak için 0x0000
{
	Coil_Out_Status_Off			= 0x0000,
	Coil_Out_Status_On			= 0xFF00
}Modbus_Coil_Status_t;


typedef struct
{
	Modbus_Tx_Message_t		txMessage;
	Modbus_Rx_Message_t		rxMessage;
	Modbus_Mode_t			mode;
	Modbus_State_t			state;
	Modbus_Error_Code_t		errorCode; // hatanın neden kaynaklandığını bilmek için
}Modbus_t;

void Modbus_Master_Control(Modbus_t *modbus);
void Modbus_Read_Coil_Status(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress,uint16_t numberOfCoils);
void Modbus_Read_Input_Status(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress,uint16_t numberOfInputs);
void Modbus_Read_Holding_Register(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress,uint16_t numberOfRegister);
void Modbus_Read_Input_Registers(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress, uint16_t numberOfRegister);
void Modbus_Write_Single_Coil(Modbus_t *modbus, uint8_t slaveId, uint16_t numOfCoil, Modbus_Coil_Status_t status);
void Modbus_Write_Multiple_Coils(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress, uint16_t numOfCoils, uint16_t coilStatus);// bunda write single gibi 0xff ise led aç 0x00 ise kapalı gibi değil doğrudan 1 ya da 0 verilir çünkü birden fazla coile yazılır
void Modbus_Write_Single_Register(Modbus_t *modbus, uint8_t slaveId, uint16_t numOfRegister, uint16_t data);
void Modbus_Write_Multiple_Registers(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress, uint16_t numOfRegisters, uint16_t* data);
uint8_t Modbus_Master_Write(uint8_t *buffer,uint8_t length);
bool areElementsEqual(uint8_t *txArray, uint8_t *rxArray, uint8_t numberOfElemets);

#endif /* OUR_DRIVERS_MODBUS_EX_INC_MODBUS_EX_H_ */
