#!/bih/sh -e

export LIBREALSENSE_TREE=$HOME/Develop/librealsense.orig
export LIBREALSENSE_INCLUDES=$LIBREALSENSE_TREE/include
export LIBREALSENSE_EXAMPLES=$LIBREALSENSE_TREE/examples
CFLAGS="-std=c++11 -I $LIBREALSENSE_EXAMPLES -I $LIBREALSENSE_EXAMPLES/../third-party/imgui"
# /home/bor/Develop/librealsense~/build/examples/ms_record_play/CMakeFiles/ms-record-play.dir/__/__/third-party/imgui/imgui.cpp.o"
LDFLAGS="-L /usr/local/lib -L /usr/lib/arm-linux-gnueabihf/ -l realsense2 -l GL -l GLU -l glfw"
export CFLAGS
export LDFLAGS

g++ $CFLAGS ms-record-play.cpp -o ms-record-play $LDFLAGS
