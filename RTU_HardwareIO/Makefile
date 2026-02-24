
# Detect platform (default = ARM)
PLATFORM ?= ARM64

# Compiler and paths based on platform
ifeq ($(PLATFORM), ARM)
    CX  := /root/gcc-arm-9.2-2019.12-x86_64-arm-none-linux-gnueabihf/bin/arm-none-linux-gnueabihf-gcc
    CXX := /root/gcc-arm-9.2-2019.12-x86_64-arm-none-linux-gnueabihf/bin/arm-none-linux-gnueabihf-g++
    
else ifeq ($(PLATFORM), ARM64)
    CX  := /root/arm-gnu-toolchain-12.3.rel1-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-gcc
    CXX := /root/arm-gnu-toolchain-12.3.rel1-x86_64-aarch64-none-linux-gnu/bin/aarch64-none-linux-gnu-g++
    
else
    $(error Unsupported PLATFORM "$(PLATFORM)". Use ARM or ARM64)
endif

BUILD_MODE   ?= release
ifeq ($(BUILD_MODE),release)
  OPTIM   := -O0
  DBG     := -g
else
  OPTIM   := -O0
  DBG     := -g
endif

#OPTIM   := -O0
#DBG     := -g
CXXFLAGS = -Wall -fPIC
#LDFLAGS = -shared -pthread 
LDFLAGS = -shared 

TARGET = librtuHardwareIO.so
SRCS := $(wildcard *.cpp)        # Automatically find all .cpp files in current dir


OBJS = $(SRCS:.cpp=.o)
OBJS := $(OBJS:.c=.o)   # Convert .c files to .o too

#OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.c
	$(CX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
