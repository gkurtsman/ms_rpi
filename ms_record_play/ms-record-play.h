#ifndef __MS_RECORD_PLAY_H__
#define __MS_RECORD_PLAY_H__
#if 1
#define DEPTH_RES_WIDTH		640
#define DEPTH_RES_HEIGTH	480

#define COLOR_RES_WIDTH		640
#define COLOR_RES_HEIGTH	480

#define FRAME_RATE	15
#else
#define DEPTH_RES_WIDTH		480
#define DEPTH_RES_HEIGTH	270

#define COLOR_RES_WIDTH		424
#define COLOR_RES_HEIGTH	240

#define FRAME_RATE	15
#endif

#define FRAME_TIMEOUT 10000 // ms

#endif
