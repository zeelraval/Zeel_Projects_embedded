/*
 * Copyright (c) 2001-2004 Swedish Institute of Computer Science.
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
 * This file is part of and a contribution to the lwIP TCP/IP stack.
 *
 * Credits go to Adam Dunkels (and the current maintainers) of this software.
 *
 * Christiaan Simons rewrote this file to get a more stable echo example.
 */

/**
 * @file
 * TCP echo server example using raw API.
 *
 * Echos all bytes sent by connecting client,
 * and passively closes when client is done.
 *
 */
//#include "fsl_debug_console.h"
//#include "modbusRTU.h"
//#include "eepromAPP.h"
#include "lwip/opt.h"
#include "lwip/debug.h"
#include "lwip/stats.h"
#include "lwip/tcp.h"
#include "tcp_server.h"
#include "conversion_TCP_to_RTU.h"  

uint8_t LiveConnectionCounter;

extern uint16_t port_number;
extern uint16_t  tcp_keepcount; 


extern ip4_addr_t CIPFltr,CIPFltr0,CIPFltr1,CIPFltr2,CIPFltr3,CIPFltr4,CIPFltr5,CIPFltr6,CIPFltr7,CIPFltr8,CIPFltr9;

extern struct ConverterConfig GetConvConfigs;
uint8_t ResData[250];

#if LWIP_TCP && LWIP_CALLBACK_API

static struct tcp_pcb *tcpecho_raw_pcb;
static uint8_t myModbusstatus; //New

//uint8_t  accept = 0; 

enum tcpecho_raw_states
{
  ES_NONE = 0,
  ES_ACCEPTED,
  ES_RECEIVED,
  ES_CLOSING
};

struct tcpecho_raw_state
{
  u8_t state;
  u8_t retries;
  struct tcp_pcb *pcb;
  /* pbuf (chain) to recycle */
  struct pbuf *p;
};

static void
tcpecho_raw_free(struct tcpecho_raw_state *es)
{
  if (es != NULL) {
    if (es->p) {
      /* free the buffer chain if present */
      pbuf_free(es->p);
    }

    mem_free(es);
  }  
}

static void
tcpecho_raw_close(struct tcp_pcb *tpcb, struct tcpecho_raw_state *es)
{
  LiveConnectionCounter--;
  tcp_arg(tpcb, NULL);
  tcp_sent(tpcb, NULL);
  tcp_recv(tpcb, NULL);
  tcp_err(tpcb, NULL);
  tcp_poll(tpcb, NULL, 0);

  tcpecho_raw_free(es);

  tcp_close(tpcb);
  printf("Connection Close Successfull(tcpecho_raw_close)\r\n");							//New
  printf("Close Remote Port No(tcpecho_raw_close) %d\r\n",tpcb->remote_port);				//New
  printf("Close Remote IP(tcpecho_raw_close) %s\r\n",ipaddr_ntoa(&(tpcb->remote_ip)));		//New
  printf("Conenction Count(tcpecho_raw_accept) %d\r\n",LiveConnectionCounter);				//New
}

static void
tcpecho_raw_send(struct tcp_pcb *tpcb, struct tcpecho_raw_state *es)
{
  struct pbuf *ptr;
  err_t wr_err = ERR_OK;

  char jData[20] = {0};
 //   uint8_t MResData[200] ={0};
    uint8_t ResData[250];
    memset(ResData, 0, sizeof ResData);
    uint8_t LengRes = 0;

    struct ModbusEth TmpModEth;

  while ((wr_err == ERR_OK) &&
         (es->p != NULL) &&
         (es->p->len <= tcp_sndbuf(tpcb))) {
    ptr = es->p;

/**************************************************************************
************     Modbus TCP to rs485 request conversion  START     ********
****************************************************************************/
    MEMCPY(jData, ptr->payload, ptr->len);// copy payload data (Modbus Command over TCP) to Own Buffer
//  PRINTF("Command : ");
    
   for(int ij=6; ij<12;ij++)
   {
	  TmpModEth.MCommand[ij-6] = jData[ij];    // provide Modbus Command 6 bytes of TCP Packet    
          //printf("%02X ",TmpModEth.MCommand[ij-6]);//zeel-25-06-2025
    }
//	ReadModbus(TmpModEth, MResData);
  
	TmpModEth.responseTimeout = 50;// set retry for fetching full data
	myModbusstatus = ModbusRead(&TmpModEth); // get modbus data
	//printf("My modbus status############# %d\r\n",myModbusstatus); //zeel-12-08-2025
        
	for(int ji=0; ji<4; ji++)
	{
	  ResData[ji] = jData[ji]; // provide first 4 bytes of TCP packet to reply on TCP
         }
        // Always Protocol ID = 0 for modbus TCP/IP
          ResData[2] = 0x00;
          ResData[3] = 0x00;

if (myModbusstatus == 1)  // ? Valid response from RS485
{
    // ---------------------------------------------------------------------
    // 1. Calculate Length
    // ---------------------------------------------------------------------
    // Length = number of bytes after this field (UnitID + Function + Data)
    uint16_t length = TmpModEth.noOfRespBytes;
    ResData[4] = (length >> 8) & 0xFF;  // High byte
    ResData[5] = length & 0xFF;         // Low byte

    // ---------------------------------------------------------------------
    // 2. Copy RS485 response (PDU) into TCP response
    // ---------------------------------------------------------------------
    for (int ak = 0; ak < TmpModEth.noOfRespBytes; ak++) 
    {
        ResData[6 + ak] = TmpModEth.readRegResp[ak];
    }

        // ---------------------------------------------------------------------
        // 3. Final TCP frame length
          // ---------------------------------------------------------------------
              LengRes = 6 + TmpModEth.noOfRespBytes;

                // ---------------------------------------------------------------------
                  // 4. Send over TCP
                  // ---------------------------------------------------------------------
          wr_err = tcp_write(tpcb, ResData, LengRes, 1);
}

	else
	{
	  // old zeel-8-8-2025  for(int ak=5; ak<10; ak++)
          for(int ak=6; ak<9; ak++) //zeel : modbus error frame = 6 byte transaction + s.id + f.code + error code. = 9 bytes frame.
          {          
              ResData[ak] = modbus_error_code[ak-6];
             // printf("modbus eroorcode = %x\n\r", modbus_error_code[ak]); //zeel-11-08-2025//             
              //printf("res  data to show on communication = %x\n\r", ResData[ak]);                     
           }
              // LengRes = (TmpModEth.noOfRespBytes);
              //wr_err = tcp_write(tpcb, ptr->payload, ptr->len, 1);
          //zeel : 12-8-2025 : we don't respond in case of exception codes. wr_err = tcp_write(tpcb, ResData, 9, 1);
	}

/**************************************************************************
************     Modbus TCP to rs485 request conversion  END     **********
****************************************************************************/

    /* enqueue data for transmission */
//		   wr_err = tcp_write(tpcb, ptr->payload, ptr->len, 1);
    if (wr_err == ERR_OK) {
      u16_t plen;

      plen = ptr->len;
      /* continue with next pbuf in chain (if any) */
      es->p = ptr->next;
      if(es->p != NULL) {
        /* new reference! */
        pbuf_ref(es->p);
      }
      /* chop first pbuf from chain */
      pbuf_free(ptr);
      /* we can read more data now */
      tcp_recved(tpcb, plen);
    } else if(wr_err == ERR_MEM) {
      /* we are low on memory, try later / harder, defer to poll */
      es->p = ptr;
    } else {
      /* other problem ?? */
    }
  }
}


static void
tcpecho_raw_error(void *arg, err_t err)
{
  struct tcpecho_raw_state *es;
   
  LWIP_UNUSED_ARG(err);

  es = (struct tcpecho_raw_state *)arg;
  
  tcpecho_raw_close(es->pcb, es);
 // tcpecho_raw_free(es);
  printf("TCP Error(tcpecho_raw_error)\r\n");
}

static err_t
tcpecho_raw_poll(void *arg, struct tcp_pcb *tpcb)
{
  err_t ret_err;
  struct tcpecho_raw_state *es;
  
  //  printf(" keep cnd = %d keep cnt sent %d  keep idel = %d keep interval = %d\r\n",tpcb->keep_cnt,tpcb->keep_cnt_sent,tpcb->keep_idle,tpcb->keep_intvl);
 // printf("IN tcpecho_raw_poll Remote Port No(tcpecho_raw_poll) %d\r\n",tpcb->remote_port);				//New
 // printf("IN tcpecho_raw_poll Remote IP(tcpecho_raw_poll) %s\r\n",ipaddr_ntoa(&(tpcb->remote_ip)));		//New
 // printf("IN tcpecho_raw_poll Conenction Count(tcpecho_raw_poll) %d\r\n",LiveConnectionCounter);				//New

  es = (struct tcpecho_raw_state *)arg;
  if (es != NULL) 
  {
    if (es->p != NULL) 
    {
      /* there is a remaining pbuf (chain)  */
    //  printf("IN tcpecho_raw_poll ###### remaining pbuf ########## function\r\n");
      tcpecho_raw_send(tpcb, es);
    }
    else 
    {
      /* no remaining pbuf (chain)  */
      if(es->state == ES_CLOSING)
      {
      //    printf("IN tcpecho_raw_poll ###### no remaining pbuf ########## function\r\n");
          tcpecho_raw_close(tpcb, es);
      }
    }
    ret_err = ERR_OK;
  } 
  else
  {
    /* nothing to be done */
    printf("IN tcpecho_raw_poll ###### nothing to be done ########## function\r\n");
    tcp_abort(tpcb);
    ret_err = ERR_ABRT;
  }
 // printf("IN tcpecho_raw_poll ######ret_err - %d ########## function\r\n",ret_err);
  return ret_err;
}

static err_t
tcpecho_raw_sent(void *arg, struct tcp_pcb *tpcb, u16_t len)
{
  struct tcpecho_raw_state *es;

  LWIP_UNUSED_ARG(len);

  es = (struct tcpecho_raw_state *)arg;
  es->retries = 0;
  
  if(es->p != NULL) {
    /* still got pbufs to send */
    tcp_sent(tpcb, tcpecho_raw_sent);
    
    tcpecho_raw_send(tpcb, es);
  } else {
    /* no more pbufs to send */
    if(es->state == ES_CLOSING) {
      tcpecho_raw_close(tpcb, es);
    }
  }
  return ERR_OK;
}

static err_t
tcpecho_raw_recv(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err)
{
  struct tcpecho_raw_state *es;
  err_t ret_err;

  LWIP_ASSERT("arg != NULL",arg != NULL);
  es = (struct tcpecho_raw_state *)arg;
  if (p == NULL) 
  {
    /* remote host closed connection */
    es->state = ES_CLOSING;
    if(es->p == NULL) {
      /* we're done sending, close it */
      tcpecho_raw_close(tpcb, es);
    } else {
      /* we're not done yet */
      tcpecho_raw_send(tpcb, es);
    }
    printf("tcb - 0 not connected\r\n");
    ret_err = ERR_OK;
  } 
  else if(err != ERR_OK) 
  {
    /* cleanup, for unknown reason */
    if (p != NULL) {
      pbuf_free(p);
    }
    printf("tcb - 0 error \r\n");
    ret_err = err;
  }
  else if(es->state == ES_ACCEPTED)
  {
    /* first data chunk in p->payload */
    es->state = ES_RECEIVED;
    /* store reference to incoming pbuf (chain) */
    es->p = p;
    tcpecho_raw_send(tpcb, es);
    printf("tcb - 0 accepted\r\n");
    ret_err = ERR_OK;
  } 
  else if (es->state == ES_RECEIVED) 
  {
    /* read some more data */
    if(es->p == NULL) {
      es->p = p;
      tcpecho_raw_send(tpcb, es);
    } 
    else 
    {
      struct pbuf *ptr;
      /* chain pbufs to the end of what we recv'ed previously  */
      ptr = es->p;
      pbuf_cat(ptr,p);
    }
    //printf("tcb - 0 received\r\n");
    ret_err = ERR_OK;
  } 
  else 
  {
    /* unkown es->state, trash data  */
    tcp_recved(tpcb, p->tot_len);
    pbuf_free(p);
    printf("tcb - 0 unkown error\r\n");
    ret_err = ERR_OK;
  }
  return ret_err;
}



/*******************************************************************
 *******************************************************************/



static err_t tcpecho_raw_accept(void *arg, struct tcp_pcb *newpcb, err_t err)
{
  err_t ret_err;
  struct tcpecho_raw_state *es;
  
  printf("Conenction Count Before Increment(tcpecho_raw_accept) %d\r\n",LiveConnectionCounter); //New
  printf("Remote Port No(tcpecho_raw_accept) %d\r\n",newpcb->remote_port);    //New
  printf("Remote IP(tcpecho_raw_accept) %s\r\n",ipaddr_ntoa(&(newpcb->remote_ip))); //New
  
   printf("Filter IP0(tcpecho_raw_accept) %s\r\n",ipaddr_ntoa(&CIPFltr0)); //New
   printf("Filter IP1(tcpecho_raw_accept) %s\r\n",ipaddr_ntoa(&CIPFltr1)); //New
   printf("Filter IP2(tcpecho_raw_accept) %s\r\n",ipaddr_ntoa(&CIPFltr2)); //New
   printf("Filter IP3(tcpecho_raw_accept) %s\r\n",ipaddr_ntoa(&CIPFltr3)); //New
   printf("Filter IP4(tcpecho_raw_accept) %s\r\n",ipaddr_ntoa(&CIPFltr4)); //New
   IP4_ADDR(&CIPFltr, 0,0,0,0);
   printf("CIPFltr Filter IP(tcpecho_raw_accept) %s\r\n",ipaddr_ntoa(&CIPFltr)); //New
   
   
   /********** First check No of Connected Client  *******************/
   if(LiveConnectionCounter > 4)
   {
           
           
	   tcp_arg(newpcb, NULL);
	   tcp_sent(newpcb, NULL);
	   tcp_recv(newpcb, NULL);
	   tcp_err(newpcb, NULL);
	   tcp_poll(newpcb, NULL, 0);
	   tcp_close(newpcb);
	   return ERR_ABRT;
   }
   /********** Now check all filter IP *******************/

   if(ip_addr_cmp((&CIPFltr0),(&(CIPFltr))) && ip_addr_cmp((&CIPFltr1),(&(CIPFltr))) && ip_addr_cmp((&CIPFltr2),(&(CIPFltr))) && ip_addr_cmp((&CIPFltr3),(&(CIPFltr))) && ip_addr_cmp((&CIPFltr4),(&(CIPFltr))))
   {
	   printf("All Ip ZERO so allow connection from any IP Address\r\n");
   }
   else
   {
	   printf("Check For Valid IP Compairision\r\n");
	   if(ip_addr_cmp((&CIPFltr0),(&(newpcb->remote_ip))) || ip_addr_cmp((&CIPFltr1),(&(newpcb->remote_ip))) || ip_addr_cmp((&CIPFltr2),(&(newpcb->remote_ip))) || ip_addr_cmp((&CIPFltr3),(&(newpcb->remote_ip))) || ip_addr_cmp((&CIPFltr4),(&(newpcb->remote_ip))))
	   	{
	   		printf("Accept the connection match found\r\n");
	    }
	    else
	    {
              
              
	       printf("Not valid ip address from filter IP found\r\n");
	    	 //tcpecho_raw_close(newpcb, ES_CLOSING);
	       tcp_arg(newpcb, NULL);
   	       tcp_sent(newpcb, NULL);
   	       tcp_recv(newpcb, NULL);
   	       tcp_err(newpcb, NULL);
   	       tcp_poll(newpcb, NULL, 0);
               tcp_close(newpcb);
	       return ERR_ABRT;
	    }
   }


  LWIP_UNUSED_ARG(arg);
  if ((err != ERR_OK) || (newpcb == NULL)) 
  {
    printf("newpcb = %d null detected\r\n",LiveConnectionCounter);
    return ERR_VAL;
  }

  /* Unless this pcb should have NORMAL priority, set its priority now.
     When running out of pcbs, low priority pcbs can be aborted to create
     new pcbs of higher priority. */
  tcp_setprio(newpcb, TCP_PRIO_MAX);

  es = (struct tcpecho_raw_state *)mem_malloc(sizeof(struct tcpecho_raw_state));
  if (es != NULL) 
  {
    es->state = ES_ACCEPTED;
    es->pcb = newpcb;
    es->retries = 0;
    es->p = NULL;
    /* pass newly allocated es to our callbacks */
    
    tcp_arg(newpcb, es);
    
 /*   if(LiveConnectionCounter == 0)
    {
         printf("newpcb-0 call\r\n");
    	 tcp_recv(newpcb, tcpecho_raw_recv);
         delay_ms(500);
    }
    else if(LiveConnectionCounter == 1)
    {
         printf("newpcb-1 call\r\n");
    	 tcp_recv(newpcb, tcpecho_raw_recv_1);
          delay_ms(500);
    }
    else if(LiveConnectionCounter == 2)
    {
        printf("newpcb-2 call\r\n");  
    	tcp_recv(newpcb, tcpecho_raw_recv_2);
         delay_ms(500);
    }
    else if(LiveConnectionCounter == 3)
    {
         printf("newpcb-3 call\r\n");
	tcp_recv(newpcb, tcpecho_raw_recv_3);
         delay_ms(500);
    }
    else if(LiveConnectionCounter == 4)
    {
       printf("newpcb-4 call\r\n");
        tcp_recv(newpcb, tcpecho_raw_recv_4);
         delay_ms(500);
    }
    else if(LiveConnectionCounter == 5)
    {
         printf("newpcb-5 call\r\n");
        tcp_recv(newpcb, tcpecho_raw_recv_5);
         delay_ms(500);
    }
    else if(LiveConnectionCounter == 6)
    {
        printf("newpcb-6 call\r\n");
        tcp_recv(newpcb, tcpecho_raw_recv_6);
        delay_ms(500);
    }
     else if(LiveConnectionCounter == 7)
    {
       printf("newpcb-7 call\r\n");
       tcp_recv(newpcb, tcpecho_raw_recv_7);
       delay_ms(500);
    }
    else if(LiveConnectionCounter == 8)
    {
       printf("newpcb-8 call\r\n");
       tcp_recv(newpcb, tcpecho_raw_recv_8);
       delay_ms(500);
    }
    else
    {
        printf("newpcb-9 call\r\n");
        tcp_recv(newpcb, tcpecho_raw_recv_9);
        delay_ms(500);
    }*/
    newpcb->so_options |= SOF_KEEPALIVE;
    newpcb->keep_cnt = tcp_keepcount;
    newpcb->keep_intvl = 1000;
    newpcb->keep_idle = 1000;
    tcp_recv(newpcb, tcpecho_raw_recv); 
    tcp_err(newpcb, tcpecho_raw_error);
    tcp_poll(newpcb, tcpecho_raw_poll, 0);
    tcp_sent(newpcb, tcpecho_raw_sent);
  //  tcp_write(newpcb, QUIZ_MESSAGE, strlen(QUIZ_MESSAGE), 1);
    ret_err = ERR_OK;
     /************ Digireach***********************/
    LiveConnectionCounter++;  //Digireach
    printf("Conenction Count After Increment(tcpecho_raw_accept) %d\r\n",LiveConnectionCounter); //New
    printf("Connection Accept Successfull(tcpecho_raw_accept) %d\r\n",ret_err); //New
  } 
  else 
  {
    ret_err = ERR_MEM;
    printf("Connection Accept Error(tcpecho_raw_accept) %d\r\n",ret_err);
  }
  return ret_err;
}

void tcpecho_raw_init(void)
{
 tcpecho_raw_pcb = tcp_new_ip_type(IPADDR_TYPE_ANY);
  //tcpecho_raw_pcb->so_options |= SOF_KEEPALIVE;
  if(tcpecho_raw_pcb != NULL) 
  {
    err_t err;

    err = tcp_bind(tcpecho_raw_pcb, IP_ANY_TYPE, port_number);
    if (err == ERR_OK) 
    {
      tcpecho_raw_pcb = tcp_listen(tcpecho_raw_pcb);
      tcp_accept(tcpecho_raw_pcb, tcpecho_raw_accept);
    } 
    else
    {
      /* abort? output diagnostic? */
    }
  } 
  else 
  {
    /* abort? output diagnostic? */
  }
}

#endif /* LWIP_TCP && LWIP_CALLBACK_API */
