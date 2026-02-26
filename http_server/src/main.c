/**
  **************************************************************************
  * @file     main.c
  * @brief    main program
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
//slave id error code solved
//direct metering timeout error solved by adding Slave_timeout variable logic -15/07/2024
    
#include "at32f403a_407_board.h"
#include "at32f403a_407_clock.h"
#include "at32_emac.h"
#include "netconf.h"
#include "lwip/apps/httpd.h"
#include "tcp_server.h"
#include "conversion_TCP_to_RTU.h" 
#include "flash.h"
#include "eepromAPP.h" 
#include <stdint.h>
//#include "stdint.h"




/** @addtogroup AT32F407_periph_examples
  * @{
  */

/** @addtogroup 407_EMAC_http_server EMAC_http_server
  * @{
  */

#define DELAY                            100
#define FAST                             1
#define SLOW                             4


uint8_t g_speed = FAST;
volatile uint32_t local_time = 0;

uint16_t uart_rx_data = 0;
//uint16_t uart485_rx_data = 0;
uint8_t  rec_flag = 1;
uint8_t  rec485_flag = 0;
uint8_t  rs485_data_len =0;
extern uint8_t  rs485_rx_buff[RX_BUFFER_SIZE];
extern uint8_t ringBufferReceivedByteCount;

// flash configration data 
//uint16_t flash_data=0;//zeel-31-07-2025
uint8_t flash_data = 0;
uint8_t Hardware_ver[10];
uint8_t Software_ver[10];
extern uint8_t mac_address[6]; 
uint8_t Model_number[20];
uint8_t Serial_number[20];

uint8_t device_ip[4];
uint8_t device_mask[4];
uint8_t device_gw[4];

uint8_t web_user_name[10];
uint8_t web_user_pass[10];

uint16_t port_number;

uint32_t rs485_buadrate;
uint8_t  rs485_databit;
uint8_t  rs485_parity;  //0 - none, 1- odd parity, 2 - even parity
uint8_t  rs485_stopbit;    

uint16_t  tcp_keepcount; 
uint16_t Slave_timeout = 0;
//extern struct tcp_pcb *pcb;
void adc_configuration(void);

/**
  * @brief  main function.
  * @param  none
  * @retval none
  */
int main(void)
{
  error_status status;
 // uint32_t index=0;
  
  system_clock_config();

  at32_board_init();
  
  uart_print_init(115200); //115200
  
  /* init usart3 */

  printf("tcp server running(digital reach pvt ltd) + web page  V1.2.\r\n");
  nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);
  //usart_interrupt_enable(USART1, USART_RDBF_INT, TRUE);

  delay_init();
  
  flash_read_byte(TEST_FLASH_ADDRESS_START,&flash_data,1);
  printf("flash read data = 0x%x \r\n",flash_data);
  //write_user_configuration();
  if(flash_data != 0x55)
  {
     printf("write flash init \r\n");
     write_user_configuration();
     print_configuration();
  }
  else
  {
      printf("read  flash data \r\n");
      print_configuration();
  }
  
  at32_led_off(LED2);
  at32_led_off(LED3);
  
  at32_led_on(LED2);
  at32_led_on(LED3);

  status = emac_system_init();

  while(status == ERROR);

  tcpip_stack_init(); 
  
 // tcp_server_init();
 // app_echoserver_init();
  tcpecho_raw_init();
  // adc_configuration(); //lalit
  
  
  httpd_init(); //lalit
  cgi_ex_init();//zeel
  ssi_ex_init();
  
  printf("http server config ok \r\n"); //lalit
  printf("tcp server config ok \r\n");
  printf("monitor page added \r\n"); //vishva
  
  uart_rs485_init(rs485_buadrate,rs485_parity,rs485_stopbit);  
 
  
//  err_status = flash_write_byte(TEST_FLASH_ADDRESS_START, Hardware,TEST_BUFEER_SIZE);
  
//  flash_read_byte(TEST_FLASH_ADDRESS_START, Software_ver, TEST_BUFEER_SIZE);
  
 // printf("flash read data = %s \r\n",Software_ver);
 
  /* read data from flash */
 // flash_read(TEST_FLASH_ADDRESS_START, buffer_read, TEST_BUFEER_SIZE);
  
//  printf("flash read data = 0x%x \r\n",buffer_read[0]);
/*  if(buffer_read[0] == 0x1234)
  {
        if(buffer_read[1] == 1152)
        {
          uart_rs485_init(115200,buffer_read[2],buffer_read[3]);
        }
        else
        {
            uart_rs485_init(buffer_read[1],buffer_read[2],buffer_read[3]);
        }
        printf("flash read data-baud rate  = %d \r\n",buffer_read[1]);
        printf("flash read data-parity bit = %d \r\n",buffer_read[2]);
        printf("flash read data-stop bit = %d \r\n",buffer_read[3]);
  }
  else
  {
      uart_rs485_init(2400,2,1);
  }*/
 // uart_rs485_init(buffer_read[0]);

  
//  unsigned char ch = 0x35;
 // TCPIPAPP();
  
  for(;;)
  {
  //  
    /* lwip receive handle */

//    delay_ms(1000);
   // TCPIPAPP();
     lwip_rx_loop_handler();
   // uart_rx_data = usart_data_receive(USART1);
  //  printf("uart rec = %d \r\n",uart_rx_data);
    //  if(rec_flag == 1)
  //    {
   //     tcp_write_uart_data();
   //     rec_flag = 0;
       
  //    }
      
    //  if(rec485_flag == 1)
    //  {
   //       Modbus_Handler();
    //      rec485_flag = 0;
    //  }
   /*   if(rec485_flag == 1)
      {
        GPIOB->scr = GPIO_PINS_14;
        while(usart_flag_get(USART3, USART_TDBE_FLAG) == RESET);
        usart_data_transmit(USART3,uart485_rx_data);
        delay_ms(10);
        rec485_flag = 0;
        GPIOB->clr = GPIO_PINS_14;
        
      }*/
 /*    GPIOB->scr = GPIO_PINS_14;
      while(usart_flag_get(USART3, USART_TDBE_FLAG) == RESET);
      usart_data_transmit(USART3,ch);
      delay_ms(10);
      GPIOB->clr = GPIO_PINS_14;
      while(usart_flag_get(USART3, USART_RDBF_FLAG) == RESET);
      ch = usart_data_receive(USART3);*/
 
      
    /*timeout handle*/
    lwip_periodic_handle(local_time); 
    // at32_led_toggle(LED2);
   // at32_led_toggle(LED3);
   // delay_ms(500);
  }
}

/**
  * @brief  adc configuration
  * @param  none
  * @retval none
  */
void adc_configuration(void)
{
  gpio_init_type gpio_init_struct;
  adc_base_config_type adc_init_struct;

  crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
  crm_periph_clock_enable(CRM_ADC1_PERIPH_CLOCK, TRUE); 

  gpio_default_para_init(&gpio_init_struct);
  gpio_init_struct.gpio_mode = GPIO_MODE_ANALOG;
  gpio_init_struct.gpio_pins = GPIO_PINS_4;
  gpio_init(GPIOA, &gpio_init_struct);

  adc_combine_mode_select(ADC_INDEPENDENT_MODE);
  adc_init_struct.data_align = ADC_RIGHT_ALIGNMENT;
  adc_init_struct.ordinary_channel_length = 1;
  adc_init_struct.repeat_mode = TRUE;
  adc_init_struct.sequence_mode = FALSE;
  adc_base_config(ADC1, &adc_init_struct);
  adc_ordinary_channel_set(ADC1, ADC_CHANNEL_4, 1, ADC_SAMPLETIME_239_5);
  adc_ordinary_conversion_trigger_set(ADC1, ADC12_ORDINARY_TRIG_SOFTWARE, TRUE);

  adc_enable(ADC1, TRUE);
  adc_calibration_init(ADC1);
  while(adc_calibration_init_status_get(ADC1));
  adc_calibration_start(ADC1);
  while(adc_calibration_status_get(ADC1));

  adc_ordinary_software_trigger_enable(ADC1, TRUE);
}
/**
  * @brief  usart2 interrupt handler
  * @param  none
  * @retval none
  */
void USART1_IRQHandler(void)
{
 // uint16_t tmp;
  
  if(usart_flag_get(USART1, USART_RDBF_FLAG) != RESET)
  {
    uart_rx_data = usart_data_receive(USART1);
 //   usart_data_transmit(USART1, uart_rx_data);
    rec_flag = 1;
  }
}

void USART3_IRQHandler(void)
{
 // uint16_t tmp;
  
  if(usart_flag_get(USART3, USART_RDBF_FLAG) != RESET)
  {
    rs485_rx_buff[ringBufferReceivedByteCount] = usart_data_receive(USART3);
 //   GPIOB->scr = GPIO_PINS_14;
 //   delay_ms(10);
//    usart_data_transmit(USART3, rs485_rx_buff[ringBufferReceivedByteCount]);
 //   delay_ms(10);
 //   GPIOB->clr = GPIO_PINS_14;
    rec485_flag = 1;
    ringBufferReceivedByteCount++;

  }
}


void write_flash_config_data(void)
{
  uint32_t index=0;
  error_status err_status;
   /* fill buffer_write data to test */
//  for(index = 0; index < TEST_BUFEER_SIZE; index++)
// {
 //   buffer_write[index] = index;
// }
 //  buffer_write[0] = 0x1234;
//   buffer_write[1] = 600;
 //  buffer_write[2] = 2;
 //  buffer_write[3] = 1;
  /* write data to flash */
  //err_status = flash_write(TEST_FLASH_ADDRESS_START, buffer_write, TEST_BUFEER_SIZE);
  //uart_rs485_init(115200,1,1);
}

/*void write_user_configuration(void)
{
    uint8_t data[4];
    error_status err_status;
    flash_data = 0x55;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START,&flash_data,1);
    printf("Flash  write data (hex): 0x%02X\r\n", flash_data);
    //printf("flash Data Write is %u\r\n", flash_data); // unsigned
    //printf("flash Data Write is %d\r\n",flash_data);
   sprintf(Hardware_ver, "V1.1");
   
   
   flash_read_byte(TEST_FLASH_ADDRESS_START,&flash_data,1);
   printf("Flash Read data (hex): 0x%02X\r\n", flash_data);
   //printf("flash Data is %d\r\n",flash_data);
   
   //flash_read_byte(TEST_FLASH_ADDRESS_START+HW_ADDRESS, Hardware_ver, 10);
   //rintf("Hardware version --> %s \r\n",Hardware_ver);
   
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+HW_ADDRESS,Hardware_ver,10);
   sprintf(Software_ver, "V2.2");
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+SW_ADDRESS,Software_ver,10);
   //sprintf(Mac_address, "00:1A:2B:3C:4D:5E");
   
  // {0, 0, 0x44, 0x45, 0x56, 1};
   mac_address[0] = 0x00;
   mac_address[1] = 0x00;
   mac_address[2] = 0x44;
   mac_address[3] = 0x45;
   mac_address[4] = 0x56;
   mac_address[5] = 0x05;
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+MAC_ADDRESS,mac_address,6);
   
   sprintf(Model_number, "AT32F407");
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+MODEL_ADDRESS,Model_number,20);
   device_ip[0] = 172;
   device_ip[1] = 16;  
   device_ip[2] = 16;  
   device_ip[3] = 73;  
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+IP_ADDRESS,device_ip,4);
   
   device_mask[0] = 255;
   device_mask[1] = 255;  
   device_mask[2] = 255;  
   device_mask[3] = 0;  
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+SUBNET_MASK_ADDRESS,device_mask,4);
   
   device_gw[0] = 172;
   device_gw[1] = 16;  
   device_gw[2] = 16;  
   device_gw[3] = 1;  
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+GATEWAY_ADDRESS,device_gw,4);
   
   sprintf(web_user_name, "admin");
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+WEB_USER_NAME,web_user_name,10);
   
   sprintf(web_user_pass, "admin");
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+WEB_USER_PASS,web_user_pass,10);
   
   sprintf(Serial_number, "123456789");
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+SERIAL_NUB_ADDRESS,Serial_number,20);
   
   port_number = 502;
   data[0] = (port_number) & 0xFF;		//LSB 
   data[1] = (port_number >> 8) & 0xFF;		//MSB 
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+PORT_NUB_ADDRESS,data,2);
   
   rs485_buadrate = 9600;
   data[0] = (rs485_buadrate) & 0xFF;		//LSB 
   data[1] = (rs485_buadrate >> 8) & 0xFF;		//MSB-1
   data[2] = (rs485_buadrate >> 16) & 0xFF;		//MSB-2 
   data[3] = (rs485_buadrate >> 24) & 0xFF;		//MSB-3 
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+RS485_BUADRATE_ADDRESS,data,4);
   
   rs485_databit = 8;
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+RS485_DATABIT_ADDRESS,&rs485_databit,1);
   
   rs485_parity = 0;  //0 - none, 1- odd parity, 2 - even parity
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+RS485_PARITY_ADDRESS,&rs485_parity,1);
   
   rs485_stopbit = 1;
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+RS485_STOPBIT_ADDRESS,&rs485_stopbit,1);
   
   tcp_keepcount = 30;
   data[0] = (tcp_keepcount) & 0xFF;		//LSB 
   data[1] = (tcp_keepcount >> 8) & 0xFF;		//MSB 
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+TCP_KEEPCNT_ADDRESS,data,2);
   
   Slave_timeout = 50;
   data[0] = (Slave_timeout) & 0xFF;		//LSB 
   data[1] = (Slave_timeout >> 8) & 0xFF;		//MSB 
   err_status = flash_write_byte(TEST_FLASH_ADDRESS_START+SLAVE_TIMEOUT_ADDRESS,data,2);
   
  printf("flash write loop complete");//jeel 10 july,2025
   
   
}*/


void write_user_configuration(void)
{
    uint8_t data[4];
    error_status err_status;
    printf("Address of TEST_FLASH_ADDRESS_START: 0x%08lX\r\n", (unsigned long)TEST_FLASH_ADDRESS_START);
    //printf(" In write , 0x%08lX\r\n", (unsigned long),TEST_FLASH_ADDRESS_START);
     //printf("Address of TEST_FLASH_ADDRESS_START :%x%02X\r\n",TEST_FLASH_ADDRESS_START);
    // ?? Unlock flash and erase the sector at TEST_FLASH_ADDRESS_START
    flash_unlock();
    if (flash_sector_erase(TEST_FLASH_ADDRESS_START) != FLASH_OPERATE_DONE)
    {
        printf("Flash erase failed!\r\n");
    }
    else
    {
        printf("Flash sector erased at 0x%08lX\r\n", TEST_FLASH_ADDRESS_START);
    }

    // Write flash test byte
    flash_data = 0x55;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START, &flash_data, 1);
    printf("Flash write data (hex): 0x%02X\r\n", flash_data);

    // Hardware Version
    sprintf(Hardware_ver, "V1.1");
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + HW_ADDRESS, Hardware_ver, 10);
    printf(" before Read Hardware Version: %s\r\n", Hardware_ver);
    flash_read_byte(TEST_FLASH_ADDRESS_START+HW_ADDRESS, Hardware_ver, 10);
    printf("after Read Hardware version --> %s \r\n",Hardware_ver);

    // Software Version
    sprintf(Software_ver, "V2.2");
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + SW_ADDRESS, Software_ver, 10);
    printf("Software Version: %s\r\n", Software_ver);

    // MAC Address
    mac_address[0] = 0x00;
    mac_address[1] = 0x00;
    mac_address[2] = 0x44;
    mac_address[3] = 0x45;
    mac_address[4] = 0x56;
    mac_address[5] = 0x03;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + MAC_ADDRESS, mac_address, 6);
    printf("MAC Address: %02X:%02X:%02X:%02X:%02X:%02X\r\n",
       mac_address[0], mac_address[1], mac_address[2],
       mac_address[3], mac_address[4], mac_address[5]);

    // Model Number
    sprintf(Model_number, "AT32F407");
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + MODEL_ADDRESS, Model_number, 20);
    printf("Model No:%s\r\n",Model_number);

    // IP Address
    device_ip[0] = 172;
    device_ip[1] = 16;
    device_ip[2] = 16;
    device_ip[3] = 73;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + IP_ADDRESS, device_ip, 4);
    printf("Device IP: %d.%d.%d.%d\r\n",device_ip[0], device_ip[1], device_ip[2], device_ip[3]);

    // Subnet Mask
    device_mask[0] = 255;
    device_mask[1] = 255;
    device_mask[2] = 255;
    device_mask[3] = 0;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + SUBNET_MASK_ADDRESS, device_mask, 4);
    printf("Device Subnet Mask: %d.%d.%d.%d\r\n",device_mask[0], device_mask[1], device_mask[2], device_mask[3]);


    // Gateway
    device_gw[0] = 172;
    device_gw[1] = 16;
    device_gw[2] = 16;
    device_gw[3] = 1;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + GATEWAY_ADDRESS, device_gw, 4);
    printf("Device Gateway : %d.%d.%d.%d\r\n",device_gw[0], device_gw[1], device_gw[2], device_gw[3]);
    

    // Web Username
    sprintf(web_user_name, "admin");
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + WEB_USER_NAME, web_user_name, 10);
    printf("UserName :%s\r\n",web_user_name);

    // Web Password
    sprintf(web_user_pass, "admin");
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + WEB_USER_PASS, web_user_pass, 10);
    printf("Web User Password:%s\r\n",web_user_pass);

    // Serial Number
    sprintf(Serial_number, "123456789");
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + SERIAL_NUB_ADDRESS, Serial_number, 20);
    printf("Serial No:%s\r\n",Serial_number);

    // Port Number (2 bytes, LSB first)
    port_number = 502;
    data[0] = (port_number) & 0xFF;        // LSB
    data[1] = (port_number >> 8) & 0xFF;   // MSB
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + PORT_NUB_ADDRESS, data, 2);
    printf("Port Number: %u\r\n", port_number);

    // RS485 Baudrate (4 bytes, LSB first)
    rs485_buadrate = 9600;
    data[0] = (rs485_buadrate) & 0xFF;
    data[1] = (rs485_buadrate >> 8) & 0xFF;
    data[2] = (rs485_buadrate >> 16) & 0xFF;
    data[3] = (rs485_buadrate >> 24) & 0xFF;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + RS485_BUADRATE_ADDRESS, data, 4);
    printf("RS485 Baudrate: %lu\r\n", rs485_buadrate);

    // RS485 Data Bit
    rs485_databit = 8;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + RS485_DATABIT_ADDRESS, &rs485_databit, 1);
    printf("RS485 Databit: %u\r\n", rs485_databit);

    // RS485 Parity
    rs485_parity = 0; // 0 - none, 1 - odd, 2 - even
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + RS485_PARITY_ADDRESS, &rs485_parity, 1);
    printf("RS485 Parity: %u\r\n", rs485_parity);  // 0=none, 1=odd, 2=even


    // RS485 Stop Bit
    rs485_stopbit = 1;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + RS485_STOPBIT_ADDRESS, &rs485_stopbit, 1);
    printf("RS485 Stopbit: %u\r\n", rs485_stopbit);


    // TCP Keep Count (2 bytes)
    tcp_keepcount = 30;
    data[0] = tcp_keepcount & 0xFF;
    data[1] = (tcp_keepcount >> 8) & 0xFF;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + TCP_KEEPCNT_ADDRESS, data, 2);
    printf("TCP Keep Count: %u\r\n", tcp_keepcount);


    // Slave Timeout (2 bytes)
    Slave_timeout = 50;
    data[0] = Slave_timeout & 0xFF;
    data[1] = (Slave_timeout >> 8) & 0xFF;
    err_status = flash_write_byte(TEST_FLASH_ADDRESS_START + SLAVE_TIMEOUT_ADDRESS, data, 2);
    printf("Slave Timeout: %u\r\n", Slave_timeout);

    printf("Flash write loop complete\r\n");

    // ?? Lock flash after all writes
    flash_lock();
}


void print_configuration(void)
{
     uint8_t data[4];
     printf("In print Function,Address of TEST_FLASH_ADDRESS_START: 0x%08lX\r\n", (unsigned long)TEST_FLASH_ADDRESS_START);
     //printf("In print ,0x%08lX\r\n", (unsigned long),TEST_FLASH_ADDRESS_START);
     flash_read_byte(TEST_FLASH_ADDRESS_START+HW_ADDRESS, Hardware_ver, 10);
     printf("Hardware version --> %s \r\n",Hardware_ver);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+SW_ADDRESS, Software_ver, 10);
     printf("Software version --> %s \r\n",Software_ver);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+MAC_ADDRESS, mac_address, 6);
    // printf("Device mac address --> %s \r\n",Mac_address);
     
     printf("Device Mac address --> %x:%x:%x:%x:%x:%x \r\n",mac_address[0],mac_address[1],mac_address[2],mac_address[3],mac_address[4],mac_address[5]);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+MODEL_ADDRESS, Model_number, 20);
     printf("Device model number --> %s \r\n",Model_number);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+SERIAL_NUB_ADDRESS, Serial_number, 20);
     printf("Device serial number --> %s \r\n",Serial_number);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+IP_ADDRESS, device_ip,4);
     printf("Device Default IP address --> %d.%d.%d.%d \r\n",device_ip[0],device_ip[1],device_ip[2],device_ip[3]);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+SUBNET_MASK_ADDRESS, device_mask,4);
     printf("Subnet Mask address --> %d.%d.%d.%d \r\n",device_mask[0],device_mask[1],device_mask[2],device_mask[3]);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+GATEWAY_ADDRESS, device_gw,4);
     printf("Default gateway address --> %d.%d.%d.%d \r\n",device_gw[0],device_gw[1],device_gw[2],device_gw[3]);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+ WEB_USER_NAME,web_user_name, 10);
     printf("Web page login user name --> %s \r\n",web_user_name);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+ WEB_USER_PASS,web_user_pass, 10);
     printf("Web page login user password --> %s \r\n",web_user_pass);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+ PORT_NUB_ADDRESS,data, 2);
     port_number = ((uint16_t)data[1] << 8) | data[0];
     printf("Port Number -----> %d \r\n",port_number);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_BUADRATE_ADDRESS,data, 4);
     rs485_buadrate = ((uint32_t)data[0]) | ((uint32_t)data[1] << 8) | ((uint32_t)data[2] << 16) | ((uint32_t)data[3] << 24);
     printf("RS485 baud rate  -----> %d \r\n",rs485_buadrate);
     
     flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_DATABIT_ADDRESS,&rs485_databit,1);
     printf("RS485 data length  -----> %d bit \r\n",rs485_databit);
     
    flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_PARITY_ADDRESS,&rs485_parity,1);
    if(rs485_parity == 0)
    {
         printf("RS485 None parity select   \r\n");
    }
    else if(rs485_parity == 1)
    {
         printf("RS485 Odd parity  select   \r\n");
    }
    else if(rs485_parity == 2)
    {
         printf("RS485 Even parity select   \r\n");
    }
    
    flash_read_byte(TEST_FLASH_ADDRESS_START+RS485_STOPBIT_ADDRESS,&rs485_stopbit,1);
    printf("RS485 number of stop bit  -----> %d bit \r\n",rs485_stopbit);
    
    flash_read_byte(TEST_FLASH_ADDRESS_START+TCP_KEEPCNT_ADDRESS,data, 2);
    tcp_keepcount = ((uint16_t)data[1] << 8) | data[0];
    printf("tcp error time out -----> %d second \r\n",tcp_keepcount);
    
    flash_read_byte(TEST_FLASH_ADDRESS_START+SLAVE_TIMEOUT_ADDRESS,data, 2);
    Slave_timeout = ((uint16_t)data[1] << 8) | data[0];
    printf("Slave time out -----> %d mili second \r\n",Slave_timeout*5);
       
}



/**
  * @}
  */

/**
  * @}
  */
