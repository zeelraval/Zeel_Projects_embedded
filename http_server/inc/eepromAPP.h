///////////////////////////////////////////////////////////////////////////////
//Include files                                                              //
///////////////////////////////////////////////////////////////////////////////

//#include "i2cAPP.h"
//#include "fsl_debug_console.h"
#include <stdio.h>
//#include "commonAPP.h"
//#include "../ip4_addr.h"
//#include "../tcp.h"

///////////////////////////////////////////////////////////////////////////////
//Macros                                                                     //
///////////////////////////////////////////////////////////////////////////////

#define EEPROM_I2C_BASE				LPI2C1						                        //I2c Base to comunicate with EEPROM

#define EEPROM_SLAVE_ADDRESS			0x50						                        //Slave address of EEPROM

#define EEPROM_SUB_ADD_SIZE                     2

#define EEPROM_SUB_ADD_FOR_CONFIG_FLAG          0x03            //If this address holds value int 1 then only read load config to board other wise default config will be loaded

#define EEPROM_SUB_ADD_FOR_IP	                0x04						                        //Sub Address for Device IP Address
#define EEPROM_SUB_ADD_FOR_NET_MASK		0x08						                        //Sub Address for Device Netmask
#define EEPROM_SUB_ADD_FOR_GATEWAY      	0x0C						                        //Sub Address for Device Gateway

#define EEPROM_SUB_ADD_FOR_SSID			0x10						                        //Sub Address for Sub-Station ID
#define EEPROM_SUB_ADD_FOR_FEEDERID		0x12						                        //Sub Address for Feeder ID

#define EEPROM_SUB_ADD_FOR_SERVER_IP       	0x14						                        //Sub Address for Remote Server IP
#define EEPROM_SUB_ADD_FOR_SERVER_PORT  	0x18						                        //Sub Address for Remote Server Port

#define EEPROM_SUB_ADD_FOR_METER_DATA_PERIOD    0x1A                                                                    //Sub Address for Period in Minutes for Meter data to be sent
#define EEPROM_SUB_ADD_FOR_ON_OFF_JUICE         0x1B                                                                    //Sub Address for Digital Output On/Off Juice

#define EEPROM_SUB_ADD_FOR_RTC_YEAR             0x1C                                                                    //Sub Address for RTC Year
#define EEPROM_SUB_ADD_FOR_RTC_MONTH            0x1D                                                                    //Sub Address for RTC Month
#define EEPROM_SUB_ADD_FOR_RTC_DATE             0x1E                                                                    //Sub Address for RTC Date
#define EEPROM_SUB_ADD_FOR_RTC_HOUR             0x1F                                                                    //Sub Address for RTC Hour
#define EEPROM_SUB_ADD_FOR_RTC_MINUTE           0x20                                                                    //Sub Address for RTC Minute
#define EEPROM_SUB_ADD_FOR_RTC_SECOND           0x21                                                                    //Sub Address for RTC Second

#define EEPROM_SUB_ADD_RS485_BAUDRATE           22
#define EEPROM_SUB_ADD_RS485_DATA_SIZE          26
#define EEPROM_SUB_ADD_RS485_PARITY             27
#define EEPROM_SUB_ADD_RS485_STOP_BIT           32
#define EEPROM_SUB_ADD_RS485_SLAVE_TIMEOUT      33
#define EEPROM_SUB_ADD_RS485_CHAR_TIMEOUT       35
#define EEPROM_SUB_ADD_RS485_SILENT_TIME        36
#define EEPROM_SUB_ADD_RS485_READ_CACHE         38
#define EEPROM_SUB_ADD_RS485_LOCAL_TCP_PORT     40
#define EEPROM_SUB_ADD_RS485_CONNECTION_IDLE    42
#define EEPROM_SUB_ADD_RS485_PROTOCOL           44
#define EEPROM_SUB_ADD_APPLICATION_MODE         56
#define EEPROM_SUB_ADD_NETWORK_PROTOCOL         62
#define EEPROM_SUB_ADD_REMOTE_SERVER_IP         65
#define EEPROM_SUB_ADD_REMOTE_TCP_PORT          69
#define EEPROM_SUB_ADD_RTU_VIRTUAL_ID           71
#define EEPROM_SUB_ADD_TCP_SLAVE_ID             72

#define EEPROM_SUB_ADD_ADD_TYPE                 73
#define EEPROM_SUB_ADD_DEV_IP                   82
#define EEPROM_SUB_ADD_DEV_NETMASK              86
#define EEPROM_SUB_ADD_DEV_GATEWAY              90
#define EEPROM_SUB_ADD_DEV_GATEWAY_NET_ID       94

#define EEPROM_SUB_ADD_ALIAS_NAME               95
#define EEPROM_SUB_ADD_SYS_TIMEOUT              113
#define EEPROM_SUB_ADD_WEB_AUTO_LOGOUT          115
#define EEPROM_SUB_ADD_UDP_CONFIG               117
#define EEPROM_SUB_ADD_PROTOCOL_EXCEPTION       124
#define EEPROM_SUB_ADD_CRC_EXCEPTION            125
#define EEPROM_SUB_ADD_TIMEOUT_EXCEPTION        126
#define EEPROM_SUB_ADD_BUSY_EXCEPTION           127
#define EEPROM_SUB_ADD_CHECK_TCP_HEADER         128

#define EEPROM_SUB_ADD_FILTER_IP0               129
#define EEPROM_SUB_ADD_FILTER_IP1               133
#define EEPROM_SUB_ADD_FILTER_IP2               137
#define EEPROM_SUB_ADD_FILTER_IP3               141
#define EEPROM_SUB_ADD_FILTER_IP4               145

#define NO_OF_PORT_DATA_ELEMENTS                17
#define NO_OF_NETWORK_DATA_ELEMENTS             14
#define NO_OF_FILTER_DATA_ELEMENTS              6

#define SAVE_AS_IP                              1
#define SAVE_AS_STR                             2
#define SAVE_AS_ONE_BYTE                        3
#define SAVE_AS_TWO_BYTE                        4
#define SAVE_AS_THREE_BYTE                      5


#define READ_BYTE_IP    			4						                        //No of bytes for IP Address to be read
#define READ_BYTE_SSID  			2						                        //No of bytes for SSID to be read
#define READ_BYTE_FEEDERID      		2						                        //No of bytes for Feeder ID to be read
#define READ_BYTE_PORT                  	2						                        //No of bytes for SSID to be read
#define READ_BYTE_PERIOD			1						                        //No of bytes for Period to be read
#define READ_BYTE_JUICE         		1						                        //No of bytes for Digital Output On/Off Juice to be read
#define READ_BYTE_RTC         		        6						                        //No of bytes for RTC read
#define READ_BYTE_BAUD         		        1
#define READ_ONE_BYTE                           1
#define READ_TWO_BYTE                           2
#define READ_THREE_BYTE                         3
#define READ_FOUR_BYTE                          4
#define READ_FIVE_BYTE                          5
#define READ_SIX_BYTE                           6
#define READ_NINE_BYTE                          9
#define READ_TWELVE_BYTE                        12
#define READ_EIGHTEEN_BYTE                      18

#define STR_CONFIG_DEVICE_IP_ADD		"Enter Device IP Address : "			                        //String To Display while Configuration
#define STR_CONFIG_DEVICE_NETMASK_ADD		"Enter Device NetMask : "	        	                        //String To Display while Configuration
#define STR_CONFIG_DEVICE_GATEWAY		"Enter Device Gateway :"			                        //String To Display while Configuration
#define STR_CONFIG_SSID				"Enter Sub-Station ID :"			                        //String To Display while Configuration
#define STR_CONFIG_FEEDERID			"Enter Feeder ID :"				                        //String To Display while Configuration
#define STR_CONFIG_DEVICE_REMOTE_SERVER_ADD	"Enter Remote Server IP Address :"		                        //String To Display while Configuration
#define STR_CONFIG_DEVICE_REMOTE_SERVER_PORT	"Enter Remote Server Port :"		                                //String To Display while Configuration
#define STR_CONFIG_METER_DATA_PERIOD		"Enter Period (In Minutes) for Meter Data to be sent :"			//String To Display while Configuration

#define STR_CONFIG_ON_OFF_JUICE 		"Enter EEPROM Date Time :"	                		        //String To Display while Configuration

#define NUM_IP  				1						                        //Configuration of Device IP Address by Number
#define NUM_NETMASK				2						                        //Configuration of Device Netmask by Number
#define NUM_GATEWAY				3						                        //Configuration of Device Gateway by Number
#define NUM_SSID				4						                        //Configuration of Sub-Station ID by Number
#define NUM_FEEDERID				5						                        //Configuration of Feeder ID by Number
#define NUM_SERVERIP				6						                        //Configuration of Remote Server IP Address by Number
#define NUM_SERVER_PORT				7						                        //Configuration of Local Server IP Address by Number
#define NUM_METER_DATA_PERIOD                   8                                                                       //Configuration of Meter Data Period in minutes by Number
#define NUM_ON_OFF_JUICE                        9                                                                       //Configuration of Digital Output On/Off Juice
#define NUM_RTC                                 10                                                                      //Configuration of RTC
//-----------------------------------------------------------------

//void delay_ms(uint32_t mSec);  //Digi

void write_flash_config_data(void);

//Structure for IP Address
struct configIP_ADD
{
	uint8_t ipAdd[READ_BYTE_IP];							//IP Address parts
};

struct PortData//17 data
{
       uint32_t RS485BaudRate;                      //RS485PortSettings
       uint8_t RS485DataSize;                   //RS485PortSettings
       //zeel-6/8/2025 uint8_t RS485Parity[6];                  //RS485PortSettings
       uint8_t RS485Parity;                  //RS485PortSettings
       uint8_t RS485StopBit;                    //RS485PortSettings
       uint16_t RS485SlaveTimeout;              //RS485PortSettings
       uint8_t RS485CharTimeout;                //RS485PortSettings
       uint16_t RS485SilentTime;                //RS485PortSettings
       uint16_t RS485ReadCache;                 //RS485PortSettings
       uint16_t RS485LocalTCPPort;              //RS485PortSettings
       uint16_t RS485ConnectionIdle;            //RS485PortSettings
       uint8_t RS485Protocol[15];               //RS485PortSettings
       uint8_t ApplicationMode[7];              //RS485MasterSlaveSettings
       uint8_t NetworkProtocol[4];              //RS485MasterSlaveSettings
       struct configIP_ADD RemoteServerIP;      //RS485MasterSlaveSettings
       uint16_t RemoteTCPPort;                  //RS485MasterSlaveSettings
       uint8_t RTUVirtualID;                    //RS485MasterSlaveSettings
       uint8_t TCPSlaveID;                      //RS485MasterSlaveSettings
};

struct NetworkData//14
{
        uint8_t AddType[10];
        struct configIP_ADD DevIP;
        struct configIP_ADD DevNetmask;
        struct configIP_ADD DevGateway;
        uint8_t GatewayNetID;
        uint8_t AliasNm[19];
        uint16_t SysTo;
        uint16_t WebAutoLogout;
        uint8_t UDPConfig[8];
        uint8_t ProtocolException;
        uint8_t CRCException;
        uint8_t TimeoutException;
        uint8_t BusyException;
        uint8_t CheckTCPHeader;
};

struct FilterData//6
{
	uint8_t FilterIPs[6][5];
	//uint8_t FilterIPs[0][1] = {0,0};
	uint8_t FlagFilter;
	uint8_t mySec;
};


struct MonitorData//9
{
        uint8_t ConnectedIPs[5][16];
        u16_t ConnectedIPs_PortNumer0;
        u16_t ConnectedIPs_PortNumer1;
        u16_t ConnectedIPs_PortNumer2;
        u16_t ConnectedIPs_PortNumer3;
       // u16_t ConnectedIPsPortNumer1;
       // u16_t ConnectedIPsPortNumer2;
        uint8_t CounterConnectedIPs;
        uint8_t AvailableConns;
        uint16_t QueuedMBReq;
        uint8_t BusyErr;
        uint8_t LastErr[4];
};

// Structure for IED Configurations to store in EEPROM
struct IEDconfigurations
{
	struct configIP_ADD deviceIP;								//Device IP Address
	struct configIP_ADD deviceNetmask;							//Device Net Mask
	struct configIP_ADD deviceGateway;							//Device Gateway
	struct configIP_ADD remoteServerIP;							//Remote Server IP Address
	uint16_t remoteServerPort;                  							//Local Server IP Address
	uint16_t ssid;										//Sub-Station ID
	uint16_t feederid;									//Feeder ID
        uint8_t MeterDataPeriod;                                                                //Meter Data period in minutes to be sent to server
        uint8_t ADMSOnOffJuice;                                                                //ADMS DO On / Off period in seconds to be sent to server
        uint8_t LoadConfigToBoard;
        uint8_t EEPROMDateTime[READ_BYTE_RTC];
};

struct ConverterConfig
{
        uint8_t ModelNm[30];
        uint8_t FirmwareVersion[30];
        uint8_t DevMAC[7];
        uint8_t InitialSwitch[5];
        struct PortData PortPageData ;
        struct NetworkData NetworkPageData;
        struct FilterData FilterPageData;
        struct MonitorData MonitorPageData;
        uint8_t FlagConfig;
        uint8_t password[10];
        u8_t loginFlag;
};

///////////////////////////////////////////////////////////////////////////////
//Definition of Functions                                                    //
///////////////////////////////////////////////////////////////////////////////

///Start Configuration Process
void ConfigProcess(void);

/// This function prints the configurations stored in EEPROM using a structure
/// @param[in]    configs           Pointer to the structure where stored configurations are fetched to print
void PrintConfig(struct IEDconfigurations *configs);

/// Save Coniguration to desired address of desired config no 
/// @param[in]    ConfigNo          No of config list to store data respectively
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t SaveConfig(uint8_t ConfigNo, uint8_t* data);

/// This function asks Yes or No and gives true or false as per character got.
uint8_t AskYN();

/// Function to get data typed from console to use in other functions
/// @param[in]    data              Pointer to the buffer which will hold typed data from console
void DGFetchData(uint8_t* data);

/// This function saves the configurations stored in EEPROM to a structure
/// @param[in]    configs           Pointer to the structure where configurations are saved from EEPROM
uint8_t DGReadConfigs(struct IEDconfigurations *mHandle);

/// Store Device IP Address
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldIpAdd          Gives old EEPROM data before storing new data
/// @param[in]    NewIPAdd          Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigDeviceIPAdd(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd);

/// Store Device Netmask
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldIpAdd          Gives old EEPROM data before storing new data
/// @param[in]    NewIPAdd          Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigDeviceNetmask(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd);

/// Store Device Gateway
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldIpAdd          Gives old EEPROM data before storing new data
/// @param[in]    NewIPAdd          Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigDeviceGateway(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd);

/// Store Remote Server IP Address
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldIpAdd          Gives old EEPROM data before storing new data
/// @param[in]    NewIPAdd          Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigRemoteServerIPAdd(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd);

///// Store Local Server IP Address
///// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
///// @param[in]    OldIpAdd          Gives old EEPROM data before storing new data
///// @param[in]    NewIPAdd          Gives new EEPROM data after storing new data
///// @retval       TRUE              Success
/////               FALSE             Failure
//uint8_t ConfigLocalServerIPAdd(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd);

uint8_t ConfigRemoteServerPort(char* data, uint16_t* OldPort, uint16_t* NewPort);

/// Store Device MAC Address's Last Part
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldMacAdd         Gives old EEPROM data before storing new data
/// @param[in]    NewMacAdd         Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigMacAdd(char* data, uint8_t* OldMacAdd, uint8_t* NewMacAdd);

/// Store Device Sub-Station ID
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldSSID           Gives old EEPROM data before storing new data
/// @param[in]    NewSSID           Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigSSID(char* data, uint16_t* OldSSID, uint16_t* NewSSID);

/// Store Device Feeder ID
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldFEEDERID       Gives old EEPROM data before storing new data
/// @param[in]    NewFEEDERID       Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigFEEDERID(char* data, uint8_t* OldFEEDERID, uint8_t* NewFEEDERID);

/// Store Device Transformer ID
/// @param[in]    data              Pointer to the buffer which will be stored in EEPROM
/// @param[in]    OldTXID           Gives old EEPROM data before storing new data
/// @param[in]    NewTXID           Gives new EEPROM data after storing new data
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ConfigTXID(char* data, uint8_t* OldTXID, uint8_t* NewTXID);

uint8_t ConfigMeterDataPeriod(char* data, uint8_t* OldPeriod, uint8_t* NewPeriod);
uint8_t ConfigADMSJuice(char* data, uint8_t* OldJuice, uint8_t* NewJuice);

/// Process IP address and store it to IP address structure
/// @param[in]    data              Pointer to the buffer which will be processed
/// @param[in]    mHandle           Pointer to structure which will hold processed IP Address
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t ProcessIPAdd(char* data, struct configIP_ADD *mHandle);

/// Convert Ip in char form to Int form
/// @param[in]    ip                Pointer to the buffer which will be in char format
/// @param[in]    intIP             Pointer to the buffer which will hold IP address in int form
/// @retval       TRUE              Success
///               FALSE             Failure
uint8_t CharIPToIntIP (char* ip, uint8_t* intIP);
uint8_t SetLoadConfig(void);
uint8_t ConfigEEPROM_RTC(char* data, uint8_t* OldRTC, uint8_t* NewRTC);

uint8_t ReadConverterConfigs(struct ConverterConfig *mHandle);

uint8_t ReadPortData(struct PortData *mHandle, int *Counter);
uint8_t ReadNetworkData(struct NetworkData *mHandle, int *Counter);
uint8_t ReadFilterData(struct FilterData *mHandle, int *Counter);

uint8_t ConfigBaudRateNo(char* data, uint8_t* OldBaud, uint8_t* NewBaud);

uint8_t ConfigDataSize(char* data, uint8_t* OldDataSize, uint8_t* NewDataSize);

uint8_t ConfigParityNo(char* data, uint8_t* OldParity, uint8_t* NewParity);

uint8_t ConfigStopBit(char* data, uint8_t* OldStopBit, uint8_t* NewStopBit);

uint8_t ConfigSlaveTimeout(char* data, uint8_t* OldSlaveTimeout, uint8_t* NewSlaveTimeout);

uint8_t ConfigCharTimeout(char* data, uint8_t* OldCharTimeout, uint8_t* NewCharTimeout);

uint8_t ConfigSilentTime(char* data, uint8_t* OldSilentTime, uint8_t* NewSilentTime);

uint8_t ConfigReadCache(char* data, uint8_t* OldReadCache, uint8_t* NewReadCache);

uint8_t ConfigLTP(char* data, uint8_t* OldLTP, uint8_t* NewLTP);

uint8_t ConfigConnectionIdle(char* data, uint8_t* OldConnectionIdle, uint8_t* NewConnectionIdle);

uint8_t ConfigProtocolNo(char* data, uint8_t* OldProtocol, uint8_t* NewProtocol);

uint8_t ConfigApplicationModeNo(char* data, uint8_t* OldApplicationMode, uint8_t* NewApplicationMode);

uint8_t ConfigNetworkProtocolNo(char* data, uint8_t* OldNetworkProtocol, uint8_t* NewNetworkProtocol);

uint8_t ConfigRemoteSrvIPAdd(char* data, uint8_t* OldIpAdd, uint8_t* NewIPAdd);

uint8_t ConfigRemoteTCPPort(char* data, uint8_t* OldRemoteTCPPort, uint8_t* NewRemoteTCPPort);

uint8_t ConfigRTUVirtualId(char* data, uint8_t* OldRTUVirtualId, uint8_t* NewRTUVirtualId);

uint8_t ConfigTCPSlaveId(char* data, uint8_t* OldTCPSlaveId, uint8_t* NewTCPSlaveId);

uint8_t StoreEEPROMDataToStruct(uint8_t *Data, int StoreType, uint8_t *StoringIP, uint8_t *StoringStr, uint8_t *Storing1Byte, uint16_t *Storing2Byte, uint32_t *Storinglong);
//void StoreEEPROMDataToThreeByte(uint8_t *Data, long *Storinglong);
//void StoreEEPROMDataToTwoByte(uint8_t *Data, uint16_t *Storing2Byte);
//void StoreEEPROMDataToOneByte(uint8_t *Data, uint8_t *Storing1Byte);
//void StoreEEPROMDataToStr(uint8_t *Data, uint8_t *StoringBuff);
//void StoreEEPROMDataToIP(uint8_t *Data, uint8_t *StoringBuff);
uint8_t ReadFromEEPROM(uint32_t SubAdd, uint8_t *DataBuff);
uint8_t WriteToEEPROM(uint32_t SubAdd, uint8_t *Data);
void AddFilterIP(struct ConverterConfig *mHandle, uint8_t *data);
void DeleteFilterIPByNum(struct ConverterConfig *mHandle, uint8_t *data);
void DeleteAllFilterIP(struct ConverterConfig *mHandle);
void SaveFilterFlag(struct ConverterConfig *mHandle);
void AddConnectedIP(struct ConverterConfig *mHandle, uint8_t *Data, u32_t IpInt);
void getMonitorData(struct ConverterConfig *mHandle);
