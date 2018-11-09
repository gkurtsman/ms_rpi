# Makefile for ms-record-play build
ARCH=1 #1 - arm, 0 - x86_64 desktop, 2 - x86_64 UP board
LIBREALSENSE_TREE := $(HOME)/Develop/librealsense
LIBREALSENSE_INCLUDES := $(LIBREALSENSE_TREE)/include
LIBREALSENSE_EXAMPLES := $(LIBREALSENSE_TREE)/examples
LIBREALSENSE_SRC := $(LIBREALSENSE_TREE)/src
LIBREALSENSE_IMGUI := $(LIBREALSENSE_TREE)/third-party/imgui
LIBREALSENSE_3PARTY := $(LIBREALSENSE_TREE)/build/examples/record-playback/CMakeFiles/rs-record-playback.dir/__/__/third-party
LIBREALSENSE_COMMON := $(LIBREALSENSE_TREE)/common

MS_INCLUDES := ../include

MCFLAGS := -I $(LIBREALSENSE_EXAMPLES) -I $(LIBREALSENSE_EXAMPLES)/../third-party/imgui
MCFLAGS := -I $(LIBREALSENSE_SRC) -I $(LIBREALSENSE_IMGUI) -I $(LIBREALSENSE_COMMON)
MCFLAGS += -I $(MS_INCLUDES) -std=c++11 -DARCH=$(ARCH) -O2 #-O0 -g -ggdb3
MCFLAGS += -DWDT

LDFLAGS := -L /usr/local/lib -L /usr/lib/arm-linux-gnueabihf/ -l realsense2
LDFLAGS += -l GL -l GLU -l glfw
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui.cpp.o
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui_draw.cpp.o $(LIBREALSENSE_3PARTY)/imgui/imgui_impl_glfw.cpp.o


all: ms-recofd-play

ms-recofd-play: ms-record-play.cpp $(MS_INCLUDES)/ms-record-play.h
		g++ $(MCFLAGS) ms-record-play.cpp -o ms-record-play $(LDFLAGS)

clean:
	rm -f ms-record-play *.ini

install: ms-record-play
	cp ms-record-play /usr/local/bin
