/*
 * modbus_ex.c
 *
 *  Created on: Jan 12, 2026
 *      Author: Burak Ozdemir
 */

#include <string.h>
#include <math.h>
#include "modbus_ex.h"



Tick_Timer_t	idleTime;
Tick_Timer_t waitResponseTime ;
Tick_Timer_t errorTime;

uint8_t komutDurumu ;
uint8_t cikis10Durum;
uint8_t giris1, giris2, giris3, giris4, giris5;

uint16_t analogValue[10];

extern Ring_Buffer_t usart2_InRb;	// alınacak veriler



void Modbus_Master_Control(Modbus_t *modbus) // modbus kontrol fonkisyonu, while da çalışacak ve state leri kontrol edecek
{
	switch(modbus->state)
	{
		case Idle: //Idle: master, mesaj göndermeye hazırdır

			if(modbus->txMessage.newSendMessageStatus && Tick_Timer_Check_Elapsed_Time(&idleTime)) // yeni bir mesaj gelmişse ve başlatılan idleTime dolmuşsa
			{
				// zamanlayıcı başlatılmasının sebebi idle da bir miktar beklemek ne olur ne olmaz diye
				// bir mesaj gönderilmeye hazır
				modbus->state 				= Send_Request;
				modbus->txMessage.newSendMessageStatus = false;
				modbus->txMessage.txIndex 	= 0;
				Tick_Timer_Stop_Time(&idleTime); // idle time durdurulur
			}
			break;

		case Send_Request:	//sorgu talebi gönderilir. adu ve pdu burada mesaja eklenir

			/*											--------------- ADU -----------------
			 ADU -> SlaveID + Func Code. + Data + CRC   | slaveID | Func. Code | Data | CRC |
			 PDU -> Func Code + Data							   ------ PDU --------


			 NOT: | slaveID | Func. Code | Başlangıç biti Hi | Başlangıç biti Lo | Hedef Sayısı Hi | Hedef Sayısı Lo | CRC Lo | CRC Hi |
			 	  |-1 byte-|-- 1byte--	 | ----------- 2 byte(16bit) -------------| ---------- 2 byte(16bit) ----------  --- 2 byte ---

			 	  senin txData tipin uint8_t yani 8 bitlik ama senin startAddress,numOfRegisters vs 16 bit yani 2 byte.
			 	  bunları txData ile göndermek için bunları 8 bit 8 bit göndermen lazım. önce MSB sonra LSB kısmı yani önce Hi sonra Lo

				  NOT : CRC gönderilirken önce LSB sonra MSB gönderilir. yani önce Lo sonra Hi
			 */
			modbus->txMessage.txData[modbus->txMessage.txIndex++] = modbus->txMessage.slaveAddress; // 0. indekse ilk kısma yani slaveID gelir, txMessage.txIndex++ bir sonraki index için
			modbus->txMessage.txData[modbus->txMessage.txIndex++] = modbus->txMessage.funtionCode;	// 1. indekse fonk. kodu gelir



			switch(modbus->txMessage.funtionCode)
			{
				case Read_Coil_Status: 	// Data
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Hi.
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Lo. yani önce msb sonra lsb
					break;
				case Read_Input_Status: // Read_Coil_Status ile aynı yapı zaten
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Hi.
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Lo. yani önce msb sonra lsb
					break;
				case Read_Holding_Registers:

					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Hi.
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Lo. yani önce msb sonra lsb

					break;
				case Read_Input_Registers:

					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Hi.
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.numOfRegisters); // 16 bitlik yazılacak hedef sayısı Lo. yani önce msb sonra lsb

					break;
				case Write_Single_Coil:

					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.writeData[0]);
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.writeData[0]);
					break;

				case Write_Single_Register:

					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.writeData[0]);
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.writeData[0]);

					break;
				case Write_Multiple_Coils:

					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.numOfRegisters);
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.numOfRegisters);
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.writeData[0]);	// Bayt Sayısını belirt
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.writeData[1]);	// yazılacak veri msb
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.writeData[1]);	// yazılacak veri lsb

					break;
				case Write_Multiple_Registers:

					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Hi kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.startAddress); // 16 bitlik başl. adresinin Lo kısmı
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.numOfRegisters);
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.numOfRegisters);
					modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.writeData[0]);	// Bayt Sayısını belirt
					for(int i = 1; i <= modbus->txMessage.numOfRegisters; i++)
					{
						modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.writeData[i]);
						modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.writeData[i]);   // her for bitimi bir register a yazılacak veriyi oluşturur(datayı değil)
					}
					break;

			}



			modbus->txMessage.crc16 = 0xFF;
			modbus->txMessage.crc16 = CRC16_Calculate_LookUp_Table(modbus->txMessage.txData, modbus->txMessage.txIndex);
			modbus->txMessage.txData[modbus->txMessage.txIndex++] = LSB(modbus->txMessage.crc16); // 16 bitlik datanın önce LSB(bunda önce LSB yani Lo)
			modbus->txMessage.txData[modbus->txMessage.txIndex++] = MSB(modbus->txMessage.crc16); // 16 bitlik datanın MSB si

			Ring_Buffer_Clear(&usart2_InRb); // usart2In bufferını temizler

			Modbus_Master_Write(modbus->txMessage.txData, modbus->txMessage.txIndex);

			Tick_Timer_Set_Time(&waitResponseTime, 1000); // bizim timeout için başattığımız timer.1 saniye içinde cevap gelmesi lazım

			modbus->state = Waiting_For_Reply;

			break;

		case Waiting_For_Reply:	// cevap beklenir
											// bu 2 yi indeks gibi düşün yani 0,1,2 kısımları alındıysa gibi düşün (slave adresi + fonk. kodu + bayt sayısı)
			if(usart2_InRb.writePoint > 2)	// 0 dan büyükse bu index demek ki içinde veri var mesaj geldi. bunu bilgi sayısı gibi düşün
				modbus->rxMessage.newReceiveMessageStatus = true;

			if(modbus->rxMessage.newReceiveMessageStatus) // eğer waitResponseTime içinde bu timer kadar yani 1 sn içinde yanıt gelirse
			{
				// zamanı resetle
				// gelen mesajdan cihaz adres bilgisini çek ve istediğin slave cihazdan mı gelmiş diye kontrol et
				modbus->rxMessage.slaveAddress = usart2_InRb.pBuffer[0];
				if(modbus->rxMessage.slaveAddress == modbus->txMessage.slaveAddress) // slave e gönderilen adres bilgisi ile slave den gelen adres bilgisi aynımı
				{
					// yanıt, istenilen slave cihazdan geldi, mesajı işle
					modbus->state = Processing_Reply;
					modbus->rxMessage.newReceiveMessageStatus = false;
				}
				else
				{
					// gelen yanıt farklı bir slave cihazdan geldi. yoksay ve bekle
					// Ring buffer ı temizle
					Ring_Buffer_Clear(&usart2_InRb);
				}

			}
			else	// eğer belirtilen zaman içinde yanıt gelmezse
			{
				if(Tick_Timer_Check_Elapsed_Time(&waitResponseTime)) // eğer mesaj gelmediyse waitResponseTime ve dolduysa
				{
					modbus->errorCode = Timeout; // Processing_Error gitme sebebi Timeout dır.
					modbus->state = Processing_Error; // Processing_Error case ine git
					Tick_Timer_Set_Time(&errorTime, 1000); // eğer bir error oluşursa Processing_Error a gitsin ve belirli bir süre sonra tekrar idle a gitsin diye
				}

			}

			break;
		case Processing_Reply:	// bekleme sırasında cevap doğru bir şekilde gelirse işlenir
			//  1. gelen mesajdan fonk. kodunu çek
			modbus->rxMessage.functionCode = usart2_InRb.pBuffer[1];
			//  2. gelen fonks. kodunu kontrol et
			if((modbus->rxMessage.functionCode & 0x7F ) != modbus->txMessage.funtionCode) // slave e gönderdiğin fonk kod ile slave den gelen fonk kod aynı olmalı
			{																			  //  0x7F in sebebi 8 bitlik bu fonk. kodunda MSB biti 1 olursa hata vardı hatırla
				modbus->errorCode = Invalid_Function_Code;
				Tick_Timer_Set_Time(&errorTime, 1000); // eğer bir error oluşursa Processing_Error a gitsin ve belirli bir süre sonra tekrar idle a gitsin diye
				modbus->state = Processing_Error;
			}
				//istisna kodu yani hata var mı diye kontrol et
			if(bitRead(modbus->rxMessage.functionCode,7)) // fon. kodunun 7. biti(8 yani) 1 mi diye bakılır eğer 1 ise hata vardır
			{
				modbus->errorCode = usart2_InRb.pBuffer[2]; // gelen veri paketinde hata belirtilmişse hatanın sebebi çekilir
				Tick_Timer_Set_Time(&errorTime, 1000); // eğer bir error oluşursa Processing_Error a gitsin ve belirli bir süre sonra tekrar idle a gitsin diye
				modbus->state = Processing_Error;
			}

			// gelen data uzunluğunu al

			if(modbus->rxMessage.messageLength == 0 && modbus->rxMessage.functionCode <= Read_Input_Registers) // mesaj gelmediyse ve fonk. kodu Read_Input_Registers a kadar. çünkü write fonk kodlarında farklı bir yapı var
			{																	// gerçek data uzunluğu
				modbus->rxMessage.messageLength = usart2_InRb.pBuffer[2] + 5;  // pBuffer[2],slave in kaç byte veri göndereceğini söyler. 5 -> 1 byte slaveId,1 byte fonk kod, 1 byte byte miktarı,2 byte crc
			}
			else if(modbus->rxMessage.functionCode >= Write_Single_Coil) // okuma işleminde alınan cevap ile yazma işleminde alınan cevap yapısı bir değil
			{
				modbus->rxMessage.messageLength = modbus->txMessage.txIndex;

				if(modbus->rxMessage.functionCode == Write_Multiple_Coils || modbus->rxMessage.functionCode == Write_Multiple_Registers)
					modbus->rxMessage.messageLength = 8; // 8 bit cevap dönüyor
			}
			// tüm dataları bekle
			if(usart2_InRb.writePoint >= modbus->rxMessage.messageLength && modbus->rxMessage.messageLength != 0) // usart2_InRb.writePoint hesapşanan messageLength e eşit veya büyükse tüm datalar gelmiştir
			{
				modbus->rxMessage.messageLength= 0 ;
				// CRC kontrolü yap
				modbus->rxMessage.crc16 = 0xFFFF;
				memcpy(modbus->rxMessage.rxData,usart2_InRb.pBuffer,usart2_InRb.writePoint);
				modbus->rxMessage.rxIndex = usart2_InRb.writePoint; // kaç eleman geldiği alındı
				modbus->rxMessage.crc16 = CRC16_Calculate_LookUp_Table(modbus->rxMessage.rxData,(modbus->rxMessage.rxIndex -2)); // 2 byte çıkarılmasının sebebi slave den gelen paketin sonundaki CRC bilgisini çıkarmak
				if(LSB(modbus->rxMessage.crc16) != modbus->rxMessage.rxData[modbus->rxMessage.rxIndex - 2] ||
				  (MSB(modbus->rxMessage.crc16) != modbus->rxMessage.rxData[modbus->rxMessage.rxIndex - 1]))
				{
					// CRC Error
					modbus->errorCode = Invalid_CRC;
					Tick_Timer_Set_Time(&errorTime, 1000); // eğer bir error oluşursa Processing_Error a gitsin ve belirli bir süre sonra tekrar idle a gitsin diye
					modbus->state 	  = Processing_Error;
				}
				// tüm veriler doğru geldi veriler işle artık
				if(modbus->state  != Processing_Error) // eğer state Processing_Error değilse buraya girer yani her şey doğru
				{
					switch(modbus->rxMessage.functionCode)
					{
					case Read_Coil_Status:
						// . . .
						cikis10Durum = bitRead(modbus->rxMessage.rxData[3], 0);
						break;
					case Read_Input_Status:

						giris1 = bitRead(modbus->rxMessage.rxData[3], 0); // 3.indekste data olacak
						giris2 = bitRead(modbus->rxMessage.rxData[3], 1);
						giris3 = bitRead(modbus->rxMessage.rxData[3], 2);
						giris4 = bitRead(modbus->rxMessage.rxData[3], 3);
						giris5 = bitRead(modbus->rxMessage.rxData[3], 4);

						break;

					case Read_Holding_Registers:
							uint8_t dataLength = modbus->rxMessage.rxData[2] / 2; // gelen mesajın 2.indeksinde olur. kaç tane veri okuman gerektiğini belirtir
																					// veri 16 bit geldiği için bunu 8 bite dönüştür. 2 ye bölersen kaç data okuyacağını bulursun

							uint8_t index = 3;

							for(int i = 0; i < dataLength; i++)
							{						 	// LSB													// MSB
								analogValue[i] = (modbus->rxMessage.rxData[(index + 1) + i]) | (modbus->rxMessage.rxData[index + i] << 8);
								index += 1;
							}

							/*

							 Modbus_Read_Holding_Register(&modbus, 5, 0, 3); ile 3 byte okuyacağım diye gönderdim

							 05 | 03 | 06 | 2B 02 | 9A 02 | 09 03 | A5 27

							 Ben simply de 16 bit veri gönder dedim. ayrıca High Byte first işaretli değildi onu işsartledim ama sonradan :)
							 burada verilerde normalde önce Hi sonra Lo gelir işaretlemediğim için önce Lo sonra Hi geldi

							 06 -> simply 8 bit 8 bit gönderiyor verileri. biz 3 tane 16 byte biz istedik haliyle 6 tane 8 bit gönderir.
							 	   ama biz bunu kodda 2 ye bölüp 3 tane 16 byte veri gelmiş diye anladık. yani bu kısım gelen veri saysı

							 2B 02 -> 0. veri -> Lo Hi(normalde Hi Lo olmalı. işaretledikten sonra oldu)
							 9A 02 -> 1. veri -> Lo Hi(normalde Hi Lo olmalı. işaretledikten sonra oldu)
							 09 03 -> 2. veri -> Lo Hi(normalde Hi Lo olmalı. işaretledikten sonra oldu)

							 A5 27 -> CRC kısmı
							*/

							break;

					case Read_Input_Registers:
						uint8_t readInputDataLength = modbus->rxMessage.rxData[2] / 2; // gelen mesajın 2.indeksinde olur. kaç tane veri okuman gerektiğini belirtir
																				// veri 16 bit geldiği için bunu 8 bite dönüştür. 2 ye bölersen kaç data okuyacağını bulursun

						uint8_t readInputindex = 3;

						for(int i = 0; i < readInputDataLength; i++)
						{						 	// LSB													// MSB
							analogValue[i] = (modbus->rxMessage.rxData[(readInputindex + 1) + i]) | (modbus->rxMessage.rxData[readInputindex + i] << 8);
							readInputindex += 1;
						}
						break;
					case Write_Single_Coil: // burada slave e gönderilen mesajın aynısı geri döner cevap olarak

						if(areElementsEqual(modbus->txMessage.txData, modbus->rxMessage.rxData, modbus->txMessage.txIndex) == true)
						{
							// Gönderiğimiz komut başarılı sonuçlandı
							komutDurumu = 2;
						}
						else
						{
							// Gönderdiğimiz komut çalışmadı
							komutDurumu = 1;
						}
						break;
					case Write_Multiple_Coils:
						if(modbus->rxMessage.rxData[5] == modbus->txMessage.numOfRegisters) // gönderilen paketteki yazılacak veri sayısı ile dönen yanıttaki veri sayısı aynı olmalı
						{
							// Gönderiğimiz komut başarılı sonuçlandı
							komutDurumu = 2;
						}
						else
						{
							komutDurumu = 1;
							// Gönderdiğimiz komut çalışmadı
						}

						break;

					case Write_Single_Register:
						if(areElementsEqual(modbus->txMessage.txData, modbus->rxMessage.rxData, modbus->txMessage.txIndex) == true) // gönderdiğin data ile aldığın data eşitse ve
																																	// ne kadar data gönderip o kadar data aldıysan
						{
							// Gönderiğimiz komut başarılı sonuçlandı
							komutDurumu = 2;
						}
						else
						{
							// Gönderdiğimiz komut çalışmadı
							komutDurumu = 1;
						}
						break;

					case Write_Multiple_Registers:
						if(modbus->rxMessage.rxData[5] == modbus->txMessage.numOfRegisters) // gönderilen paketteki yazılacak veri sayısı ile dönen yanıttaki veri sayısı aynı olmalı
						{
							// Gönderiğimiz komut başarılı sonuçlandı
							komutDurumu = 2;
						}
						else
						{
							komutDurumu = 1;
							// Gönderdiğimiz komut çalışmadı
						}
						break;

					}
					modbus->state = Idle;
				}
			}


			break;

		case Processing_Error:	//hata durumu yönetilir

			if(Tick_Timer_Check_Elapsed_Time(&errorTime)) // errorTime zamanı yani timer ı doldu mu diye kontrol eder
			{
				modbus->state = Idle;
			}


			break;

		default:
			break;
	}
}

uint8_t Modbus_Master_Write(uint8_t *buffer,uint8_t length) // len kadar uzunluğundaki bufferı gönderir
{
	// ikisi de 1 ise mesaj göndermeye hazır, aslında burada göndermek için hazırlıyoruz
	HAL_GPIO_WritePin(TX_RX_EN1_GPIO_Port,TX_RX_EN1_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(TX_RX_EN2_GPIO_Port,TX_RX_EN2_Pin,GPIO_PIN_SET);

	if(HAL_UART_Transmit(&huart1, buffer, length, HAL_MAX_DELAY) == HAL_OK) // uart gönderimi başarılı
	{
		//mesaj gönderildikten sonra 0 a çekilmesi lazım
		HAL_GPIO_WritePin(TX_RX_EN1_GPIO_Port, TX_RX_EN1_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(TX_RX_EN2_GPIO_Port, TX_RX_EN2_Pin, GPIO_PIN_RESET);
		return HAL_OK;
	}
	else	// uart gönderimi başarısız
	{
		//mesaj gönderildikten sonra 0 a çekilmesi lazım
		HAL_GPIO_WritePin(TX_RX_EN1_GPIO_Port, TX_RX_EN1_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(TX_RX_EN2_GPIO_Port, TX_RX_EN2_Pin, GPIO_PIN_RESET);
		return HAL_ERROR;
	}
}

void Modbus_Read_Coil_Status(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress,uint16_t numberOfCoils)
{
	modbus->txMessage.funtionCode    		= Read_Coil_Status;
	modbus->txMessage.slaveAddress   		= slaveId;
	modbus->txMessage.startAddress   		= startAddress;
	modbus->txMessage.numOfRegisters 		= numberOfCoils;

    if( modbus->state == Idle && !modbus->txMessage.newSendMessageStatus )
    {
    	modbus->txMessage.newSendMessageStatus 	= true; // yeni mesaj gönderirken true yapılır
    	Tick_Timer_Set_Time(&idleTime, 100); // zamanlayıcı başlatılır
    }

}
void Modbus_Read_Input_Status(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress,uint16_t numberOfInputs)
{
	modbus->txMessage.funtionCode    		= Read_Input_Status;
	modbus->txMessage.slaveAddress   		= slaveId;
	modbus->txMessage.startAddress   		= startAddress;
	modbus->txMessage.numOfRegisters 		= numberOfInputs;

    if( modbus->state == Idle && !modbus->txMessage.newSendMessageStatus )
    {
    	modbus->txMessage.newSendMessageStatus 	= true; // yeni mesaj gönderirken true yapılır
    	Tick_Timer_Set_Time(&idleTime, 100); // zamanlayıcı başlatılır
    }

}

void Modbus_Read_Holding_Register(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress,uint16_t numberOfRegister)
{
	modbus->txMessage.funtionCode    		= Read_Holding_Registers;
	modbus->txMessage.slaveAddress   		= slaveId;
	modbus->txMessage.startAddress   		= startAddress;
	modbus->txMessage.numOfRegisters 		= numberOfRegister;

    if( modbus->state == Idle && !modbus->txMessage.newSendMessageStatus )
    {
    	modbus->txMessage.newSendMessageStatus 	= true; // yeni mesaj gönderirken true yapılır
    	Tick_Timer_Set_Time(&idleTime, 100); // zamanlayıcı başlatılır
    }
}

void Modbus_Read_Input_Registers(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress, uint16_t numberOfRegister)
{
	modbus->txMessage.funtionCode			= Read_Input_Registers;
	modbus->txMessage.slaveAddress			= slaveId;
	modbus->txMessage.startAddress			= startAddress;
	modbus->txMessage.numOfRegisters		= numberOfRegister;

	if(modbus->state == Idle && !modbus->txMessage.newSendMessageStatus)
	{
		modbus->txMessage.newSendMessageStatus = true;
		Tick_Timer_Set_Time(&idleTime, 100);
	}
}

void Modbus_Write_Single_Coil(Modbus_t *modbus, uint8_t slaveId, uint16_t numOfCoil, Modbus_Coil_Status_t status)
{
	// Modbus_Write_Single_Coil de örneğin led i yakmak için 0xff00 kapatmak için 0x0000
	modbus->txMessage.funtionCode    		= Write_Single_Coil;
	modbus->txMessage.slaveAddress   		= slaveId;
	modbus->txMessage.startAddress   		= numOfCoil;

	modbus->txMessage.writeData[0] = status;

    if( modbus->state == Idle && !modbus->txMessage.newSendMessageStatus )
    {
    	modbus->txMessage.newSendMessageStatus 	= true; // yeni mesaj gönderirken true yapılır
    	Tick_Timer_Set_Time(&idleTime, 100); // zamanlayıcı başlatılır
    }
}
void Modbus_Write_Multiple_Coils(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress, uint16_t numOfCoils, uint16_t coilStatus)
{
	modbus->txMessage.funtionCode			= Write_Multiple_Coils;
	modbus->txMessage.slaveAddress			= slaveId;
	modbus->txMessage.startAddress			= startAddress;
	modbus->txMessage.numOfRegisters		= numOfCoils;

	modbus->txMessage.writeData[0] = (ceil((double)numOfCoils / 8)); // ceil, ondalık değeri yukarı yuvarlar örn. 1.1 i 2 ye yuvarlar. ceil double parametre alır
	modbus->txMessage.writeData[1] = coilStatus;

	if(modbus->state == Idle && !modbus->txMessage.newSendMessageStatus)
	{
		modbus->txMessage.newSendMessageStatus = true;
		Tick_Timer_Set_Time(&idleTime, 100);
	}
}

void Modbus_Write_Single_Register(Modbus_t *modbus, uint8_t slaveId, uint16_t numOfRegister, uint16_t data)
{
	modbus->txMessage.funtionCode			= Write_Single_Register;
	modbus->txMessage.slaveAddress			= slaveId;
	modbus->txMessage.startAddress			= numOfRegister;

	modbus->txMessage.writeData[0] = data;

	if(modbus->state == Idle && !modbus->txMessage.newSendMessageStatus)
	{
		modbus->txMessage.newSendMessageStatus = true;
		Tick_Timer_Set_Time(&idleTime, 100);
	}
}

void Modbus_Write_Multiple_Registers(Modbus_t *modbus, uint8_t slaveId, uint16_t startAddress, uint16_t numOfRegisters, uint16_t* data)
{
	modbus->txMessage.funtionCode			= Write_Multiple_Registers;
	modbus->txMessage.slaveAddress			= slaveId;
	modbus->txMessage.startAddress			= startAddress;
	modbus->txMessage.numOfRegisters		= numOfRegisters;

	modbus->txMessage.writeData[0] = numOfRegisters * 2;

	for(int i = 0; i < numOfRegisters; i++)
	{
		modbus->txMessage.writeData[i + 1] = data[i];
	}

	if(modbus->state == Idle && !modbus->txMessage.newSendMessageStatus)
	{
		modbus->txMessage.newSendMessageStatus = true;
		Tick_Timer_Set_Time(&idleTime, 100);
	}
}


bool areElementsEqual(uint8_t *txArray, uint8_t *rxArray, uint8_t numberOfElemets) // iki diziyi karşılaştırır.yani tx dizisi ile salve den gelen rx dizisini
{
	for(int i = 0; i < numberOfElemets; i++)
	{
		if(txArray[i] != rxArray[i])
			return false;
	}

	return true;
}








