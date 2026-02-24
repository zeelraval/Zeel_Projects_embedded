#include "main.h"
#include "tinyxml2.h"
#include <algorithm>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <unistd.h>
#include<stdlib.h>
#include <map>
#include<string>


TagInfo Tag[MAX_SIZE];
int Tagcount = 0;

std::map<std::string, int> GPIOChip; // to store GPIO Chip using Key-Value : Std:string =>Key , GPIOChip:->Value .

int gpioget_value(int GPIOchip, int gpio_number);//Function for gpioget
void gpioset_value(int GPIOchip, int gpio_number, int gpio_value);// Function for gpioset 
void gpio_detect();//Function for gpiodetect.




// Make sure this server object is accessible at a higher scope
static std::thread serverThread;
static std::atomic<bool> serverThreadrunning{ false };

using namespace tinyxml2;



void* serverThreadFunc(void*)
{

    serverThreadrunning = true;    // REQUIRED to run the loop
    // Load the IEC 104 slave xml file.
    XMLDocument doc;

    XMLError result = doc.LoadFile("/home/root/zeel/digitalPin.xml");

    if (result == XML_SUCCESS)
    {
       LOG_INFO("XML File Loaded Correctly..\r\n");
    }

    XMLElement* optionsRoot = doc.FirstChildElement("Options");
    if (!optionsRoot)
    {
        LOG_ERROR("Missing<Options>.....\r\n");
        // std::cerr << "Missing <Options> node\n";


        return nullptr;
    }

    XMLElement* settingsroot = optionsRoot->FirstChildElement("settings");
    if (!settingsroot)
    {
        LOG_ERROR("Missing<setings>.....\r\n");
        // std::cerr << "Missing <Options> node\n";
        return nullptr;
    }

   
    XMLElement* iface = settingsroot->FirstChildElement("interface");

    while (iface)
    {
        const char* nameAttr = iface->Attribute("Name");
        int chip = iface->IntAttribute("GPIOChip");

        if (nameAttr)
        {
            GPIOChip[nameAttr] = chip; 
        } 

          iface = iface->NextSiblingElement("interface");
 
    }

    // Now print map
      std::cout << "\nAll interfaces stored in map:\n";
  for (const auto& entry : GPIOChip)
    {
        std::cout << "Interface: " << entry.first
            << ", GPIOChip: " << entry.second << std::endl;
    }

   
    XMLElement* tags = optionsRoot->FirstChildElement("Tags");
    if (!tags) {
        LOG_ERROR("Missing <TAGS>...\r\n");
        // std::cerr << "Missing <Tags> node\n";
        return nullptr;
    }

    XMLElement* tag = tags->FirstChildElement("Tag");
    while (tag)
    {
        TagInfo* t = &Tag[Tagcount];
        const char* nameAttr = tag->Attribute("Name");
        const char* typeAttr = tag->Attribute("Type");
        const char* pinAttr = tag->Attribute("Pin");
        const char* qualityAttr = tag->Attribute("Quality");
        const char* retainattr = tag->Attribute("Retain");
        const char* initAttr = tag->Attribute("Init");
        const char* logAttr = tag->Attribute("Log");
        const char* interfaceAttr = tag->Attribute("interface");
      //  const char* gpioAttr = tag->Attribute("GPIOChip");

        // Save to Struct // 

        if (nameAttr)
        {
            strcpy(t->TagName, nameAttr);

        }
        if (typeAttr)
        {
            strcpy(t->Type, typeAttr);
        }
        if (pinAttr)
        {
            t->pin = atoi(pinAttr);
        }
        if (qualityAttr)
        {
            t->Quality = atoi(qualityAttr);
        }
        if (retainattr)
        {
            t->Retain = atoi(retainattr);
        }
        if (initAttr)
        {
            t->Init = atoi(initAttr);
        }
        if (logAttr)
        {
            t->log = atoi(logAttr);
        }
        if (interfaceAttr)
        {
            strcpy(t->interface, interfaceAttr);
        }
        t->value = 0.0;
        Tagcount++;
        tag = tag->NextSiblingElement("Tag");
        LOG_DEBUG("Tag Name:%s,Type:%s,Pin:%d,retain:%d,Init:%d,Log:%d,interface:%s\n", t->TagName, t->Type, t->pin, t->Retain, t->Init, t->log, t->interface);

    }

    printf("[IEC104_Slave] Test.\n");

    // print all tags //

    while (serverThreadrunning)
    {
        //**********Detect the GPIO***********//

        gpio_detect(); // fills the GPIO MAP 

        LOG_INFO("----tags READ FROM xml ...\r\n");
            
            ////////////////////----------DIGITAL_INPUT------------------/////////////////////


             for (int i = 0; i < Tagcount; i++)
             {

                  if (strcmp(Tag[i].Type, "DI") == 0)
                  {
                            // Try to find this tag's interface in the detected GPIO chip map
                            auto DetectedchipNumber = GPIOChip.find(Tag[i].interface);
            
                                       // If the interface is found in map (chip detected)
                              if (DetectedchipNumber != GPIOChip.end())
                              {
                                      // Extract chip number from map
                                      int chip = DetectedchipNumber->second;
                                       int pin = Tag[i].pin;

                                      // store the Value into our gpioget_value Function //

                                         double V = (double)gpioget_value(chip, pin);
                                          Tag[i].value = V;

                                 LOG_DEBUG("[TAG]:->%s ,Interface:%s ,Chip:->%d , Pin:->%d , Value:%f\r\n", Tag[i].TagName, Tag[i].interface, chip, pin, Tag[i].value);

                              }

                                 // If chip/interface not detected -> skip this tag 
                             else
                             {

                                 LOG_DEBUG("[SKIPPING_TAG]:->%s ,Interface:%s Not Detected...\r\n", Tag[i].TagName, Tag[i].interface);
                             }

                  }        
           
        }

        std::this_thread::sleep_for(std::chrono::seconds(3));
        // Maybe log or monitor something here
    }
    return nullptr;
   
}

        
//---------------------- TagWrite ----------------------// 


void Tagwrite(int Index,double Value)
{

   LOG_DEBUG("**********Tag Write**********\r\n");

    if (strcmp(Tag[Index].Type, "DO") == 0)
    {
        gpioset_value(Tag[Index].GPIOChip, Tag[Index].pin, (int)Value);
        Tag[Index].value = Value;
     
    }
    else
    {
        LOG_ERROR("This is not Digital_outPut tag so writing not allowed Here..\r\n");
    }

}

//--------------------TagRead----------------------------------//



double TagRead(int Index)
{
    if (strcmp(Tag[Index].Type, "DI") == 0)
    {
       // LOG_DEBUG("Tag Reading Done SuccessFully..\r\n");

       double V = (double)gpioget_value(Tag[Index].GPIOChip, Tag[Index].pin);
       // int V = gpioget_value(Tag[Index].pin);//read GPIO 
       Tag[Index].value = V;

      //  LOG_DEBUG("Reading DI Pin:%d => Value:%f\n", Tag[Index].pin, Tag[Index].value);
    }
    else
    {
       // LOG_ERROR("This is not Digital_Input tag so Reading not allowed Here..\r\n");
    }
    
    return Tag[Index].value;

}

int DigiRTUIOInit()
{
    fflush(stdout);

    Logger::init();

    Logger::setLevel(Logger::DEBUG);


    LOG_INFO("[RTU Hardware IO_v4]  started in background thread.\n");
    LOG_DEBUG("************Helllo***************\r\n");
    pthread_t tid;
    int r = pthread_create(&tid, NULL, serverThreadFunc, NULL);
    LOG_DEBUG("pthread_create returned: %d\n", r);



    pthread_join(tid, nullptr);

    return 0;
}


//-----To Read  read digital input------------

int gpioget_value(int GPIOchip, int gpio_number)
{
    char cmd[64];//create string to store Read Command
    sprintf(cmd, "gpioget gpiochip%d %d", GPIOchip, gpio_number);//Here we have stored our gpioget gpiochip<gpio_chip> <gpio_no> into cmd buffer and GPIOchip=>Chip no , <gpio_no>=No for DI Read 
    FILE* fp = popen(cmd, "r");//=>Runs Command 

    if (fp == NULL)
    {
        //LOG_ERROR("Command Excution Failed...\r\n");
    }
    else
    {
       // LOG_DEBUG("Command Excution Done SuccessFully..\r\n");
    }
    char buffer[30];//=> to store value of output either it is 0 or 1 
    fgets(buffer, sizeof(buffer), fp);

    pclose(fp);

    int a = !atoi(buffer); // Convert Value from string to int .=>& value 0:- High 1:-Low 

    return a;

}



//---------------To write Digital OutPut----------------//

void gpioset_value(int GPIOchip, int gpio_number, int gpio_value)
{
     int OutPut_Value = gpio_value;//=>Value 0:=>High 1 :->Low 
     char set_cmd[100];//Create string to store write Command 
    sprintf(set_cmd, "gpioset gpiochip%d %d=%d", GPIOchip, gpio_number, OutPut_Value);
    int d = system(set_cmd);

   if (d != 0)
  {
        LOG_ERROR("Error!!Failed to Set GPio % d\n", gpio_number);
   }

}



//---------------To detect the Gpio---------------------------//

void gpio_detect()
{
    FILE* fp = popen("gpiodetect", "r");
    
    if (fp == NULL)
    {
        LOG_ERROR("Command Excution Failed..\r\n");
    }
    else
    {
        LOG_DEBUG("Command Excution Done SuccessFully..\r\n");
    }

    char buffer[100];// buffer to store the Command 

    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        if (strncmp(buffer, "gpiochip", strlen("gpiochip"))==0)
        {

            int chipNum = -1; // to store the GPIO CHip Number 

           
            if (sscanf(buffer, "gpiochip%d", &chipNum) == 1)
            {
                char chipName[32]; // to store the GPIO CHip Name from command o/p . 
                sscanf(buffer, "%s", chipName);          
                

                LOG_DEBUG("*****Detected Chips:gpiochip%d", chipNum);


                // Store in map// 
                GPIOChip[chipName] = chipNum;
            }

        }

    }

    pclose(fp);
}
