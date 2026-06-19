/*
 * 11LC010.h
 *
 *  Created on: Jan 9, 2025
 *      Author: giwon30
 */

#ifndef INC_11LC010_H_
#define INC_11LC010_H_



#define TSTBY		600
#define SIZEMAX		100
#define HIGH		1
#define LOW			0
#define MAK			1
#define NOMAK		0

#define SCIO_HIGH() HAL_GPIO_WritePin(SCIO_GPIO_Port, SCIO_Pin, GPIO_PIN_SET)
#define SCIO_LOW()  HAL_GPIO_WritePin(SCIO_GPIO_Port, SCIO_Pin, GPIO_PIN_RESET)

#define EEP_SLAVE_ADDR		0xA0

#define STARTHEADER		0x55
#define CMD_READ		0x03
#define CMD_WRITE		0x6C
#define CMD_CRRD		0x06
#define CMD_WREN		0x96
#define CMD_WRSR		0x6E
#define CMD_RDSR		0x05
#define CMD_ALLERASE	0x6D




void StandbyPulse();
void SendBit(uint8_t bit);
void SendByte(uint8_t byte);
void StartHeader();
void SendACK(uint8_t flag);
void WriteEnable();
uint8_t ReceiveByte();
uint8_t ReceiveACK(void);
uint8_t ReadEEPROM(uint8_t EEP_byte_addr);
void WriteEEPROM(uint8_t EEP_byte_addr,uint8_t EEP_data);
void WriteStatusRegister(uint8_t protection_level);
void WritePageEEPROM(uint8_t page_addr_EEP,uint8_t* data_array, uint8_t data_array_size);
void ReadPageEEPROM(uint8_t page_addr_EEP,uint8_t* data_array, uint8_t data_array_size);
uint8_t ReadStatusRegisterEEPROM();
void debugtest();
void EraseAll();
void SCIOPinInput(void);
void SCIOPinOutput(void);
void TSS();
void SCIOSET();
void SCIORESET();
void GPIO_INPUT_Init(GPIO_TypeDef  *GPIOx, GPIO_InitTypeDef *GPIO_Init, uint16_t GPIO_Pin);
void GPIO_OUTPUT_Init(GPIO_TypeDef  *GPIOx, GPIO_InitTypeDef *GPIO_Init, uint16_t GPIO_Pin);
void InitEEPROM();
uint8_t ReadEEPROMRegisterStatus();
#endif /* INC_11LC010_H_ */
