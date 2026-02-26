/**
 * @file
 * HTTPD simple CGI example
 *
 * This file demonstrates how to add support for basic CGI.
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
#include "cgi_example.h"

#include "lwip/apps/httpd.h"

#include "lwip/def.h"
#include "lwip/mem.h"
#include "flash.h"
#include "eepromAPP.h"

#include <stdio.h>
#include <string.h>

/** define LWIP_HTTPD_EXAMPLE_CGI_SIMPLE to 1 to enable this cgi example */
#ifndef LWIP_HTTPD_EXAMPLE_CGI_SIMPLE
#define LWIP_HTTPD_EXAMPLE_CGI_SIMPLE 1
#endif

struct ConverterConfig GetConvConfigs = {0};  // This defines and allocates the variable
void ConfigProcess(void)
{
    return;
}

void PrintConfig(struct IEDconfigurations *configs)
{
    return;
}

uint8_t SaveConfig(uint8_t ConfigNo, uint8_t* data)
{
    return 1;
}

uint8_t AskYN()
{
    return 1;
}

void DGFetchData(uint8_t* data)
{
        return ;
}

uint8_t DGReadConfigs(struct IEDconfigurations *mHandle)
{
    return 1;
}

uint8_t ConfigDeviceIPAdd(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd)
{
    return 1;
}


uint8_t ConfigDeviceNetmask(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd)
{
    return 1;
}


uint8_t ConfigDeviceGateway(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd)
{
    return 1;
}


uint8_t ConfigRemoteServerIPAdd(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd)
{
    return 1;
}


uint8_t ConfigRemoteServerPort(char* data, uint16_t* OldPort, uint16_t* NewPort)
{
    return 1;
}


uint8_t ConfigMacAdd(char* data, uint8_t* OldMacAdd, uint8_t* NewMacAdd)
{
    return 1;
}


uint8_t ConfigSSID(char* data, uint16_t* OldSSID, uint16_t* NewSSID)
{
    return 1;
}



uint8_t ConfigFEEDERID(char* data, uint8_t* OldFEEDERID, uint8_t* NewFEEDERID)
{
    return 1;
}


uint8_t ConfigTXID(char* data, uint8_t* OldTXID, uint8_t* NewTXID)
{
    return 1;
}

uint8_t ConfigMeterDataPeriod(char* data, uint8_t* OldPeriod, uint8_t* NewPeriod)
{
    return 1;
}
uint8_t ConfigADMSJuice(char* data, uint8_t* OldJuice, uint8_t* NewJuice)
{
    return 1;
}

uint8_t ProcessIPAdd(char* data, struct configIP_ADD *mHandle)
{
    return 1;
}


uint8_t CharIPToIntIP (char* ip, uint8_t* intIP)
{
    return 1;
}

uint8_t SetLoadConfig(void)
{
    return 1;
}
uint8_t ConfigEEPROM_RTC(char* data, uint8_t* OldRTC, uint8_t* NewRTC)
{
    return 1;
}

uint8_t ReadConverterConfigs(struct ConverterConfig *mHandle)
{
    return 1;
}

uint8_t ReadPortData(struct PortData *mHandle, int *Counter)
{
    return 1;
}
uint8_t ReadNetworkData(struct NetworkData *mHandle, int *Counter)
{
    return 1;
}
uint8_t ReadFilterData(struct FilterData *mHandle, int *Counter)
{
    return 1;
}

uint8_t ConfigBaudRateNo(char* data, uint8_t* OldBaud, uint8_t* NewBaud)
{
    return 1;
}

uint8_t ConfigDataSize(char* data, uint8_t* OldDataSize, uint8_t* NewDataSize)
{
    return 1;
}

uint8_t ConfigParityNo(char* data, uint8_t* OldParity, uint8_t* NewParity)
{
    return 1;
}

uint8_t ConfigStopBit(char* data, uint8_t* OldStopBit, uint8_t* NewStopBit)
{

     return 1;
}

uint8_t ConfigSlaveTimeout(char* data, uint8_t* OldSlaveTimeout, uint8_t* NewSlaveTimeout)
{
    return 1;
}

uint8_t ConfigCharTimeout(char* data, uint8_t* OldCharTimeout, uint8_t* NewCharTimeout)
{
    return 1;
}

uint8_t ConfigSilentTime(char* data, uint8_t* OldSilentTime, uint8_t* NewSilentTime)
{
    return 1;
}

uint8_t ConfigReadCache(char* data, uint8_t* OldReadCache, uint8_t* NewReadCache)
{
    return 1;
}

uint8_t ConfigLTP(char* data, uint8_t* OldLTP, uint8_t* NewLTP)
{
    return 1;
}

uint8_t ConfigConnectionIdle(char* data, uint8_t* OldConnectionIdle, uint8_t* NewConnectionIdle)
{
    return 1;
}

uint8_t ConfigProtocolNo(char* data, uint8_t* OldProtocol, uint8_t* NewProtocol)
{
    return 1;
}

uint8_t ConfigApplicationModeNo(char* data, uint8_t* OldApplicationMode, uint8_t* NewApplicationMode)
{
    return 1;
}

uint8_t ConfigNetworkProtocolNo(char* data, uint8_t* OldNetworkProtocol, uint8_t* NewNetworkProtocol)
{
    return 1;
}

uint8_t ConfigRemoteSrvIPAdd(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd)
{
    return 1;
}

uint8_t ConfigRemoteTCPPort(char* data, uint8_t* OldRemoteTCPPort, uint8_t* NewRemoteTCPPort)
{
    return 1;
}

uint8_t ConfigRTUVirtualId(char* data, uint8_t* OldRTUVirtualId, uint8_t* NewRTUVirtualId)
{
    return 1;
}

uint8_t ConfigTCPSlaveId(char* data, uint8_t* OldTCPSlaveId, uint8_t* NewTCPSlaveId)
{
    return 1;
}

uint8_t StoreEEPROMDataToStruct(uint8_t *Data, int StoreType, uint8_t *StoringIP, uint8_t *StoringStr, uint8_t *Storing1Byte, uint16_t *Storing2Byte, uint32_t *Storinglong)
{
    return 1;
}
//void StoreEEPROMDataToThreeByte(uint8_t *Data, long *Storinglong);
//void StoreEEPROMDataToTwoByte(uint8_t *Data, uint16_t *Storing2Byte);
//void StoreEEPROMDataToOneByte(uint8_t *Data, uint8_t *Storing1Byte);
//void StoreEEPROMDataToStr(uint8_t *Data, uint8_t *StoringBuff);
//void StoreEEPROMDataToIP(uint8_t *Data, uint8_t *StoringBuff);
uint8_t ReadFromEEPROM(uint32_t SubAdd, uint8_t *DataBuff)
{
    return 1;
}
uint8_t WriteToEEPROM(uint32_t SubAdd, uint8_t *Data)
{
    return 1;
}
void AddFilterIP(struct ConverterConfig *mHandle, uint8_t *data)
{
    return ;
}
void DeleteFilterIPByNum(struct ConverterConfig *mHandle, uint8_t *data)
{
    return ;
}
void DeleteAllFilterIP(struct ConverterConfig *mHandle)
{
    return ;
}
void SaveFilterFlag(struct ConverterConfig *mHandle)
{
    return ;
}
void AddConnectedIP(struct ConverterConfig *mHandle, uint8_t *Data, u32_t IpInt)
{
    return ;
}
void getMonitorData(struct ConverterConfig *mHandle)
{
    return ;
}

#if LWIP_HTTPD_EXAMPLE_CGI_SIMPLE

#if !LWIP_HTTPD_CGI
#error LWIP_HTTPD_EXAMPLE_CGI_SIMPLE needs LWIP_HTTPD_CGI
#endif
//extern struct IEDconfigurations GetConfigs;
//extern struct ConverterConfig GetConvConfigs;
//extern struct snvs_lp_srtc_datetime_t DTLocalRTC;

// zeel-20-08-2025 uint8_t PortElements[18][20] = {"Baud","DS","Parity","StopBit","SlaveTO","CharTO","SilentT","RDCache","LocalTCPPort","ConnectionIdle","Protocol","ApplicationMode","NetworkProtocol","RSIP","RTCPP","RVID","TSID"};
 uint8_t PortElements[18][20] = {"Baud","DS","Parity","StopBit","RemotePortNumber","SlaveTO","UserName","Password","SerialNo","Software_Version","DevMAC","RemoteserverIP","Keep_Alive_time"};//zeel-20-08-2025

static const char *cgi_handler_basic(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);

 //=== CGI Handler List ===
static const tCGI cgi_handlers[] = {
    { "/basic_cgi", cgi_handler_basic }
};

// === CGI Initialization ===
void cgi_ex_init(void) {
    printf("CGI init ");
    http_set_cgi_handlers(cgi_handlers, LWIP_ARRAYSIZE(cgi_handlers));
}

// === CGI Handler Function ===
static const char *cgi_handler_basic(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    LWIP_ASSERT("check index", iIndex < LWIP_ARRAYSIZE(cgi_handlers));
    printf("CGI handler called with %d params\r\n", iNumParams);
    for (int i = 0; i < iNumParams; i++) 
    {
        if (pcParam[i] == NULL || pcValue[i] == NULL)
            continue;

        if (strcmp(pcParam[i], "Baud") == 0) 
        {
              // Directly store value into struct
            GetConvConfigs.PortPageData.RS485BaudRate=strtoul(pcValue[i],NULL,10);
            //store value into Flash 
            flash_write_byte(TEST_FLASH_ADDRESS_START + RS485_BUADRATE_ADDRESS, (uint8_t*)&GetConvConfigs.PortPageData.RS485BaudRate, 4);
        }
        
        else if (strcmp(pcParam[i], "DS") == 0)
        {
           GetConvConfigs.PortPageData.RS485DataSize=(uint8_t)atoi(pcValue[i]);
           flash_write_byte(TEST_FLASH_ADDRESS_START + RS485_DATABIT_ADDRESS,(uint8_t*) &GetConvConfigs.PortPageData.RS485DataSize,1);
        }
        
        else if (strcmp(pcParam[i], "Parity") == 0) 
        {
            GetConvConfigs.PortPageData.RS485Parity=(uint8_t)atoi(pcValue[i]);
            flash_write_byte(TEST_FLASH_ADDRESS_START + RS485_PARITY_ADDRESS,(uint8_t*) &GetConvConfigs.PortPageData.RS485Parity, 1);
        }
        
        else if (strcmp(pcParam[i], "SB") == 0) 
        {
          GetConvConfigs.PortPageData.RS485StopBit=(uint8_t)atoi(pcValue[i]);
          flash_write_byte(TEST_FLASH_ADDRESS_START+RS485_STOPBIT_ADDRESS,(uint8_t *)&GetConvConfigs.PortPageData.RS485StopBit,1);
        }
        
        else if(strcmp(pcParam[i],"RemotePortNumber")== 0)
        {
            GetConvConfigs.PortPageData.RemoteTCPPort=(uint16_t)atoi(pcValue[i]);
            flash_write_byte(TEST_FLASH_ADDRESS_START + PORT_NUB_ADDRESS,(uint8_t *)&GetConvConfigs.PortPageData.RemoteTCPPort, 2);//zeel-27-08-2025
        }

         
        // Add more fields as needed
    }

    return "/home.shtml";  // Redirect after processing
}

#endif // LWIP_HTTPD_EXAMPLE_CGI_SIMPLE