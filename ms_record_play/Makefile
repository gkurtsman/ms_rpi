# Makefile for ms-record-play build
LIBREALSENSE_TREE := $(HOME)/Develop/librealsense
LIBREALSENSE_INCLUDES := $(LIBREALSENSE_TREE)/include
LIBREALSENSE_EXAMPLES := $(LIBREALSENSE_TREE)/examples
LIBREALSENSE_3PARTY := /home/bor/Develop/librealsense/build/examples/record-playback/CMakeFiles/rs-record-playback.dir/__/__/third-party

MCFLAGS := -I $(LIBREALSENSE_EXAMPLES) -I $(LIBREALSENSE_EXAMPLES)/../third-party/imgui
MCFLAGS += -std=c++11

LDFLAGS := -L /usr/local/lib -L /usr/lib/arm-linux-gnueabihf/ -l realsense2
LDFLAGS += -l GL -l GLU -l glfw
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui.cpp.o
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui_draw.cpp.o $(LIBREALSENSE_3PARTY)/imgui/imgui_impl_glfw.cpp.o

all: ms-recofd-play

ms-recofd-play: ms-record-play.cpp ms-record-play.h
		g++ $(MCFLAGS) ms-record-play.cpp -o ms-record-play $(LDFLAGS)

clean:
	rm -f ms-record-play *.ini
