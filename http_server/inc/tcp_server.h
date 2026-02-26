/**
  **************************************************************************
  * @file     tcp_server.h
  * @brief    tcp server header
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

#ifndef _TCP_SERVER_H_
#define _TCP_SERVER_H_

#ifdef __cplusplus
 extern "C" {
#endif
   
//#include "lwip/debug.h"
//#include "lwip/stats.h"
//#include "lwip/tcp.h"
//#include "lwip/err.h"
#include "string.h"
#include "at32f403a_407_board.h"

/*TCP server port*/
//#define TCP_LOCAL_PORT                   (502)
#define QUIZ_MESSAGE                     "\r\nHello. 8+9 = ?\r\n"
#define TCP_SERVER_PORT    		  (1031)
#define TCP_SERVER_IP                    172,16,16,46

   

void tcp_server_init(void);

void TCPIPAPP(void);
//void uart_write(void);
void tcp_write_uart_data(void);
void print_payload(const uint8_t* payload, int length); 
extern uint8_t modbus_error_code[6];




#define  ECHO_SERVER_LISTEN_PORT	7

void tcpecho_raw_init(void);
//err_t app_echoserver_init(void);




#ifdef __cplusplus
}
#endif

#endif
