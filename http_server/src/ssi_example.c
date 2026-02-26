/**
 * @file
 * HTTPD simple SSI example
 *
 * This file demonstrates how to add support for SSI.
 * It does this in a very simple way by providing the three tags 'HelloWorld'
 * 'counter', and 'MultiPart'.
 *
 * This file also demonstrates how to integrate CGI with SSI.
 */
 
 /*
 * Copyright (c) 2017 Simon Goldschmidt
 * All rights reserved.
 * 
 * Redistribution and use in source and binary forms, with or without modification, 
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission. 
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR IMPLIED 
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF 
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT 
 * SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, 
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT 
 * OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING 
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY 
 * OF SUCH DAMAGE.
 *
 * This file is part of the lwIP TCP/IP stack.
 * 
 * Author: Simon Goldschmidt <goldsimon@gmx.de>
 *
 */

#include "lwip/opt.h"
#include "ssi_example.h"

#include "lwip/apps/httpd.h"

#include "eepromAPP.h"

#include "lwip/def.h"
#include "lwip/mem.h"

#include "flash.h"

//#include "fsl_gpio.h" //Digireach for DI initial switch read

#include <stdio.h>
#include <string.h>
 


/** define LWIP_HTTPD_EXAMPLE_SSI_SIMPLE to 1 to enable this ssi example*/
#ifndef LWIP_HTTPD_EXAMPLE_SSI_SIMPLE
#define LWIP_HTTPD_EXAMPLE_SSI_SIMPLE 1
#endif

/** define LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION to 1 to show how to
 * integrate CGI into SSI (LWIP_HTTPD_CGI_SSI) */
#ifndef LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION
#define LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION 1
#endif

#if LWIP_HTTPD_EXAMPLE_SSI_SIMPLE

#if LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION
#if !LWIP_HTTPD_FILE_STATE
#error LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION needs LWIP_HTTPD_FILE_STATE
#endif
#if !LWIP_HTTPD_CGI_SSI
#error LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION needs LWIP_HTTPD_CGI_SSI
#endif

#define MAX_CGI_LEN   32
#endif

extern uint8_t LiveConnectionCounter;
 uint32_t mydivalue;
 
//extern uint8_t Hardware_ver[10]; //jeel 19 july,2025
//extern uint8_t Software_ver[10]; //jeel 19 july,2025
//extern uint8_t Model_number[20];
//extern uint8_t mac_address[6]; 

const char * ssi_example_tags[] = {
        "ModelNm",
        "FV",
        "DevMAC",
        "IniSw",
        "Baud",
        "DS",
        "Parity",
        "SB",
        "RemoteserverIP",
        "RemotePortNumber"
      
       
#if LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION
  ,"CgiParam"
#endif
};

extern struct IEDconfigurations GetConfigs;
extern uint8_t configMAC_ADDR[6];
extern struct ConverterConfig GetConvConfigs;

u16_t ssi_example_ssi_handler(
                              
 
 
#if LWIP_HTTPD_SSI_RAW
                             const char* ssi_tag_name,
#else /* LWIP_HTTPD_SSI_RAW */

                             int iIndex,
#endif /* LWIP_HTTPD_SSI_RAW */
                             char *pcInsert, int iInsertLen
#if LWIP_HTTPD_SSI_MULTIPART
                             , u16_t current_tag_part, u16_t *next_tag_part
#endif /* LWIP_HTTPD_SSI_MULTIPART */
#if defined(LWIP_HTTPD_FILE_STATE) && LWIP_HTTPD_FILE_STATE
                             , void *connection_state
#endif /* LWIP_HTTPD_FILE_STATE */
                             )
{
  size_t printed;
#if LWIP_HTTPD_SSI_RAW
  /* a real application could use if(!strcmp) blocks here, but we want to keep
     the differences between configurations small, so translate string to index here */
  int iIndex;
  for (iIndex = 0; iIndex < LWIP_ARRAYSIZE(ssi_example_tags); iIndex++) {
    if(!strcmp(ssi_tag_name, ssi_example_tags[iIndex])) {
      break;
    }
  }
#endif
#if defined(LWIP_HTTPD_FILE_STATE) && LWIP_HTTPD_FILE_STATE
  LWIP_UNUSED_ARG(connection_state);
#endif

uint32_t index=0;
uint8_t data[4];
//error_status err_status;   
printf("\r\n In ssi_example_ssi_handler, iIndex : %d\r\n", iIndex);
      switch (iIndex) {
        case 0: /* "<!--#ModelNm --> */ 
          flash_read_byte(TEST_FLASH_ADDRESS_START+MODEL_ADDRESS, Model_number, 10);
          printf("Hardware version --> %s \r\n",Model_number);
          //printed=snprintf(pcInsert,iInsertLen,"%s","AT32F407");//zeel-01-07-2025//
          printed=snprintf(pcInsert,iInsertLen,"%s",Model_number);
           //printf("\r\n MODEL NAME  : %s | len : %d \r\n", pcInsert, iInsertLen);//zeel-20-08-2025
            printf("\r\n MODEL NAME  : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data(); // for Read Data from flash we don't have to use this Function zeel-20-08-2025.
          return printed;
          break;
          
          case 1:  /* "<!--#FV --> */
           flash_read_byte(TEST_FLASH_ADDRESS_START+SW_ADDRESS, Software_ver, 10);
           printf("Software version --> %s \r\n",Software_ver);
           printed=snprintf(pcInsert,iInsertLen,"%s",Software_ver);//zeel-19-07-2025
          //printed=snprintf(pcInsert,iInsertLen,"%s","V1.0");//zeel-16-07-2025//
          printf("\r\n firmware Version  : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;
          
          case 2:/* "<!--#DevMAC -->*/
          flash_read_byte(TEST_FLASH_ADDRESS_START+MAC_ADDRESS, mac_address, 6);
          printf("Device mac address --> %s \r\n",mac_address);
          //printf("Device Mac address --> %x:%x:%x:%x:%x:%x \r\n",mac_address[0],mac_address[1],mac_address[2],mac_address[3],mac_address[4],mac_address[5]);
          //printed=snprintf(pcInsert,iInsertLen,"%s",mac_address);//zeel-19-07-2025
          printed = snprintf(pcInsert, iInsertLen, "%02x:%02x:%02x:%02x:%02x:%02x", mac_address[0], mac_address[1], mac_address[2], mac_address[3], mac_address[4], mac_address[5]);
          //printed=snprintf(pcInsert,iInsertLen,"%s","0:0:44:45:56:5");
          printf("\r\n  Device MAC Address : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;
          
          case 3:/* "<!--#IniSw -->*/
          printed=snprintf(pcInsert,iInsertLen,"%s","1");
          printf("\r\n Initial Switch value is  : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;
          
          case 4:/* "<!--#Baud -->*/
          flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_BUADRATE_ADDRESS,data, 4);
          rs485_buadrate = ((uint32_t)data[0]) | ((uint32_t)data[1] << 8) | ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
          printf("RS485 baud rate  -----> %d \r\n",rs485_buadrate);
          printed=snprintf(pcInsert,iInsertLen,"%lu",rs485_buadrate);
          printf("\r\n BaudRate  : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;
          
          case 5:/* "<!--#DS -->*/
           flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_DATABIT_ADDRESS,&rs485_databit,1);
           printf("RS485 data length  -----> %d bit \r\n",rs485_databit); 
           printed=snprintf(pcInsert,iInsertLen,"%u",rs485_databit);
          //printed=snprintf(pcInsert,iInsertLen,"%s","0");
          printf("\r\n Data Size  : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;
          case 6:/*"<!--#Parity -->*/
          flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_PARITY_ADDRESS,&rs485_parity,1);
          //printed=snprintf(pcInsert,iInsertLen,"%s","0");
          printed=snprintf(pcInsert,iInsertLen,"%u",rs485_parity);
          printf("\r\n Parity  : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;
          
          case 7:/*"<!--#SB -->*/
          flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_STOPBIT_ADDRESS,&rs485_stopbit,1);
          printf("RS485 number of stop bit  -----> %d bit \r\n",rs485_stopbit);
          printed=snprintf(pcInsert,iInsertLen,"%u",rs485_stopbit);
          //printed=snprintf(pcInsert,iInsertLen,"%s","0");
          printf("\r\n stop bit  : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;
          
          case 8:/*"<!--#RemoteserverIP -->*/ 
          flash_read_byte(TEST_FLASH_ADDRESS_START+IP_ADDRESS,device_ip,1);
          printf("Device IP: %d.%d.%d.%d\r\n",device_ip[0], device_ip[1], device_ip[2], device_ip[3]);
          //printed=snprintf(pcInsert,iInsertLen,"%u",device_ip);
          printed = snprintf(pcInsert, iInsertLen, "%d.%d.%d.%d", device_ip[0], device_ip[1], device_ip[2], device_ip[3]);
          
          //printed=snprintf(pcInsert,iInsertLen,"%s","0");
          printf("\r\n remote server ip  : %s | len : %d \r\n", pcInsert, printed);
          //printf("Device IP: %d.%d.%d.%d\r\n",device_ip[0], device_ip[1], device_ip[2], device_ip[3]);
          //write_flash_config_data();
          return printed;
          break;
          
          case 9:/*"<!--# Remoteserver port-->*/ 
          flash_read_byte(TEST_FLASH_ADDRESS_START+PORT_NUB_ADDRESS,(uint8_t *)&port_number,2);
          printf("remote server port -----> %d  \r\n",port_number);
          printed=snprintf(pcInsert,iInsertLen,"%u",port_number);
          //printed=snprintf(pcInsert,iInsertLen,"%s","0");
          printf("\r\n remote server port : %s | len : %d \r\n", pcInsert, printed);
          //write_flash_config_data();
          return printed;
          break;      
          
          //write_flash_config_data();
          //printed = snprintf(pcInsert, iInsertLen, "%s", "Digireach111");  //call this function when page refressh
         // write_flash_config_data();
          //break;
          //case 1: /* "HelloWorld" */
         // printed = snprintf(pcInsert, iInsertLen, "%d", LiveConnectionCounter);
         // break;
   
  
  default: /* unknown tag */
    printed = 0;
    break;
  }
  LWIP_ASSERT("sane length", printed <= 0xFFFF);
  return (u16_t)printed;
}

void
ssi_ex_init(void)
{
  printf("\r\n In ssi_ex_init, #### 1 ####  | tags : %d\r\n",LWIP_ARRAYSIZE(ssi_example_tags));
  int i;
  for (i = 0; i < LWIP_ARRAYSIZE(ssi_example_tags); i++) {
    LWIP_ASSERT("tag too long for LWIP_HTTPD_MAX_TAG_NAME_LEN",
      strlen(ssi_example_tags[i]) <= LWIP_HTTPD_MAX_TAG_NAME_LEN);
  }

  http_set_ssi_handler(ssi_example_ssi_handler,
#if LWIP_HTTPD_SSI_RAW
    NULL, 0
#else
    ssi_example_tags, LWIP_ARRAYSIZE(ssi_example_tags)
#endif
    );
  
  //digireach change by jay
  for (i = 0; i < LWIP_ARRAYSIZE(ssi_example_tags); i++) {
    LWIP_ASSERT("tag too long for LWIP_HTTPD_MAX_TAG_NAME_LEN",
      strlen(ssi_example_tags[i]) <= LWIP_HTTPD_MAX_TAG_NAME_LEN);
  }
}

#if LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION
void *
fs_state_init(struct fs_file *file, const char *name)
{
  char *ret;
  LWIP_UNUSED_ARG(file);
  LWIP_UNUSED_ARG(name);
  ret = (char *)mem_malloc(MAX_CGI_LEN);
  if (ret) {
    *ret = 0;
  }
  return ret;
}

void
fs_state_free(struct fs_file *file, void *state)
{
  LWIP_UNUSED_ARG(file);
  if (state != NULL) {
    mem_free(state);
  }
}

void
httpd_cgi_handler(struct fs_file *file, const char* uri, int iNumParams,
                              char **pcParam, char **pcValue
#if defined(LWIP_HTTPD_FILE_STATE) && LWIP_HTTPD_FILE_STATE
                                     , void *connection_state
#endif /* LWIP_HTTPD_FILE_STATE */
                                     )
{
  LWIP_UNUSED_ARG(file);
  LWIP_UNUSED_ARG(uri);
  if (connection_state != NULL) {
    char *start = (char *)connection_state;
    char *end = start + MAX_CGI_LEN;
    int i;
    memset(start, 0, MAX_CGI_LEN);
    /* print a string of the arguments: */
    for (i = 0; i < iNumParams; i++) {
      size_t len;
      len = end - start;
      if (len) {
        size_t inlen = strlen(pcParam[i]);
        size_t copylen = LWIP_MIN(inlen, len);
        memcpy(start, pcParam[i], copylen);
        start += copylen;
        len -= copylen;
      }
      if (len) {
        *start = '=';
        start++;
        len--;
      }
      if (len) {
        size_t inlen = strlen(pcValue[i]);
        size_t copylen = LWIP_MIN(inlen, len);
        memcpy(start, pcValue[i], copylen);
        start += copylen;
        len -= copylen;
      }
      if (len) {
        *start = ';';
        len--;
      }
      /* ensure NULL termination */
      end--;
      *end = 0;
    }
  }
 }
#endif /* LWIP_HTTPD_EXAMPLE_SSI_SIMPLE_CGI_INTEGRATION */

#endif /* LWIP_HTTPD_EXAMPLE_SSI_SIMPLE */
