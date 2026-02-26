/*
 * Copyright (c) 2016 Stephan Linz <linz@li-pro.net>, Li-Pro.Net
 * All rights reserved.
 *
 * Based on examples provided by
 * Iwan Budi Kusnanto <ibk@labhijau.net> (https://gist.github.com/iwanbk/1399729)
 * Juri Haberland <juri@sapienti-sat.org> (https://lists.gnu.org/archive/html/lwip-users/2007-06/msg00078.html)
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
 * This file is part of and a contribution to the lwIP TCP/IP stack.
 *
 * Credits go to Adam Dunkels (and the current maintainers) of this software.
 *
 * Stephan Linz rewrote this file to get a basic echo example.
 */

/**
 * @file
 * UDP echo server example using raw API.
 *
 * Echos all bytes sent by connecting client,
 * and passively closes when client is done.
 *
 */

#include "lwip/opt.h"
#include "lwip/debug.h"
#include "lwip/stats.h"
#include "lwip/udp.h"
#include "udp_server.h"

#include <string.h>
//#include "eepromAPP.h"

extern uint8_t device_ip[4];
extern uint8_t device_mask[4];
extern uint8_t device_gw[4];
extern uint8_t mac_address[6]; 

//extern struct ConverterConfig GetConvConfigs;
ip4_addr_t mynetif_ipaddr, mynetif_netmask, mynetif_gw;

#if LWIP_UDP

static struct udp_pcb *udpecho_raw_pcb;

char mjData[200] = {0};
//unsigned char buffer[1200] = "ICPDAS7188E,80,NAME=tGW-718_RevB,ALIAS=Tiny,DHCP=0,IP=172.16.16.9,MASK=255.255.255.0,GATEWAY=172.16.16.1,MAC=00:0d:e0:80:4b:32,VER=B1.5.1 [Mar.18 2016],LOCK=0,POS=1.";
unsigned char buffer[1200] = "ICPDAS7188E,80";

const char *ModelNumber  = "Eth_TO_Serial";
const char *ModelAlias = "Tiny";
const char *FirmwareVersion   = "B1.5.1";

unsigned char bufferIp[120];
unsigned char bufferMask[20];
unsigned char bufferGw[20];
unsigned char bufferMac[120];
u8_t dhcpFlag = 0;


ip_addr_t destAddr;

static void
udpecho_raw_recv(void *arg, struct udp_pcb *upcb, struct pbuf *p,
		const ip_addr_t *addr, u16_t port)
{
	LWIP_UNUSED_ARG(arg);
	if (p != NULL)
        {
		/* send received packet back to sender */

		//	    MEMCPY(mjData, p->payload, p->len); // Test the received packet
		//	   for(int ij=0; ij<25;ij++)
		//	   {
		//		   PRINTF("%02X ",mjData[ij]);
		//		}
		//IP4_ADDR(&mynetif_ipaddr, GetConvConfigs.NetworkPageData.DevIP.ipAdd[0], GetConvConfigs.NetworkPageData.DevIP.ipAdd[1], GetConvConfigs.NetworkPageData.DevIP.ipAdd[2], GetConvConfigs.NetworkPageData.DevIP.ipAdd[3]);
		//strcat(buffer,&mynetif_ipaddr);

		//strncat(bufferIp, GetConvConfigs.NetworkPageData.DevIP.ipAdd, 4);
		// strcpy(bufferIp[0],GetConvConfigs.NetworkPageData.DevIP.ipAdd[0]);
		//bufferIp[0] = GetConvConfigs.NetworkPageData.DevIP.ipAdd[0];
		//bufferIp[1] = GetConvConfigs.NetworkPageData.DevIP.ipAdd[1];
		//bufferIp[2] = GetConvConfigs.NetworkPageData.DevIP.ipAdd[2];
		//bufferIp[3] = GetConvConfigs.NetworkPageData.DevIP.ipAdd[3];
		//  ModelNm

		//GetConvConfigs.NetworkPageData.AliasNm
		/*if(!strcmp(GetConvConfigs.NetworkPageData.AddType ,"DHCP")) start comment at 28/8/2025
		{
			dhcpFlag = 1;
		}else
		{
			dhcpFlag = 0;
		}*/ //end comment at 28/8/2025

		sprintf(bufferIp,",NAME=%s,ALIAS=%s,DHCP=%d,IP=%u.%u.%u.%u",ModelNumber,ModelAlias,dhcpFlag,device_ip[0],device_ip[1],device_ip[2],device_ip[3]);
		sprintf(bufferMask,",MASK=%u.%u.%u.%u",device_mask[0], device_mask[1], device_mask[2], device_mask[3]);
		sprintf(bufferGw, ",GATEWAY=%u.%u.%u.%u",device_gw[0], device_gw[1], device_gw[2], device_gw[3]);
		sprintf(bufferMac, ",MAC=%02x:%02x:%02x:%02x:%02x:%02x,VER=%s,LOCK=0,POS=1. ",mac_address[0],mac_address[1],mac_address[2],mac_address[3],mac_address[4],mac_address[5],FirmwareVersion);
		//strcpy(bufferMac, GetConvConfigs.DevMAC);

		strcat(buffer,bufferIp);

		strcat(buffer,bufferMask);

		strcat(buffer,bufferGw);

		strcat(buffer,bufferMac);


		int length = strlen(buffer);
		printf("Name length: %u", length);

		p = pbuf_alloc(PBUF_TRANSPORT, length, PBUF_POOL);
		p->len = length;
		p->tot_len = length;
		p->payload = buffer;

		IP4_ADDR(&destAddr, 255,255,255,255);
		//  udp_sendto(upcb, p, addr, port);
		udp_sendto(upcb, p, &destAddr, 54321);
		/* free the pbuf */
		pbuf_free(p);
	}
}

void
udpecho_raw_init(void)
{
	udpecho_raw_pcb = udp_new_ip_type(IPADDR_TYPE_ANY);
	if (udpecho_raw_pcb != NULL) {
		err_t err;

		err = udp_bind(udpecho_raw_pcb, IP_ANY_TYPE, 57188);
		if (err == ERR_OK) {
			udp_recv(udpecho_raw_pcb, udpecho_raw_recv, NULL);
		} else {
			/* abort? output diagnostic? */
		}
	} else {
		/* abort? output diagnostic? */
	}
}

#endif /* LWIP_UDP */
