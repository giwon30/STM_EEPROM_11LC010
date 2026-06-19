/*
 * 11LC010.c
 *
 *  Created on: Jan 9, 2025
 *      Author: giwon30
 */

#include "main.h"

#if 1
///////////////////////////////////
/*
 * 핋수 설정
 * SCIO 핀 OUTPUT_OD 설정 필수!!
 *
 *
 *
 *
 */////////////////////////////////

void InitEEPROM()
{
	  SCIO_HIGH();
	  StandbyPulse();
}


/**
 * func		: ReadStatusRegisterEEPROM
 * param	:
 * brief	:
 * return   : uint8_t ret
 * 			  bit3 : BP1(Block Protection)   - write command "WRSR"
 * 			  bit2 : BP0(Block Protection)   - write command "WRSR"
 * 			  bit1 : WEL(Write Enable Latch) - read only
 * 			  bit0 : WIP(Write-In-Process) 	 - read only
 */
uint8_t ReadStatusRegisterEEPROM()
{
	uint8_t ret = 0;
	uint8_t ack = 0;
	TSS();

	StartHeader();

	SendACK(MAK);
	//delay_us(21);
	DWT_Delay_us(21);

	SendByte(EEP_SLAVE_ADDR);
	SendACK(MAK);

	ack = ReceiveACK();

	if(ack != 1)
	{
	  return 0;
	}
	SendByte(CMD_RDSR);

	SendACK(MAK);
	ack = ReceiveACK();

	if(ack != 1)
	{
	  return 0;
	}
	ret = ReceiveByte();

	SendACK(NOMAK);
	ack = ReceiveACK();
	if(ack != 1)
	{
	  return 0;
	}
	SCIO_HIGH();

	//Twc
	HAL_Delay(10);
	return ret;
}



//max page address : 8page
/**
 * func		: ReadEEPROM
 * param	: uint8_t EEP_page_addr, uint8_t EEP_byte_addr
 * brief	:
 */
uint8_t ReadEEPROM(uint8_t EEP_byte_addr)
{
	uint8_t ret;
	uint8_t ack = 0;
	TSS();
	StartHeader();
	SendACK(MAK);
	delay_us(21);
	//DWT_Delay_us(21);
	SendByte(EEP_SLAVE_ADDR);
	SendACK(MAK);
	ack = ReceiveACK();
	if(ack != 1)
	{
	  return 0;
	}
	SendByte(CMD_READ);
	SendACK(MAK);
	ack = ReceiveACK();
	if(ack != 1)
	{
	  return 0;
	}
	SendByte(0x00);
	SendACK(MAK);
	ack = ReceiveACK();
	if(ack != 1)
	{
	  return 0;
	}
	SendByte(EEP_byte_addr);
	SendACK(MAK);
	ack = ReceiveACK();
	if(ack != 1)
	{
	  return 0;
	}
	ret = ReceiveByte();
	SendACK(NOMAK);
	ack = ReceiveACK();
	SCIO_LOW();

	//Twc
	HAL_Delay(10);
	return ret;
}

uint8_t ReadEEPROMRegisterStatus()
{
	uint8_t ret;
	uint8_t ack = 0;
	TSS();
	StartHeader();
	SendACK(MAK);
	delay_us(21);
	//DWT_Delay_us(21);
	SendByte(EEP_SLAVE_ADDR);
	SendACK(MAK);
	ack = ReceiveACK();
	if(ack != 1)
	{
	  return 0;
	}
	SendByte(CMD_RDSR);
	SendACK(MAK);
	ack = ReceiveACK();
	if(ack != 1)
	{
	  return 0;
	}
	ret = ReceiveByte();
	SendACK(NOMAK);
	ack = ReceiveACK();
	SCIO_LOW();

	//Twc
	HAL_Delay(10);
	return ret;
}

/**
 * func		: WriteEnable
 * param	:
 * brief	:
 */
void WriteEnable()
{
	TSS();

	StartHeader();

	SendACK(MAK);
	delay_us(21);
	//DWT_Delay_us(21);

	SendByte(EEP_SLAVE_ADDR);
	SendACK(MAK);

	//SAK
	if (ReceiveACK() != GPIO_PIN_SET)
	{
		// ACK 수신 실패 처리
		return;
	}
	SendByte(CMD_WREN);


	SendACK(NOMAK);
	//SAK
	if (ReceiveACK() != GPIO_PIN_SET)
	{
		// ACK 수신 실패 처리
		return;
	}
	SCIO_HIGH();


}

/**
 * func		: WriteEEPROM
 * param	: uint8_t EEP_page_addr, uint8_t EEP_byte_addr,uint8_t EEP_data
 * brief	:
 */
void WriteEEPROM(uint8_t EEP_byte_addr,uint8_t EEP_data)
{
	//write enable -> latch set
	WriteEnable();

	//start header
	StartHeader();

	//MAK
	SendACK(MAK);
	delay_us(21);
	//DWT_Delay_us(21);

	//Device Address
	SendByte(EEP_SLAVE_ADDR);
	//MAK
	SendACK(MAK);

	//SAK
    if (ReceiveACK() != GPIO_PIN_SET)
    {
        return;
    }

    //write command
    SendByte(CMD_WRITE);

	//MAK
	SendACK(MAK);

	//SAK
    if (ReceiveACK() != GPIO_PIN_SET)
    {
        return;
    }

    //Word Address MSB
    //max 8page이기 때문에 MSB = 0x00
    SendByte(0x00);

	//MAK
	SendACK(MAK);

	//SAK
    if (ReceiveACK() != GPIO_PIN_SET)
    {
        return;
    }

    //Word Address LSB
    SendByte(EEP_byte_addr);

	//MAK
	SendACK(MAK);

	//SAK
    if (ReceiveACK() != GPIO_PIN_SET)
    {
        return;
    }

    //write data byte
    SendByte(EEP_data);

	//NoMAK
	SendACK(NOMAK);

	//SAK
    if (ReceiveACK() != GPIO_PIN_SET)
    {
        return;
    }
    SCIO_HIGH();
    //Twc
    HAL_Delay(10);
}

/**
 * func		: StandbyPulse
 * param	:
 * brief	:
 */
void StandbyPulse()
{
	SCIO_LOW();
	delay_us(10);
	//DWT_Delay_us(10);
	SCIO_HIGH();
	delay_us(TSTBY);
	//DWT_Delay_us(TSTBY);
}

void TSS()
{
	SCIO_LOW();
	delay_us(10);
	//DWT_Delay_us(10);
}

/**
 * func		: SendBit
 * param	: uint8_t bit
 * brief	:
 */
void SendBit(uint8_t bit)
{
	switch(bit)
	{
		case HIGH :
		{
			SCIO_LOW();
			delay_us(10);
			//DWT_Delay_us(10);
			SCIO_HIGH();
			delay_us(10);
			//DWT_Delay_us(10);
		}
			break;

		case LOW :
		{
			SCIO_HIGH();
			delay_us(10);
			//DWT_Delay_us(10);
			SCIO_LOW();
			delay_us(10);
			//DWT_Delay_us(10);
		}
			break;

		default :
			break;
	}
}

/**
 * func		: SendByte
 * param	: uint8_t byte
 * brief	:
 */
void SendByte(uint8_t byte)
{
	for(int i = 0 ; i < 8 ; i++)
	{
		uint8_t bit = (byte >> (7-i)) & 0x01;
		SendBit(bit);
	}
}

/**
 * func		: ReceiveByte
 * param	:
 * brief	:
 */
uint8_t ReceiveByte()
{
	uint8_t data = 0;

	SCIOPinInput();

    // 비트 단위 수신
    for (int i = 0; i < 8; i++)
    {
        delay_us(10);  // EEPROM이 비트를 출력할 수 있는 시간 확보
    	//DWT_Delay_us(10);

        // 데이터를 읽음
        uint8_t bit = HAL_GPIO_ReadPin(SCIO_GPIO_Port, SCIO_Pin);
        if (bit == GPIO_PIN_SET)
        {
            data |= (1 << (7 - i));
        }
        if(i == 4)
        {
        	delay_us(1);
        	//DWT_Delay_us(1);
        }
        delay_us(10); // EEPROM이 다음 비트를 출력하기 위한 여유 시간
        //DWT_Delay_us(10);
    }
    SCIOPinOutput();

    return data;
}



void SCIOPinInput(void)
{

	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Pin = SCIO_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_INPUT_Init(SCIO_GPIO_Port, &GPIO_InitStruct,SCIO_Pin);


}

void SCIOPinOutput(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = SCIO_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_OUTPUT_Init(SCIO_GPIO_Port, &GPIO_InitStruct,SCIO_Pin);
}


/**
 * func		: ReceiveACK
 * param	:
 * brief	:
 */
uint8_t ReceiveACK(void)
{
	uint8_t ack = 0;
	SCIOPinInput();

	delay_us(10);
	//DWT_Delay_us(10);
	ack = HAL_GPIO_ReadPin(SCIO_GPIO_Port, SCIO_Pin);
	delay_us(8);
	//DWT_Delay_us(10);
	ack = HAL_GPIO_ReadPin(SCIO_GPIO_Port, SCIO_Pin);
	delay_us(2);
	//DWT_Delay_us(2);

    // SCIO를 출력 모드로 복원
    SCIOPinOutput();

    return ack;
}

/**
 * func		: StartHeader
 * param	:
 * brief	:
 */
void StartHeader()
{
	SendByte(STARTHEADER);
}

/**
 * func		: SendACK
 * param	: uint8_t flag
 * brief	:
 */
void SendACK(uint8_t flag)
{
	switch(flag)
	{
		case MAK :
		{
			SendBit(HIGH);
		}
			break;

		case NOMAK :
		{
			SendBit(LOW);
		}
			break;

		default :
			break;
	}
}
void GPIO_INPUT_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init, uint16_t GPIO_Pin)
{
    uint32_t position;
    uint32_t temp;

    /* Check the parameters */
    assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));
    assert_param(IS_GPIO_PIN(GPIO_Pin));
    assert_param(IS_GPIO_MODE(GPIO_Init->Mode));

    // Get pin position from GPIO_Pin (e.g., GPIO_PIN_3 → 3)
    for (position = 0; position < 16; position++)
    {
        if ((GPIO_Pin >> position) & 0x01)
        {
            break;
        }
    }

    /*--------------------- GPIO Mode Configuration ------------------------*/
    if (((GPIO_Init->Mode & GPIO_MODE) == MODE_OUTPUT) ||
        ((GPIO_Init->Mode & GPIO_MODE) == MODE_AF))
    {
        assert_param(IS_GPIO_SPEED(GPIO_Init->Speed));

        // Set speed
        temp = GPIOx->OSPEEDR;
        temp &= ~(GPIO_OSPEEDER_OSPEEDR0 << (position * 2U));
        temp |= (GPIO_Init->Speed << (position * 2U));
        GPIOx->OSPEEDR = temp;

        // Set output type
        temp = GPIOx->OTYPER;
        temp &= ~(GPIO_OTYPER_OT_0 << position);
        temp |= (((GPIO_Init->Mode & OUTPUT_TYPE) >> OUTPUT_TYPE_Pos) << position);
        GPIOx->OTYPER = temp;
    }

    if ((GPIO_Init->Mode & GPIO_MODE) != MODE_ANALOG)
    {
        assert_param(IS_GPIO_PULL(GPIO_Init->Pull));

        // Set pull-up/down
        temp = GPIOx->PUPDR;
        temp &= ~(GPIO_PUPDR_PUPDR0 << (position * 2U));
        temp |= (GPIO_Init->Pull << (position * 2U));
        GPIOx->PUPDR = temp;
    }

    // Set mode
    temp = GPIOx->MODER;
    temp &= ~(GPIO_MODER_MODER0 << (position * 2U));
    temp |= ((GPIO_Init->Mode & GPIO_MODE) << (position * 2U));
    GPIOx->MODER = temp;
}

void GPIO_OUTPUT_Init(GPIO_TypeDef *GPIOx, GPIO_InitTypeDef *GPIO_Init, uint16_t GPIO_Pin)
{
    uint32_t position = 0;
    uint32_t temp;

    /* Check the parameters */
    assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));
    assert_param(IS_GPIO_PIN(GPIO_Pin));
    assert_param(IS_GPIO_MODE(GPIO_Init->Mode));

    // Get actual bit position from GPIO_Pin (e.g., GPIO_PIN_3 → 3)
    for (position = 0; position < 16; position++)
    {
        if ((GPIO_Pin >> position) & 0x1U)
            break;
    }

    /*--------------------- GPIO Mode Configuration ------------------------*/
    if (((GPIO_Init->Mode & GPIO_MODE) == MODE_OUTPUT) ||
        ((GPIO_Init->Mode & GPIO_MODE) == MODE_AF))
    {
        assert_param(IS_GPIO_SPEED(GPIO_Init->Speed));

        // Configure IO Speed
        temp = GPIOx->OSPEEDR;
        temp &= ~(GPIO_OSPEEDER_OSPEEDR0 << (position * 2U));
        temp |= (GPIO_Init->Speed << (position * 2U));
        GPIOx->OSPEEDR = temp;

        // Configure IO Output Type
        temp = GPIOx->OTYPER;
        temp &= ~(GPIO_OTYPER_OT_0 << position);
        temp |= (((GPIO_Init->Mode & OUTPUT_TYPE) >> OUTPUT_TYPE_Pos) << position);
        GPIOx->OTYPER = temp;
    }

    if ((GPIO_Init->Mode & GPIO_MODE) != MODE_ANALOG)
    {
        assert_param(IS_GPIO_PULL(GPIO_Init->Pull));

        // Configure pull-up/pull-down
        temp = GPIOx->PUPDR;
        temp &= ~(GPIO_PUPDR_PUPDR0 << (position * 2U));
        temp |= (GPIO_Init->Pull << (position * 2U));
        GPIOx->PUPDR = temp;
    }

    // Configure MODER (pin mode)
    temp = GPIOx->MODER;
    temp &= ~(GPIO_MODER_MODER0 << (position * 2U));
    temp |= ((GPIO_Init->Mode & GPIO_MODE) << (position * 2U));
    GPIOx->MODER = temp;
}


#endif
