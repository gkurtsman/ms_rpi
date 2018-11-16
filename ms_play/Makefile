# Makefile for ms-record-play build
LIBREALSENSE_TREE := $(HOME)/Develop/mine/IntelRealSense/librealsense_16_0
LIBREALSENSE_INCLUDES := $(LIBREALSENSE_TREE)/include
LIBREALSENSE_EXAMPLES := $(LIBREALSENSE_TREE)/examples
LIBREALSENSE_SRC := $(LIBREALSENSE_TREE)/src
LIBREALSENSE_IMGUI := $(LIBREALSENSE_TREE)/third-party/imgui
LIBREALSENSE_3PARTY := $(LIBREALSENSE_TREE)/build/examples/record-playback/CMakeFiles/rs-record-playback.dir/__/__/third-party
LIBREALSENSE_COMMON := $(LIBREALSENSE_TREE)/common
MS_INCLUDES := ../include

MCFLAGS := -I $(LIBREALSENSE_EXAMPLES) -I $(LIBREALSENSE_EXAMPLES)/../third-party/imgui
MCFLAGS += -I $(LIBREALSENSE_SRC) -I $(LIBREALSENSE_IMGUI) -I $(LIBREALSENSE_COMMON)
MCFLAGS += -I $(MS_INCLUDES) -Wno-narrowing -std=c++11 -O0 -g -ggdb
# MCFLAGS += -DWDT

LDFLAGS := -L /usr/local/lib -L /usr/lib/arm-linux-gnueabihf/ -l realsense2
LDFLAGS += -l GL -l GLU -l glfw
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui.cpp.o
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui_draw.cpp.o $(LIBREALSENSE_3PARTY)/imgui/imgui_impl_glfw.cpp.o


all: ms-play

ms-play: ms-play.cpp $(MS_INCLUDES)/ms-play.h
		g++ $(MCFLAGS) -DINFR $@.cpp -o $@i $(LDFLAGS)
		g++ $(MCFLAGS) -DDEPTH $@.cpp -o $@d $(LDFLAGS)

clean:
	rm -f ms-playi ms-playd ms-play *.ini

install:
	cp ms-playi /usr/local/bin/
	cp ms-playd /usr/local/bin/

