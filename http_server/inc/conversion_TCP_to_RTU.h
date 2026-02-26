///////////////////////////////////////////////////////////////////////////////
//Include files                                                              //
///////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdint.h>
#include "at32f403a_407_board.h"

//#include "commonAPP.h"

///////////////////////////////////////////////////////////////////////////////
//Macros                                                                     //
///////////////////////////////////////////////////////////////////////////////

#define MODBUS_LPUART				LPUART4
#define MODBUS_LPUART_CLK_FREQ			BOARD_DebugConsoleSrcFreq()
#define MODBUS_DELAY_MSEC(x)			delay_ms(x)
#define DELAY_MODBUS_TIMEOUT			5
#define MODBUS_COMMAND_LENGTH			8


//Macros for various buffer sizes
#define UART_Handling_Received_Bytes		0
#define RX_RING_BUFFER_SIZE					254
#define RX_BUFFER_SIZE						254
#define READ_INPUT_BUFFER_SIZE				8
#define READ_REG_BUFFER_SIZE				254

#define	false	0
#define	true	1


// Structure for Modbus Variables -- THIS IS USED AS GIVEN EXAMPLE
// One structure need to be defined in the application and passed to function before use
struct modbus
{
	uint8_t rxBuff[RX_BUFFER_SIZE];			// Main RXbuffer to hold UART received data
	uint8_t rxBuffCount;				// RX buffer count
	uint8_t slaveID;				// Modbus Slave Id
	uint8_t fx;					// Modbus Function code
	uint16_t address;				// 2 byte address of the coil/input/register
	uint16_t noOfInputsRead;			// Variable to tell how many inputs to be read
	uint16_t noOfRegRead;				// Variable to tell how many registers to be read
	uint16_t noOfCoilsRegWrite;			// Variable to tell how many coils or registers need to be written
	uint8_t noOfRespBytes;				// Variable to tell how many bytes as response we will get
	uint16_t singleCoilRegisterData;		// Data for Single Coil / Register Write
	uint8_t readInputResp[READ_INPUT_BUFFER_SIZE];	// Buffer to hold response of Read Input CMD
	uint16_t readRegResp[READ_REG_BUFFER_SIZE];	// Buffer to hold response of Read Reg CMD
	uint16_t rtsTxDelay;				// RTS Disable by x mSec after Tx
	uint16_t responseTimeout;			// mSec to wait to receive all the response bytes
};

struct ModbusEth
{
        uint8_t MCommand[6];
        uint8_t rxBuff[RX_BUFFER_SIZE];			// Main RXbuffer to hold UART received data
	uint8_t rxBuffCount;				// RX buffer count
	uint8_t SlaveID;				// Modbus Slave Id
	uint8_t Fx;					// Modbus Function code
	uint16_t Address;				// 2 byte address of the coil/input/register
	uint16_t noOfInputsRead;			// Variable to tell how many inputs to be read
	uint16_t noOfRegRead;				// Variable to tell how many registers to be read
	uint16_t noOfCoilsRegWrite;			// Variable to tell how many coils or registers need to be written
	uint8_t noOfRespBytes;				// Variable to tell how many bytes as response we will get
	uint16_t singleCoilRegisterData;		// Data for Single Coil / Register Write
	uint8_t readInputResp[READ_INPUT_BUFFER_SIZE];	// Buffer to hold response of Read Input CMD
	uint8_t readRegResp[READ_REG_BUFFER_SIZE];	// Buffer to hold response of Read Reg CMD
	uint16_t rtsTxDelay;				// RTS Disable by x mSec after Tx
	uint16_t responseTimeout;			// mSec to wait to receive all the response bytes
};

///////////////////////////////////////////////////////////////////////////////
//Definition  Functions                                                      //
///////////////////////////////////////////////////////////////////////////////

/// Initialize UART4 for modbus use.
void ModbusLPUART4Init(uint32_t Baud, uint8_t Datasize, uint8_t *Parity, uint8_t StopBit);

/// Sends Modbus Command(03) and receives the response in respective input buffer(modbus.readInputResp)
/// @param[in]    mHandle           Pointer to the structure where all variables are stored for the operations
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ModbusReadHoldingRegister(struct modbus *mHandle); // Function Code 03

/// Generate CRC 16 (Modbus) in respective slaveid, function code, address, number of register read(modbus.slaveID, modbus.fx, modbus.address, modbus.noOfRegRead)
/// @param[in]    *nData            Pointer to the buffer where data is stored for generating CRC 16 (Modbus)
/// @param[in]    wLength           Length of nData buffer. i.e 6
/// @retval       uint16_t          CRC 16 Modbus
uint16_t ModbusCRC16(const uint8_t *nData, uint8_t wLength);

uint8_t ModbusRead(struct ModbusEth *mHandle);
  
void send_rs485_request(const uint8_t* payload, uint8_t length);        
