/*
 * conversion_TCP_to_RTU.c
 *
 *  Created on: 2020. 3. 12.
 *      Author: KIKI
 */
///////////////////////////////////////////////////////////////////////////////
//Include files                                                              //
///////////////////////////////////////////////////////////////////////////////
#include "conversion_TCP_to_RTU.h"
#include <math.h>
//#incude <stdint.h>
//variables

uint8_t ringBufferReceivedByteCount = 0;
uint8_t  rs485_rx_buff[RX_BUFFER_SIZE];
extern uint16_t Slave_timeout;

//volatile bool txOnGoing = false;
//volatile bool rxOnGoing = false;

//Various buffers
uint8_t rxRingBuffer[RX_RING_BUFFER_SIZE] = {0};
uint8_t modbus_error_code[6] = {0};



static const uint16_t wCRCTable[] = {
	0X0000, 0XC0C1, 0XC181, 0X0140, 0XC301, 0X03C0, 0X0280, 0XC241,
	0XC601, 0X06C0, 0X0780, 0XC741, 0X0500, 0XC5C1, 0XC481, 0X0440,
	0XCC01, 0X0CC0, 0X0D80, 0XCD41, 0X0F00, 0XCFC1, 0XCE81, 0X0E40,
	0X0A00, 0XCAC1, 0XCB81, 0X0B40, 0XC901, 0X09C0, 0X0880, 0XC841,
	0XD801, 0X18C0, 0X1980, 0XD941, 0X1B00, 0XDBC1, 0XDA81, 0X1A40,
	0X1E00, 0XDEC1, 0XDF81, 0X1F40, 0XDD01, 0X1DC0, 0X1C80, 0XDC41,
	0X1400, 0XD4C1, 0XD581, 0X1540, 0XD701, 0X17C0, 0X1680, 0XD641,
	0XD201, 0X12C0, 0X1380, 0XD341, 0X1100, 0XD1C1, 0XD081, 0X1040,
	0XF001, 0X30C0, 0X3180, 0XF141, 0X3300, 0XF3C1, 0XF281, 0X3240,
	0X3600, 0XF6C1, 0XF781, 0X3740, 0XF501, 0X35C0, 0X3480, 0XF441,
	0X3C00, 0XFCC1, 0XFD81, 0X3D40, 0XFF01, 0X3FC0, 0X3E80, 0XFE41,
	0XFA01, 0X3AC0, 0X3B80, 0XFB41, 0X3900, 0XF9C1, 0XF881, 0X3840,
	0X2800, 0XE8C1, 0XE981, 0X2940, 0XEB01, 0X2BC0, 0X2A80, 0XEA41,
	0XEE01, 0X2EC0, 0X2F80, 0XEF41, 0X2D00, 0XEDC1, 0XEC81, 0X2C40,
	0XE401, 0X24C0, 0X2580, 0XE541, 0X2700, 0XE7C1, 0XE681, 0X2640,
	0X2200, 0XE2C1, 0XE381, 0X2340, 0XE101, 0X21C0, 0X2080, 0XE041,
	0XA001, 0X60C0, 0X6180, 0XA141, 0X6300, 0XA3C1, 0XA281, 0X6240,
	0X6600, 0XA6C1, 0XA781, 0X6740, 0XA501, 0X65C0, 0X6480, 0XA441,
	0X6C00, 0XACC1, 0XAD81, 0X6D40, 0XAF01, 0X6FC0, 0X6E80, 0XAE41,
	0XAA01, 0X6AC0, 0X6B80, 0XAB41, 0X6900, 0XA9C1, 0XA881, 0X6840,
	0X7800, 0XB8C1, 0XB981, 0X7940, 0XBB01, 0X7BC0, 0X7A80, 0XBA41,
	0XBE01, 0X7EC0, 0X7F80, 0XBF41, 0X7D00, 0XBDC1, 0XBC81, 0X7C40,
	0XB401, 0X74C0, 0X7580, 0XB541, 0X7700, 0XB7C1, 0XB681, 0X7640,
	0X7200, 0XB2C1, 0XB381, 0X7340, 0XB101, 0X71C0, 0X7080, 0XB041,
	0X5000, 0X90C1, 0X9181, 0X5140, 0X9301, 0X53C0, 0X5280, 0X9241,
	0X9601, 0X56C0, 0X5780, 0X9741, 0X5500, 0X95C1, 0X9481, 0X5440,
	0X9C01, 0X5CC0, 0X5D80, 0X9D41, 0X5F00, 0X9FC1, 0X9E81, 0X5E40,
	0X5A00, 0X9AC1, 0X9B81, 0X5B40, 0X9901, 0X59C0, 0X5880, 0X9841,
	0X8801, 0X48C0, 0X4980, 0X8941, 0X4B00, 0X8BC1, 0X8A81, 0X4A40,
	0X4E00, 0X8EC1, 0X8F81, 0X4F40, 0X8D01, 0X4DC0, 0X4C80, 0X8C41,
	0X4400, 0X84C1, 0X8581, 0X4540, 0X8701, 0X47C0, 0X4680, 0X8641,
	0X8201, 0X42C0, 0X4380, 0X8341, 0X4100, 0X81C1, 0X8081, 0X4040
};

/*
void ModbusLPUART4Init(uint32_t Baud, uint8_t Datasize, uint8_t *Parity, uint8_t StopBit)
{
	//LPUART RTS pin(GPIO) config and initialize
	GPIO_PinInit(RTS_PIN, RTS_PIN_MASK, &rts_configuart);
	MODBUS_TX_ENABLE();					//Set RTS bit of UART4 for Transmit request
        
	//LPUART Configuration and initialize
	LPUART_GetDefaultConfig(&UART4_config);
        
        UART4_config.baudRate_Bps = Baud;
        
        if(Datasize == 8)
        {
                UART4_config.dataBitsCount = kLPUART_EightDataBits;
        }
        else if(Datasize == 7)
        {
                UART4_config.dataBitsCount = kLPUART_SevenDataBits;
        }
        else
        {
                UART4_config.dataBitsCount = kLPUART_EightDataBits;
              //Databits will be default (kLPUART_EightDataBits)  
        }
        
        if(!strcmp(Parity,"Even"))
        {
                UART4_config.parityMode = kLPUART_ParityEven;
        }
        else if(!strcmp(Parity,"Odd"))
        {
                UART4_config.parityMode = kLPUART_ParityOdd;
        }
        else
        {
                UART4_config.parityMode = kLPUART_ParityDisabled;
              //parity will be default (kLPUART_ParityDisabled) 
        }
        
        if(StopBit == 1)
        {
                UART4_config.stopBitCount = kLPUART_OneStopBit;
        }
        else if(StopBit == 2)
        {
                UART4_config.stopBitCount = kLPUART_TwoStopBit;
        }
        else
        {
                UART4_config.stopBitCount = kLPUART_OneStopBit;
              //Databits will be default (kLPUART_OneStopBit)  
        }
        
//	UART4_config.baudRate_Bps = 9600U;
	UART4_config.enableTx = true;
	UART4_config.enableRx = true;
	//Init LPUART
	LPUART_Init(MODBUS_LPUART, &UART4_config, MODBUS_LPUART_CLK_FREQ);
	//Create Handler for UART
	LPUART_TransferCreateHandle(MODBUS_LPUART, &UART4_Handle, LPUART4UserCallBack, NULL);
	//Start transfer to Ring Buffer
	LPUART_TransferStartRingBuffer(MODBUS_LPUART, &UART4_Handle, rxRingBuffer, RX_RING_BUFFER_SIZE);
}*/

uint16_t ModbusCRC16(const uint8_t *nData, uint8_t wLength)
{
	uint8_t nTemp;
	uint16_t wCRCWord = 0xFFFF;
	while (wLength--)
	{
		nTemp = *nData++ ^ wCRCWord;
		wCRCWord >>= 8;
		wCRCWord ^= wCRCTable[nTemp];
	}
	return wCRCWord;
}

uint8_t ModbusRead(struct ModbusEth *mHandle)	// Function Code 03
{
	int i = 0;	
	uint16_t modbusCRC16 = 0;   //Stores CRC 16 Modbus so that we can put it individually in the string for calculating CRC 16 Modbus
	uint16_t timeOut = 0;
	uint8_t modbusCommand[8] = {0};					//Define Request String Buffer
      	size_t receiveBufferByteCount = 0;
	
	uint16_t result;

	//reset all recieve buffers
	memset(mHandle->rxBuff, 0, RX_BUFFER_SIZE);			//clear Receive Buffer initially
	memset(mHandle->readRegResp, 0, READ_REG_BUFFER_SIZE);		//clear Read Register Response Buffer initially
        memset(rxRingBuffer, 0, RX_RING_BUFFER_SIZE);		        //clear Ring Buffer
	
			
	if(ringBufferReceivedByteCount != 0)
	{
		//PRINTF("[Modbus] : Ring Buffer Byte count != 0. It's %d. Clear it for further smooth reading.\r\n",ringBufferReceivedByteCount);
		//LPUART_TransferReceiveNonBlocking(MODBUS_LPUART, &UART4_Handle, &UART4_RX_transfer_Handle, &ringBufferReceivedByteCount);
		//Stop Ring Buffer
		MODBUS_DELAY_MSEC(100);
		//Start transfer to Ring Buffer
		ringBufferReceivedByteCount = 0;
		//reset all recieve buffers
		memset(mHandle->rxBuff, 0, RX_BUFFER_SIZE);			//clear Receive Buffer initially
		memset(mHandle->readRegResp, 0, READ_REG_BUFFER_SIZE);		//clear Read Register Response Buffer initially
		memset(rxRingBuffer, 0, RX_RING_BUFFER_SIZE);		        //clear Ring Buffer
	}
	
	//Create Request String
        for(int ij=0; ij<6;ij++)
        {
                modbusCommand[ij] = mHandle->MCommand[ij];
        }
        
        mHandle->SlaveID = modbusCommand[0];				//Slave Id
        mHandle->Fx = modbusCommand[1];					//function Code
        //Seperate LSB and MSB of Address
        mHandle->Address = (((modbusCommand[2] & 0xFF) << 8) | (modbusCommand[3] & 0xFF));
        mHandle->noOfRegRead = (((modbusCommand[4] & 0xFF) << 8) | (modbusCommand[5] & 0xFF));

        result =  ((mHandle->noOfRegRead) >> 3);
    //    printf("No of byte received ****from slave %d,%d\r\n",mHandle->noOfRegRead,result);


        if(mHandle->Fx== 01 || mHandle->Fx== 02){
            mHandle->noOfRespBytes =   ((mHandle->noOfRegRead) >> 3) + 6;	//calculate total Byte size for receive
        }
        else
        {
            mHandle->noOfRespBytes = (((((modbusCommand[4] & 0xFF) << 8) | (modbusCommand[5] & 0xFF)) * 2) + 5);	//calculate total Byte size for receive
        }
//			mHandle->noOfRespBytes = (((((modbusCommand[4] & 0xFF) << 8) | (modbusCommand[5] & 0xFF)) * 2) + 5);	//calculate total Byte size for receive
        receiveBufferByteCount = mHandle->noOfRespBytes;
      //  printf("No of byte received after from slave %d\r\n",mHandle->noOfRegRead);
	//Getting CRC 16 Modbus
	modbusCRC16 = ModbusCRC16(mHandle->MCommand, 6);
	//Seperate LSB and MSB f CRC 16 Modbus so that we can put it in request string for fetching data from Slave Modbus device
	modbusCommand[6] = (modbusCRC16) & 0xFF;		//LSB //6
        modbusCommand[7] = (modbusCRC16 >> 8) & 0xFF;		//MSB //7
              
       // modbusCommand[8] = modbusCommand[7];
      //  modbusCommand[9] = modbusCommand[7];
        
           
 /*       printf("Command in ModnusFn: ");  //start enble mod bus quiry 
        for(uint8_t counteri = 0; counteri <8; counteri++)
        {
             printf("%02X ",modbusCommand[counteri]);   
        }
        printf("\r\n"); //end enable*/
	
	//Configure TX transfer Handler
	//UART4_TX_transfer_Handle.data = modbusCommand;
	//UART4_TX_transfer_Handle.dataSize = MODBUS_COMMAND_LENGTH;

	//Configure RX transfer Handler
//	UART4_RX_transfer_Handle.data = mHandle->rxBuff;
//	UART4_RX_transfer_Handle.dataSize = mHandle->noOfRespBytes;
	
	//Access UART For transmitting Modbus Command and receiving Modbus Response
	send_rs485_request(modbusCommand,MODBUS_COMMAND_LENGTH); //send rs485 modbus command 
              
	//MODBUS_DELAY_MSEC(DELAY_MODBUS_TIMEOUT);	//Wait timeout time //receiving rs485 response
        
	timeOut = (mHandle->responseTimeout)+Slave_timeout;	//timeout for receiving response
      	while(timeOut--)
	{
		//Get received byte count in Ring Buffer
		//ringBufferReceivedByteCount = LPUART_TransferGetRxRingBufferLength(MODBUS_LPUART, &UART4_Handle);
		//Store received byte count to struct variable to use it in future
		mHandle->rxBuffCount = ringBufferReceivedByteCount;
                
 		//PRINTF("[Modbus-1] : Receiving Byte COUNT:%d | timeOut : %d.\r\n",mHandle->rxBuffCount,timeOut);
		
		//Check if it is equal to what we define in structure
		if((mHandle->rxBuffCount) >= (mHandle->noOfRespBytes))
		{
		//	PRINTF("[Modbus] : Received Byte COUNT:%d | timeOut : %d.\r\n",mHandle->rxBuffCount,timeOut);
			//receive bytes after confirming that we have desired number of bytes received in ring buffer
		//	LPUART_TransferReceiveNonBlocking(MODBUS_LPUART, &UART4_Handle, &UART4_RX_transfer_Handle, &receiveBufferByteCount);
			//seperate data part from Modbus response string
                    //    printf("Data in modbusFn : "); lalit respone data
			for(i = 0; i < ((mHandle->noOfRespBytes) - 2);i++)
			{
				mHandle->readRegResp[i] = rs485_rx_buff[i];
			//	printf("%02X ",mHandle->readRegResp[i]);
			}
                     //   printf("\r\n");
			memset(rxRingBuffer, 0, RX_RING_BUFFER_SIZE);		        //clear Ring Buffer
                        return true;
		}
		else
		{
                  if(mHandle->rxBuffCount >= 5)
                  {
                    for(int i=0; i<5; i++)
                    {
                        //printf("rs_485 data = %x\n\r", rs485_rx_buff[i]);           
                        modbus_error_code[i] = rs485_rx_buff[i]; 
                        //printf("modbus error code = %x\n\r", modbus_error_code[i]);  
                    }
		  }
                 MODBUS_DELAY_MSEC(DELAY_MODBUS_TIMEOUT);	//Wait timeout time
		}
	}
    	memset(rxRingBuffer, 0, RX_RING_BUFFER_SIZE);		        //clear Ring Buffer
	return false;
}

void send_rs485_request(const uint8_t* payload, uint8_t length) 
{
    GPIOB->scr = GPIO_PINS_14;
    for (int i = 0; i < length; i++) 
    {
        while(usart_flag_get(USART3, USART_TDBE_FLAG) == RESET);
        usart_data_transmit(USART3,payload[i]);
        ringBufferReceivedByteCount = 0;
        memset(rs485_rx_buff, 0, RX_BUFFER_SIZE);
    }
    delay_ms(5);
    GPIOB->clr = GPIO_PINS_14;
 }


