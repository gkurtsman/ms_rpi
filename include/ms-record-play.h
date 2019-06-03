#ifndef __MS_RECORD_PLAY_H__
#define __MS_RECORD_PLAY_H__

#define DEFAULT_JSON	"default.json"

#if 1
#define DEPTH_RES_WIDTH		640
#define DEPTH_RES_HEIGTH	480

#define COLOR_RES_WIDTH		640
#define COLOR_RES_HEIGTH	480

#define FRAME_RATE	15
#else
#define DEPTH_RES_WIDTH		1280
#define DEPTH_RES_HEIGTH	720

#define COLOR_RES_WIDTH		1280
#define COLOR_RES_HEIGTH	720

#define FRAME_RATE	15
#endif

#define FRAME_TIMEOUT 10000			 // ms
#define MAX_RECORD_TIME	60			// sec
#define MAX_SYNC_TIME	15			//sec
#define WORK_MODE_START_TIME	1	// sec
#define BAD_FRAMES_FOR_RESET	10	// frames

#define ARRAY_LN(arr) sizeof(arr)/sizeof(arr[0])
#define TEMPERATURE_MIN		5.0f
#define TEMPERATURE_MAX		40.0f
#define TEMPERATURE_MIN_ALARM 0.0f
#define TEMPERATURE_MAX_ALARM 45.0F

#if (ARCH == 1) || (ARCH == 2)
#define RUN_LED			"13"
#define STOP_BUTTON		"22"
#define HEAT_DEV		"18"
#define WDT_PERIOD		15	// sec, maximal period of BCM2835 WDT device
#define BUTTON_EXIT		2

#include <string>
/* GPIO Class
 * Purpose: Each object instantiated from this class will control a GPIO pin
 * The GPIO pin number must be passed to the overloaded class constructor
 */
class GPIOClass
{
public:
	GPIOClass();  // create a GPIO object that controls GPIO4 (default
	GPIOClass(std::string x); /* create a GPIO object that controls GPIOx,
								 where x is passed to this constructor */
	int export_gpio(); // exports GPIO
	int unexport_gpio(); // unexport GPIO
	int setdir_gpio(std::string dir); // Set GPIO Direction
	int setval_gpio(std::string val); // Set GPIO Value (putput pins)
	int getval_gpio(std::string& val); // Get GPIO Value (input/ output pins)
	std::string get_gpionum(); // return the GPIO number associated with the instance of an object
private:
	std::string gpionum; // GPIO number associated with the instance of an object
};
#endif

#endif
