#pragma once


#include <algorithm>
#include <arpa/inet.h>
#include <atomic>
#include <csignal>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <netinet/in.h>
#include <set>
#include <string>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#include <unordered_set>
#include <vector>
#include "logger.hpp"

#define MAX_SIZE 600 
extern "C"
{
    int DigiRTUIOInit();
}

extern "C"
{
    void Tagwrite(int Index, int Value);
}

extern "C"
{
    double TagRead(int Index);
}


//structure to store the values of all the tags // 


typedef struct
{
    char TagName[50];
    char Type[5];
    int pin;
    int Quality;
    int Retain;
    int Init;
    int log;
    double value;
    char interface[40];  
    int GPIOChip;
}TagInfo;