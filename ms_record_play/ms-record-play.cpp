// License: Apache 2.0. See LICENSE file in root directory.
// Copyright(c) 2015-2017 Intel Corporation. All Rights Reserved.
// Copyright(c) 2018 Microset LTD. All Rights Reserved.
// Author: Gennadiy Kurtsman gkurtsman@microset.ru

#include <librealsense2/rs.hpp> // Include RealSense Cross Platform API
#include <librealsense2/rsutil.h>
#include "example.hpp"          // Include short list of convenience functions for rendering
#include <librealsense2/rs_advanced_mode.hpp>
//#include <api.h>
#include <librealsense2/rs_device.h>
#include <librealsense2/rs_types.h>
#include <librealsense2/hpp/rs_types.hpp>
#include <imgui.h>
#include "imgui_impl_glfw.h"
#include <chrono>

// Includes for time display
#include <sstream>
#include <iostream>
#include <fstream>
#include <streambuf>
#include <istream>
#include <iomanip>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#ifdef WDT
#include <linux/watchdog.h>
#endif
#include <errno.h>

#include <sys/time.h>
#include <string>
#include <stdio.h>
#include <stdlib.h>

#include <poll.h>
#include <map>
#include <algorithm>
#include <mutex>                    // std::mutex, std::lock_guard
#include <cmath>                    // std::ceil

#define DEBUG_MSR
#include "debug.h"
#include "ms-record-play.h"

static const std::string no_camera_message = "No camera connected, please connect";
static const std::string platform_camera_name = "Platform Camera";

static char json = '\0';
static std::string file_json;

// Helper function for dispaying time conveniently
static std::string pretty_time(std::chrono::nanoseconds duration);
static void draw_seek_bar(rs2::playback& playback, int* seek_pos, float2& location, float width);

	rs2::disparity_transform depth2disparity;
	rs2::disparity_transform disparity2depth(false);
	rs2::spatial_filter spat;
	rs2::temporal_filter temp;

static void usage (std::string& prog_name)
{
	std::size_t found = prog_name.find_last_of("/\\");
	std::string fn = prog_name.substr(found+1,1000);
	printf ("usage: %s <arg>\n",fn.c_str());
	printf ("       arg is {-r,-p} [<file name>] [-j file name] - either (record to: '-r')\n");
	printf ("       or (play from: '-p') file 'file name'.\n");
	printf ("       -j file name - optional file .json with preset values\n");
	printf ("       -t time - recording time (sec)\n");
}
 
	rs2::align align_to(RS2_STREAM_COLOR);
//	rs2::align align_to(RS2_STREAM_INFRARED);
//	rs2::align align_to(RS2_STREAM_DEPTH);
	rs2::colorizer color_map;

#if ARCH == 1
GPIOClass::GPIOClass()
{
	this->gpionum = "40";	//GPIO4 is default
}

GPIOClass::GPIOClass(std::string gnum)
{
	this->gpionum = gnum;  //Instatiate GPIOClass object for GPIO pin number "gnum"
}

int GPIOClass::export_gpio()
{
	std::string export_str = "/sys/class/gpio/export";
	std::ofstream exportgpio(export_str.c_str()); /* Open "export" file. Convert C++ string to
													C string. Required for all Linux pathnames */
	if (!exportgpio.is_open()){
		printf (" OPERATION FAILED: Unable to export GPIO %s\n", export_str.c_str());
		return -1;
	}

	exportgpio << this->gpionum ; //write GPIO number to export
	exportgpio.close(); //close export file
	return 0;
}

int GPIOClass::unexport_gpio()
{
	std::string unexport_str = "/sys/class/gpio/unexport";
	std::ofstream unexportgpio(unexport_str.c_str()); //Open unexport file
	if (!unexportgpio.is_open()){
		printf(" OPERATION FAILED: Unable to unexport GPIO %s",unexport_str.c_str());
		return -1;
	}

	unexportgpio << this->gpionum ; //write GPIO number to unexport
	unexportgpio.close(); //close unexport file
	return 0;
}

int GPIOClass::setdir_gpio(std::string dir)
{

	std::string setdir_str ="/sys/class/gpio/gpio" + this->gpionum + "/direction";
	std::ofstream setdirgpio(setdir_str.c_str()); // open direction file for gpio
	if (!setdirgpio.is_open()){
		printf (" OPERATION FAILED: Unable to set direction of GPIO %s", setdir_str.c_str());
		return -1;
	}

	setdirgpio << dir; //write direction to direction file
	setdirgpio.close(); // close direction file
	return 0;
}

int GPIOClass::setval_gpio(std::string val)
{

	std::string setval_str = "/sys/class/gpio/gpio" + this->gpionum + "/value";
	std::ofstream setvalgpio(setval_str.c_str()); // open value file for gpio
	if (!setvalgpio.is_open()){
		printf (" OPERATION FAILED: Unable to set the value of GPIO %s",setval_str.c_str());
		return -1;
	}

	setvalgpio << val ;//write value to value file
	setvalgpio.close();// close value file
		return 0;
}

int GPIOClass::getval_gpio(std::string& val){

	std::string getval_str = "/sys/class/gpio/gpio" + this->gpionum + "/value";
	std::ifstream getvalgpio(getval_str.c_str());// open value file for gpio
	if (getvalgpio.is_open() < 0){
		printf (" OPERATION FAILED: Unable to get value of GPIO %s",getval_str.c_str());
		return -1;
	}

	getvalgpio >> val ;  //read gpio value

	if(val != "0")
		val = "1";
	else
		val = "0";

	getvalgpio.close(); //close the value file
	return 0;
}

std::string GPIOClass::get_gpionum(){

	return this->gpionum;

}
#endif

using pixel = std::pair<int, int>;

// Toggle helper class will be used to render the coordinate button
struct toggle
{
    toggle() : x(0.f), y(0.f) {}
    toggle(float x, float y)
        : x(std::min(std::max(x, 0.f), 1.f)),
          y(std::min(std::max(y, 0.f), 1.f))
    {}

    // Move from [0,1] space to pixel space of specific frame
    pixel get_pixel(rs2::depth_frame frame) const
    {
        int px = x * frame.get_width();
        int py = y * frame.get_height();
        return{ px, py };
    }

    void render(const window& app)
    {
        // Render a circle
        const float r = 10;
        const float segments = 16;
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE_MINUS_DST_COLOR, GL_ONE_MINUS_SRC_COLOR);
        glColor3f(0.f, 1.0f, 0.0f);
        glLineWidth(2);
        glBegin(GL_LINE_STRIP);
        for (auto i = 0; i <= segments; i++)
        {
            auto t = 2 * M_PI * float(i) / segments;
            glVertex2f(x * app.width()  + cos(t) * r,
                       y * app.height() + sin(t) * r);
        }
        glEnd();
        glDisable(GL_BLEND);
        glColor3f(1.f, 1.f, 1.f);
    }

    // This helper function is used to find the button
    // closest to the mouse cursor
    // Since we are only comparing this distance, sqrt can be safely skipped
    float dist_2d(const toggle& other) const
    {
        return pow(x - other.x, 2) + pow(y - other.y, 2);
    }

    float x;
    float y;
    bool selected = false;
};

// Application state shared between the main-thread and GLFW events
struct state
{
    bool mouse_down = false;
    toggle button;
};

	state app_state;

class device_container
{
    // Helper struct per pipeline
    struct view_port
    {
        std::map<int, rs2::frame> frames_per_stream;
        rs2::colorizer colorize_frame;
        texture tex;
        rs2::pipeline pipe;
        rs2::pipeline_profile profile;
    };

public:

	rs2::pipeline pipe;
	rs2::frameset frames;
	long frame_count;
	rs2::context ctx;

	void enable_device(unsigned char op, std::string& filename)
	{
		std::string str ("0");
		std::lock_guard<std::mutex> lock(_mutex);
		show = true;
		frame_count = 0;
		rs2::config c;

		if (op == 'r') {							// is "r"
			auto devices = ctx.query_devices();
			size_t device_count = devices.size();
			if (!device_count) {
				std::cout <<"No device detected. Is it plugged in?\n";
				return;
			}
			dbg ("device_count=%ld",device_count);
			rs400::advanced_mode dev = devices[0];
#if 1
			if (dev.is<rs400::advanced_mode>()) {
				auto advanced_mode_dev = dev.as<rs400::advanced_mode>();
				if (advanced_mode_dev.is_enabled()) {
					dbg ("%s","disable advanced mode");
					advanced_mode_dev.toggle_advanced_mode(true);
				}
				dbg ("%s","advanced mode is disabled");
			}
#else
			auto advanced_mode_dev = dev.as<rs400::advanced_mode>();
			if (advanced_mode_dev.is_enabled()) {
				dbg ("%s","disable advanced mode");
				advanced_mode_dev.toggle_advanced_mode(true);
			}
			auto depth_control_group = advanced_mode_dev.get_depth_control(2);
			dbg ("%s","advanced mode is enabled");
			while(1);
#endif
			sleep(1);
			dbg ("%s","before pipe.start");
			rs2::pipeline_profile profile = pipe.start();
			struct timeval tv_1;
			struct timeval tv_2;
			gettimeofday(&tv_1, NULL);
			gettimeofday(&tv_2, NULL);
			while (tv_2.tv_sec - tv_1.tv_sec < 2) {
				for (auto&&view : _devices) {/* some time is necessary to calm
								 advanced mode frames; this fact
								 is found during excercises with rs camera*/
					view.second.pipe.wait_for_frames();
				}
				gettimeofday(&tv_2, NULL);
			}
			pipe.stop();
			dbg ("%s\n","pipe.stop()");

			/* doc/rs400/rs400_advanced_mode.html */
#if 1
			if (dev.is<rs400::advanced_mode>()) {
				// Check if advanced-mode is enabled
				auto advanced_mode_dev = dev.as<rs400::advanced_mode>();
				if (!advanced_mode_dev.is_enabled()) {
					// Enable advanced-mode
					dbg ("%s","Enable advanced-mode");
					advanced_mode_dev.toggle_advanced_mode(true);
				}
				dbg ("%s","advanced-mode is enabled");
				sleep(1);
				std::string FN;
				if (json == '\0')
					FN = DEFAULT_JSON;
				else
					FN = file_json;
				dbg ("FN=%s",FN.c_str());
#if 0
				int f = open (FN.c_str(),O_RDONLY);
				if (f < 0) {
					printf("Error opening file! %d\n",errno);
					exit(1);
				}
				char raw_data_buffer [8192];
				size_t raw_data_size = read (f, raw_data_buffer,sizeof(raw_data_buffer));
				std::string str ((const char*)raw_data_buffer, raw_data_size);
#else
				std::ifstream t(FN);
				std::string str((std::istreambuf_iterator<char>(t)),std::istreambuf_iterator<char>());
#endif
				dev.load_json(str);
				auto depth_control_group = advanced_mode_dev.get_depth_control(2);
			} else
				printf ("ERROR: %s\n","Current device doesn't support advanced-mode!");
#endif

			c.enable_stream(RS2_STREAM_DEPTH, -1, DEPTH_RES_WIDTH, DEPTH_RES_HEIGTH,
				RS2_FORMAT_Z16, FRAME_RATE);
			c.enable_stream(RS2_STREAM_COLOR, -1, COLOR_RES_WIDTH, COLOR_RES_HEIGTH,
				RS2_FORMAT_RGB8, FRAME_RATE);
			c.enable_stream(RS2_STREAM_INFRARED, -1, COLOR_RES_WIDTH, COLOR_RES_HEIGTH,
				RS2_FORMAT_Y8, FRAME_RATE);
			c.enable_record_to_file(filename);
			dbg ("filename=%s", filename.c_str());
		} else
			c.enable_device_from_file(filename);
		// Start the pipeline with the configuration
		rs2::pipeline_profile profile = pipe.start(c);
	// Hold it internally

		if (op == 'p') {
			_devices.emplace(str, view_port{ {},{},{}, pipe, profile });
		}
	}

    void remove_devices(const rs2::event_information& info)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        // Go over the list of devices and check if it was disconnected
        auto itr = _devices.begin();
        while(itr != _devices.end())
        {
            if (info.was_removed(itr->second.profile.get_device())) {
                itr = _devices.erase(itr);
            }
            else
            {
                ++itr;
            }
        }
    }

    size_t device_count()
    {
        std::lock_guard<std::mutex> lock(_mutex);
        return _devices.size();
    }

    int stream_count()
    {
        std::lock_guard<std::mutex> lock(_mutex);
        int count = 0;
        for (auto&& sn_to_dev : _devices)
        {
            for (auto&& stream : sn_to_dev.second.frames_per_stream)
            {
                if (stream.second)
                {
                    count++;
                }
            }
        }
        return count;
    }

	bool poll_one_frame()
	{
		std::lock_guard<std::mutex> lock(_mutex);
		for (auto&&view : _devices) {
//			if (view.second.pipe.poll_for_frames(&frames)) {
			/* TODO: bool return isn't right */
				struct timeval tv;
				int tret = gettimeofday(&tv, NULL);
				suseconds_t begin_usec = tv.tv_sec * 1000000 + tv.tv_usec;
				frames = view.second.pipe.wait_for_frames(FRAME_TIMEOUT + 5);
				tret = gettimeofday(&tv, NULL);
//				if ((((tv.tv_sec * 1000000 + tv.tv_usec) - begin_usec) < 1000) && frame_count)
//					return false;
				frame_count++;
				// TODO: postprocessing ??:
				frames = align_to.process(frames);
				rs2::frame depth = frames.get_depth_frame();
				/* determinating width and height for information aim */
				if (show) {
					rs2_intrinsics intr =
						depth.get_profile().as<rs2::video_stream_profile>().get_intrinsics();
					printf ("picture width = %d, height = %d, rate = %d\n",
						intr.width, intr.height, FRAME_RATE);
					show = false;
				}
				for (int i = 0; i < frames.size(); i++) {
					rs2::frame new_frame = frames[i];
					int stream_id = new_frame.get_profile().unique_id();
#if ARCH == 0 || ARCH == 2
					view.second.frames_per_stream[stream_id] =
						view.second.colorize_frame.process(new_frame);
#else
					view.second.frames_per_stream[stream_id] =
						view.second.colorize_frame.process(new_frame);
#endif
				}
				return true;
//			}
		}
	}


    void poll_frames()
    {
        std::lock_guard<std::mutex> lock(_mutex);
        // Go over all device
        for (auto&& view : _devices)
        {
            // Ask each pipeline if there are new frames available
            if (view.second.pipe.poll_for_frames(&frames))
            {
				frame_count++;
				// postprocessing:
				frames = align_to.process(frames);
				rs2::frame depth = frames.get_depth_frame();
#if 1
				depth = depth2disparity.process(depth);
				depth = spat.process(depth);
				depth = temp.process(depth);
				depth = disparity2depth.process(depth);
#endif
				/* determinating width and height for information aim */
				if (show) {
					rs2_intrinsics intr =
						depth.get_profile().as<rs2::video_stream_profile>().get_intrinsics();
					printf ("picture widts = %d, height = %d, rate = %d\n",
						intr.width, intr.height, FRAME_RATE);
					show = false;
				}

				for (int i = 0; i < frames.size(); i++)
				{
					rs2::frame new_frame = frames[i];
					int stream_id = new_frame.get_profile().unique_id();
#if ARCH == 0 || ARCH == 2
					view.second.frames_per_stream[stream_id] =
						view.second.colorize_frame.process(new_frame);
#else
					view.second.frames_per_stream[stream_id] =
						view.second.colorize_frame.process(new_frame);
#endif
				}
			}
		}
	}

	void render_textures(int cols, int rows, float view_width, float view_height)
    {
		// Define application state and position the ruler buttons
        std::lock_guard<std::mutex> lock(_mutex);
        int stream_no = 0;
        for (auto&& view : _devices)
        {
            // For each device get its frames
            for (auto&& id_to_frame : view.second.frames_per_stream)
            {
                // If the frame is available
                if (id_to_frame.second)
                {
                    view.second.tex.upload(id_to_frame.second);
                }
                rect frame_location{ view_width * (stream_no % cols), view_height * (stream_no / cols), view_width, view_height };
                if (rs2::video_frame vid_frame = id_to_frame.second.as<rs2::video_frame>())
                {
                    rect adjuested = frame_location.adjust_ratio({ static_cast<float>(vid_frame.get_width())
                                                                 , static_cast<float>(vid_frame.get_height()) });
                    view.second.tex.show(adjuested);
                    stream_no++;
                }
            }
        }
    }
private:
	bool show;
    std::mutex _mutex;
    std::map<std::string, view_port> _devices;
};

int main(int argc, char * argv[]) try
{
/*
	rs2::decimation_filter dec;
	dec.set_option(RS2_OPTION_FILTER_MAGNITUDE, 2);
HERE: to include post-processing
*/
	time_t record_time = 0;

	std::string pname (argv[0]);
    device_container connected_devices;
#if ARCH == 1
	std::string inputstate;
	GPIOClass* run_led = new GPIOClass(RUN_LED);
	GPIOClass* stop_button = new GPIOClass(STOP_BUTTON);
#ifdef WDT
	time_t wdt_mark;
#endif
#endif

	if (argc < 2) {
		usage (pname);
		return EXIT_FAILURE;
	}

	signed char op;
	std::string filename;
	char action = '\0';

	while ((op = (char)getopt(argc, argv, "r::p::j::t::")) != -1) {
		dbg ("optarg=%s",optarg);

		switch (op) {
		case 'r':
			if (action != '\0') {
				printf ("one of 'r' and 'p' options can appear\n");
				usage(pname);
				return EXIT_FAILURE;
			}
			action = op;
			if (optarg)
				filename = optarg;
			else
				filename = argv[optind];
			break;
		case 'p':
			if (action != '\0') {
				printf ("one of 'r' and 'p' options can appear\n");
				usage(pname);
				return EXIT_FAILURE;
			}
			action = op;
			if (optarg)
				filename = optarg;
			else
				filename = argv[optind];
			break;
		case 'j':
			if (action != 'p') {
				json = op;
				if (optarg)
					file_json = optarg;
				else
					file_json = argv[optind];
			}
			break;
		case 't':
			if (optarg)
				record_time = atol(optarg);
			else
				record_time = atol(argv[optind]);
			break;
		default:
			usage(pname);
			return EXIT_FAILURE;
		}
	}
	if (!record_time)
		record_time = MAX_RECORD_TIME;
#if ARCH == 1
#ifdef WDT
		int watchdog_fd = open("/dev/watchdog", O_WRONLY);

		if (watchdog_fd == -1) {
			std::cerr << "cannot open watchdog device" << "\n";
			return EXIT_FAILURE;
		}

		int timeout = WDT_PERIOD;
		if (ioctl(watchdog_fd, WDIOC_SETTIMEOUT, &timeout) < 0) {
			std::cerr << "cannot set wdt period" << "\n";
			return EXIT_FAILURE;
		}
		struct timeval tv_w;
		gettimeofday(&tv_w,NULL);
		time_t begin_sec_w = tv_w.tv_sec;
		time_t end_sec_w = begin_sec_w;
		if (write(watchdog_fd, "\0", 1) < 0)
			printf ("cannot ping WDT\n");
		while ((end_sec_w - begin_sec_w) < MAX_SYNC_TIME) {
			gettimeofday(&tv_w,NULL);
			end_sec_w = tv_w.tv_sec;
			time_t end_sec_w = begin_sec_w;
			if (write(watchdog_fd, "\0", 1) < 0)
				printf ("cannot ping WDT\n");
			sleep(2);
		}
#endif	
#endif /* ARCH == 1 */

	connected_devices.enable_device(action, filename);

	struct timeval tv;
	int ret = gettimeofday(&tv, NULL);
	time_t begin_sec = tv.tv_sec;
	time_t end_sec = begin_sec;
	rs2::device device = connected_devices.pipe.get_active_profile().get_device();
	int seek_pos;

	if (action == 'p') {	// play recorded file
		rs2::playback playback = device.as<rs2::playback>();
		int64_t playback_total_duration = playback.get_duration().count();
		std::string total_time = pretty_time(std::chrono::nanoseconds(playback_total_duration));
#if ARCH == 1
		printf ("total_time=%lldns, equal to %s\n",playback_total_duration,total_time.c_str());
#else
		printf ("total_time=%ldns, equal to %s\n",playback_total_duration,total_time.c_str());
#endif
	    window app(1280, 960, "CPP Multi-Camera Example");
		while (app) {
			auto playback_status = playback.current_status();
			int64_t progress_duration = playback.get_position();
			if (progress_duration >= playback_total_duration)
				break;
			connected_devices.poll_one_frame();
			auto total_number_of_streams = connected_devices.stream_count();
			if (total_number_of_streams == 0) {
				draw_text(int(std::max(0.f, (app.width() / 2) - no_camera_message.length() * 3)),
				int(app.height() / 2), no_camera_message.c_str());
			} else {
            	float2 location = { app.width() / 4, 4 * app.height() / 5 + 110 };
//            	draw_seek_bar(playback , &seek_pos, location, app.width() / 2);
				int cols = int(std::ceil(std::sqrt(total_number_of_streams)));
				int rows = int(std::ceil(total_number_of_streams / static_cast<float>(cols)));

				float view_width = (app.width() / cols);
				float view_height = (app.height() / rows);

				connected_devices.render_textures(cols, rows, view_width, view_height);
				float b_x = 0.45f;
				float b_y = 0.5f;
				for (int i=0; i<rows; i++)
				for (int j=0; j<cols; j++) {
					float bviewer_x = 1.f / cols * j + b_x / cols;
					float bviewer_y = 1 / rows * i + b_y / rows;
					app_state.button = { bviewer_x, bviewer_y };
					app_state.button.render(app);
				}
			}
		}
		printf ("frame count = %ld\n",connected_devices.frame_count);
		connected_devices.pipe.stop();
	} else {
		struct timeval tv;
		int ret = gettimeofday(&tv, NULL);
		time_t begin_sec = tv.tv_sec;

		for (rs2::sensor& sensor : device.query_sensors()) {
			std::string sensor_name = sensor.get_info(RS2_CAMERA_INFO_NAME);
			if (!sensor_name.compare("Stereo Module")) {
				std::cout << "Sensor name is " << sensor_name << "\n";
				if (sensor.is<rs2::roi_sensor>()) {
					dbg ("%s","is roi sensor");
					rs2::roi_sensor roi_s(sensor);
					rs2::region_of_interest roi;
					roi.min_x=200;
					roi.min_y=180;
					roi.max_x=440;
					roi.max_y=300;
					rs2_error* e = nullptr;
//					rs2_set_region_of_interest((const rs2_sensor*)&sensor, 200, 180, 440, 300, &e);
				sensor.as<rs2::roi_sensor>().set_region_of_interest(roi);
				} else
					printf ("%s\n","is not roi sensor");
			}
		}
#if ARCH == 0 || ARCH == 2
		std::string line;

		while (1) {
#if 1
			struct timeval tv;
			ret = gettimeofday(&tv, NULL);
			time_t end_sec = tv.tv_sec;
			if (end_sec - begin_sec > record_time) {
				connected_devices.pipe.stop();
				usleep(50000);
				break;
			}
#else
			printf ("to stop print symbol 's' and <enter>\n");
			std::getline(std::cin, line);
			if (line.c_str()[0] == 's') {
				connected_devices.pipe.stop();
				usleep(50000);
				break;
			}
#endif
		}
#else
		printf ("to stop push button\n"); 
#ifdef WDT
		wdt_mark = begin_sec;
#endif
		stop_button->export_gpio();
		run_led->export_gpio();

		stop_button->setdir_gpio("in");
		run_led->setdir_gpio("out");
		run_led->setval_gpio("1");

		while(1) {
#if 0
			usleep(500000);
			stop_button->getval_gpio(inputstate);
			if (inputstate == "1") {
				run_led->setval_gpio("0");
				goto button_exit;
			}
#endif
			struct timeval tv;
			ret = gettimeofday(&tv, NULL);
			time_t end_sec = tv.tv_sec;
			if (end_sec - begin_sec > MAX_RECORD_TIME) {
				connected_devices.pipe.stop();
				break;
			}
#ifdef WDT
			if (end_sec - wdt_mark > WDT_PERIOD / 5) {
				wdt_mark = end_sec;
				if (write(watchdog_fd, "\0", 1) < 0)
					std::cerr << "cannot ping WDT" << "\n";
			}
#endif
		}
//		connected_devices.pipe.stop();
		stop_button->unexport_gpio();
		run_led->unexport_gpio();
		delete stop_button;
		delete run_led;
#ifdef WDT
		/* watchtog stopping:
		if (write(watchdog_fd, "V", 1) < 0)
			std::cerr << "cannot stop WDT" << "\n";
		*/
		close(watchdog_fd);
#endif
#endif
	}
//	connected_devices.~device_container();
	return EXIT_SUCCESS;
#if ARCH==1
button_exit:
	stop_button->unexport_gpio();
	run_led->unexport_gpio();
	delete stop_button;
	delete run_led;
	return BUTTON_EXIT;
#endif
}
catch (const rs2::error & e)
{
    std::cerr << "RealSense error calling " << e.get_failed_function() << "(" << e.get_failed_args() << "):\n    " << e.what() << std::endl;
	dbg ("function : %s",__func__);
    return EXIT_FAILURE;
}
catch (const std::exception & e)
{
    std::cerr << e.what() << std::endl;
	dbg ("function : %s",__func__);
    return EXIT_FAILURE;
}

void draw_seek_bar(rs2::playback& playback, int* seek_pos, float2& location, float width)
{
    int64_t playback_total_duration = playback.get_duration().count();
    auto progress = playback.get_position();
    double part = (1.0 * progress) / playback_total_duration;
    *seek_pos = static_cast<int>(std::max(0.0, std::min(part, 1.0)) * 100);
    auto playback_status = playback.current_status();
#if 1
//TODO: these names aren't resolved
    ImGui::PushItemWidth(width);
    ImGui::SetCursorPos({ location.x, location.y });
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 12);
    if (ImGui::SliderInt("##seek bar", seek_pos, 0, 100, "", true))
    {
        //Seek was dragged
        if (playback_status != RS2_PLAYBACK_STATUS_STOPPED) //Ignore seek when playback is stopped
        {
            auto duration_db = std::chrono::duration_cast<std::chrono::duration<double, std::nano>>(playback.get_duration());
            auto single_percent = duration_db.count() / 100;
            auto seek_time = std::chrono::duration<double, std::nano>((*seek_pos) * single_percent);
            playback.seek(std::chrono::duration_cast<std::chrono::nanoseconds>(seek_time));
        }
    }
    std::string time_elapsed = pretty_time(std::chrono::nanoseconds(progress));
    ImGui::SetCursorPos({ location.x + width + 10, location.y });
    ImGui::Text("%s", time_elapsed.c_str());
    ImGui::PopStyleVar();
    ImGui::PopItemWidth();
#endif
}

std::string pretty_time(std::chrono::nanoseconds duration)
{
    using namespace std::chrono;
    auto hhh = duration_cast<hours>(duration);
    duration -= hhh;
    auto mm = duration_cast<minutes>(duration);
    duration -= mm;
    auto ss = duration_cast<seconds>(duration);
    duration -= ss;
    auto ms = duration_cast<milliseconds>(duration);

    std::ostringstream stream;
    stream << std::setfill('0') << std::setw(hhh.count() >= 10 ? 2 : 1) << hhh.count() << ':' <<
        std::setfill('0') << std::setw(2) << mm.count() << ':' <<
        std::setfill('0') << std::setw(2) << ss.count();
    return stream.str();
}
