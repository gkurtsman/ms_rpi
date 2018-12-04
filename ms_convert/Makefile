# Makefile for ms-convert build
LIBREALSENSE_TREE := $(HOME)/Develop/mine/IntelRealSense/librealsense_16_3
LIBREALSENSE_INCLUDES := $(LIBREALSENSE_TREE)/include
LIBREALSENSE_TOOLS := $(LIBREALSENSE_TREE)/tools
LIBREALSENSE_SRC := $(LIBREALSENSE_TREE)/src
LIBREALSENSE_IMGUI := $(LIBREALSENSE_TREE)/third-party/imgui
LIBREALSENSE_TCLAP := $(LIBREALSENSE_TREE)/third-party/tclap
LIBREALSENSE_3PARTY := $(LIBREALSENSE_TREE)/build/examples/record-playback/CMakeFiles/rs-record-playback.dir/__/__/third-party
LIBREALSENSE_COMMON := $(LIBREALSENSE_TREE)/common
MS_INCLUDES := ../include

#/usr/bin/c++ -DBUILD_EASYLOGGINGPP -DELPP_NO_DEFAULT_LOG_FILE -DELPP_THREAD_SAFE -DHWM_OVER_XU -DRS2_USE_V4L2_BACKEND -DUNICODE -I/home/gkurtsman/Develop/mine/IntelRealSense/librealsense_16_0/realsense2 -I/home/gkurtsman/Develop/mine/IntelRealSense/librealsense_16_0/tools/convert/rs-convert 

#-rdynamic ../../librealsense2.so.2.16.0 -lGLU -lGL -lm -lglfw -lusb-1.0 -Wl,-rpath,/home/gkurtsman/Develop/mine/IntelRealSense/librealsense_16_0/build: 

MCFLAGS := -I $(LIBREALSENSE_TOOLS) -I $(LIBREALSENSE_TOOLS)/../third-party/imgui
MCFLAGS += -isystem /usr/include/libusb-1.0 -I $(LIBREALSENSE_TREE)/common
MCFLAGS += -I converters -I $(LIBREALSENSE_INCLUDES)
MCFLAGS += -I $(LIBREALSENSE_SRC) -I $(LIBREALSENSE_IMGUI) -I $(LIBREALSENSE_COMMON)
MCFLAGS += -I $(LIBREALSENSE_TCLAP)/include -I $(LIBREALSENSE_TCLAP)/..
MCFLAGS += -pthread -fPIC -pedantic -Wno-missing-field-initializers -Wno-switch
MCFLAGS += -Wno-multichar -Wsequence-point -Wformat-security -mssse3 
MCFLAGS += -std=gnu++11 -fno-use-cxa-atexit
MCFLAGS += -I $(MS_INCLUDES) -I converters -Wno-narrowing -std=c++11 -O0 -g -ggdb
# MCFLAGS += -DWDT

LDFLAGS := -L /usr/local/lib -L /usr/lib/x86_64-linux-gnu
LDFLAGS += -L /usr/lib/gcc/x86_64-linux-gnu/5/
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui.cpp.o
LDFLAGS += $(LIBREALSENSE_3PARTY)/imgui/imgui_draw.cpp.o $(LIBREALSENSE_3PARTY)/imgui/imgui_impl_glfw.cpp.o
LDFLAGS += -l realsense2 -l pthread -l gcc_s -l rt 
LDFLAGS += -l GL -l GLU -l glfw -l c -l m
LDFLAGS += -l stdc++

all: ms-convert

ms-convert: ms-convert.cpp converters/converter-bin.hpp  converters/converter-csv.hpp \
			converters/converter-ply.hpp converters/converter-png.hpp converters/converter-raw.hpp
		g++ $(MCFLAGS) $@.cpp -o $@ $(LDFLAGS)
#		ld $@.o $(LDFLAGS) -o $@

clean:
	rm -f ms-convert *.o *.ini

install:
	cp ms-convert /usr/local/bin/


