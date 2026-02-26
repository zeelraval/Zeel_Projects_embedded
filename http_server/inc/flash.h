/**
  **************************************************************************
  * @file     flash.h
  * @brief    flash header file
  **************************************************************************
  *                       Copyright notice & Disclaimer
  *
  * The software Board Support Package (BSP) that is made available to
  * download from Artery official website is the copyrighted work of Artery.
  * Artery authorizes customers to use, copy, and distribute the BSP
  * software and its related documentation for the purpose of design and
  * development in conjunction with Artery microcontrollers. Use of the
  * software is governed by this copyright notice and the following disclaimer.
  *
  * THIS SOFTWARE IS PROVIDED ON "AS IS" BASIS WITHOUT WARRANTIES,
  * GUARANTEES OR REPRESENTATIONS OF ANY KIND. ARTERY EXPRESSLY DISCLAIMS,
  * TO THE FULLEST EXTENT PERMITTED BY LAW, ALL EXPRESS, IMPLIED OR
  * STATUTORY OR OTHER WARRANTIES, GUARANTEES OR REPRESENTATIONS,
  * INCLUDING BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY,
  * FITNESS FOR A PARTICULAR PURPOSE, OR NON-INFRINGEMENT.
  *
  **************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FLASH_H__
#define __FLASH_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "at32f403a_407_board.h"

/** @addtogroup AT32F407_periph_examples
  * @{
  */

/** @addtogroup 407_FLASH_write_read
  * @{
  */


/** @defgroup FLASH_write_read_functions
  * @{
  */
  
  
//#define TEST_FLASH_ADDRESS_START         (0x08000000 + 1024 * 30) 
#define TEST_FLASH_ADDRESS_START  0x08020000  // Safe Flash area
#define HW_ADDRESS                        1 //2
#define SW_ADDRESS                        11    
#define MAC_ADDRESS                       21
#define MODEL_ADDRESS                     41
#define IP_ADDRESS                        61     
#define SUBNET_MASK_ADDRESS               65 
#define GATEWAY_ADDRESS                   69
#define WEB_USER_NAME                     73    
#define WEB_USER_PASS                     83 
#define SERIAL_NUB_ADDRESS                93
#define PORT_NUB_ADDRESS                  113
#define RS485_BUADRATE_ADDRESS            115
#define RS485_DATABIT_ADDRESS             119    
#define RS485_PARITY_ADDRESS              120
#define RS485_STOPBIT_ADDRESS             121 
#define TCP_KEEPCNT_ADDRESS               122 
#define SLAVE_TIMEOUT_ADDRESS             124//next add  126
  

/* 2-byte Divisible address#define TEST_FLASH_ADDRESS_START         (0x08000000 + 1024 * 30) 
#define HW_ADDRESS                        2
#define SW_ADDRESS                        12    
#define MAC_ADDRESS                       22
#define MODEL_ADDRESS                     42
#define IP_ADDRESS                        62     
#define SUBNET_MASK_ADDRESS               66 
#define GATEWAY_ADDRESS                   70
#define WEB_USER_NAME                     74    
#define WEB_USER_PASS                     84 
#define SERIAL_NUB_ADDRESS                94
#define PORT_NUB_ADDRESS                  114
#define RS485_BUADRATE_ADDRESS            116
#define RS485_DATABIT_ADDRESS             118    
#define RS485_PARITY_ADDRESS              120
#define RS485_STOPBIT_ADDRESS             122 
#define TCP_KEEPCNT_ADDRESS               124 
#define SLAVE_TIMEOUT_ADDRESS             126//next add  126*/
    
//extern uint8_t flash_data = 0;//jeel-19 july-2025 - externed this glabal variable from main.c to be used widely.
extern uint8_t Hardware_ver[10];
extern uint8_t Software_ver[10];
extern uint8_t mac_address[6]; 
extern uint8_t Model_number[20];
extern uint8_t Serial_number[20];

extern uint8_t device_ip[4];
extern uint8_t device_mask[4];
extern uint8_t device_gw[4];

extern uint8_t web_user_name[10];
extern uint8_t web_user_pass[10];

extern uint16_t port_number;

extern uint32_t rs485_buadrate;
extern uint8_t  rs485_databit;
extern uint8_t  rs485_parity;  //0 - none, 1- odd parity, 2 - even parity
extern uint8_t  rs485_stopbit;    

extern uint16_t  tcp_keepcount; 
//extern uint16_t Slave_timeout = 0;//jeel-19 july-2025

void flash_read(uint32_t read_addr, uint16_t *p_buffer, uint16_t num_read);
void flash_read_byte(uint32_t read_addr, uint8_t *p_buffer, uint16_t num_read);
error_status flash_write_nocheck(uint32_t write_addr, uint16_t *p_buffer, uint16_t num_write);
error_status flash_write_nocheck_byte(uint32_t write_addr, uint8_t *p_buffer, uint16_t num_write);
error_status flash_write(uint32_t write_addr,uint16_t *p_Buffer, uint16_t num_write);
error_status flash_write_byte(uint32_t write_addr, uint8_t *p_buffer, uint16_t num_write);
void write_user_configuration(void);
void print_configuration(void);

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif

















