// License: Apache 2.0. See LICENSE file in root directory.
// Copyright(c) 2015-2017 Intel Corporation. All Rights Reserved.
// Copyright(c) 2018 Microset LTD. All Rights Reserved.
// Author: Gennadiy Kurtsman gkurtsman@microset.ru

#include <rs.hpp> // Include RealSense Cross Platform API
#include <rsutil.h>
#include "example.hpp"          // Include short list of convenience functions for rendering
#include <rs_device.h>
#include <rs_types.h>
#include <librealsense2/rs_advanced_mode.hpp>
#include <rs_types.hpp>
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
#undef DEBUG_MSR
#include "debug.h"
#include "ms-record-play.h"

static const std::string no_camera_message = "No camera connected, please connect";
static const std::string platform_camera_name = "Platform Camera";

static char json = '\0';
static std::string file_json;

// Helper function for dispaying time conveniently
static std::string pretty_time(std::chrono::nanoseconds duration);

rs2::disparity_transform depth2disparity;
rs2::disparity_transform disparity2depth(false);
rs2::spatial_filter spat;
rs2::temporal_filter temp;

static void usage (std::string& prog_name)
{
	std::size_t found = prog_name.find_last_of("/\\");
	std::string fn = prog_name.substr(found+1,1000);
	printf ("usage: %s <arg>\n",fn.c_str());
	printf ("       arg is {-r,-p} [<file name>] - either (record to: '-r')\n");
	printf ("       or (play from: '-p') file 'file name'.\n");
	printf ("       -t time - recording time (sec)\n");
	printf ("       -h heat control\n");
}
 
	rs2::align align_to(RS2_STREAM_COLOR);
//	rs2::align align_to(RS2_STREAM_INFRARED);
//	rs2::align align_to(RS2_STREAM_DEPTH);
	rs2::colorizer color_map;

#if (ARCH == 1) || (ARCH == 2)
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

bool bottom_down = false;
bool bottom_up = false;
bool top_down = false;
bool top_up = false;
bool init_temp_print = true;

int temperature_control (rs2::sensor& sensor, GPIOClass *heat_dev)
{
	float temperature = sensor.get_option(RS2_OPTION_PROJECTOR_TEMPERATURE);
	if (init_temp_print) {
		printf ("temperature=%g\n",temperature);
		init_temp_print = false;
	}
	if (temperature < TEMPERATURE_MIN) {
		if (!bottom_down) {
			std::cout << "temperature min = " << temperature << "\n";
			bottom_down = true;
		}
		top_up = false;
		std::string val_1 ("1");
		heat_dev->setval_gpio(val_1);
	} else if (temperature > TEMPERATURE_MAX) {
		if (!top_up) {
			std::cout << "temperature max = " << temperature << "\n";
			top_up = true;
		}
		bottom_down = false;
		std::string val_0 ("0");
		heat_dev->setval_gpio (val_0);
	}
	return 0;
}

#endif

using pixel = std::pair<int, int>;

int frame_estimation (rs2::frameset frames)
{
	rs2::frame rs_frame = frames.get_depth_frame();
	rs2_intrinsics intr = rs_frame.get_profile().as<rs2::video_stream_profile>().get_intrinsics();
	rs2::depth_frame rs_depth = rs2::depth_frame(rs_frame);

	int width_FOV = intr.width;;
	int height_FOV = intr.height;
	pixel upixel;
	int bad_pixels = 0;
	int good_pixels = 0;
	
	for (int i = 0; i < width_FOV; i++) {
		for (int j = height_FOV / 2; j < height_FOV; j++) {
			float udist = rs_depth.get_distance(i, j);
			if (udist == 0)
				bad_pixels++;
			else
				good_pixels++;
		}
	}
	if (good_pixels < bad_pixels / 2)
		return -1;
	else
		return 0;
}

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

	rs2::frameset frames;
	long frame_count;
	rs2::context ctx;
	rs2::pipeline pipe;
	rs2::pipeline_profile profile;
	rs2::device device;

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

			profile = c.resolve(pipe);
			device = profile.get_device();
			if (device.is<rs400::advanced_mode>()) {
				auto advanced = device.as<rs400::advanced_mode>();
				if (!advanced.is_enabled())
					advanced.toggle_advanced_mode(true);
			}
			rs2::depth_sensor depth_sensor = device.first<rs2::depth_sensor>();
			if (depth_sensor.supports(RS2_OPTION_VISUAL_PRESET)) {
				printf ("YES, depth sensor supports visual preset %d\n",
					RS2_RS400_VISUAL_PRESET_DEFAULT);
					depth_sensor.set_option(RS2_OPTION_VISUAL_PRESET,
						RS2_RS400_VISUAL_PRESET_DEFAULT);
				printf ("depth sensor visual preset value %g\n",
					depth_sensor.get_option(RS2_OPTION_VISUAL_PRESET));
			} else
				printf ("ERROR, depth sensor doesn't supports visual preset\n");
			if (depth_sensor.supports(RS2_OPTION_EMITTER_ENABLED)) {
				depth_sensor.set_option(RS2_OPTION_EMITTER_ENABLED, 1.f); // Enable emitter
				printf ("YES, emitter enabling is supported\n");
			} else
				throw rs2::error ("ERROR, emitter enabling ish't supported\n");

			c.enable_stream(RS2_STREAM_DEPTH, -1, DEPTH_RES_WIDTH, DEPTH_RES_HEIGTH,
				RS2_FORMAT_Z16, FRAME_RATE);
			c.enable_stream(RS2_STREAM_COLOR, -1, COLOR_RES_WIDTH, COLOR_RES_HEIGTH,
				RS2_FORMAT_RGB8, FRAME_RATE);
			c.enable_stream(RS2_STREAM_INFRARED, -1, COLOR_RES_WIDTH, COLOR_RES_HEIGTH,
				RS2_FORMAT_Y8, FRAME_RATE);
			c.enable_record_to_file(filename);
		} else
			c.enable_device_from_file(filename);
		printf ("filename=%s\n", filename.c_str());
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
					view.second.frames_per_stream[stream_id] =
						view.second.colorize_frame.process(new_frame);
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
					view.second.frames_per_stream[stream_id] =
						view.second.colorize_frame.process(new_frame);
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
	bool heat_ctrl = false;

	std::string pname (argv[0]);
    device_container connected_devices;
	std::string inputstate;
    connected_devices.ctx.set_devices_changed_callback([&](rs2::event_information& info)
    {
        connected_devices.remove_devices(info);
    }); 

	if (argc < 2) {
		usage (pname);
		return EXIT_FAILURE;
	}

	signed char op;
	std::string filename;
	char action = '\0';

	while ((op = (char)getopt(argc, argv, "r::p::j::t::h")) != -1) {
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
		case 't':
			if (optarg)
				record_time = atol(optarg);
			else
				record_time = atol(argv[optind]);
			break;
		case 'h':
			heat_ctrl = true;
			break;
		default:
			usage(pname);
			return EXIT_FAILURE;
		}
	}
#if (ARCH == 1) || (ARCH == 2) 
	GPIOClass *heat_dev = new GPIOClass(HEAT_DEV);
	if (heat_ctrl) {
		heat_dev->export_gpio();
		std::string outdir("out");
		heat_dev->setdir_gpio(outdir);
	}
#endif

	if (!record_time)
		record_time = MAX_RECORD_TIME;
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
#endif // WDT

	connected_devices.enable_device(action, filename);

	struct timeval tv;
	int ret = gettimeofday(&tv, NULL);
	time_t begin_sec = tv.tv_sec;
	time_t end_sec = begin_sec;
	rs2::device device = connected_devices.pipe.get_active_profile().get_device();
	int seek_pos;
	rs2_error *err;

	const char* firmware_version = rs2_get_device_info((device.get()).get(),
		RS2_CAMERA_INFO_FIRMWARE_VERSION, &err);
	printf ("firmware version is %s\n", firmware_version);

	if (action == 'p') {	// play recorded file
		rs2::playback playback = device.as<rs2::playback>();
		int64_t playback_total_duration = playback.get_duration().count();
		std::string total_time = pretty_time(std::chrono::nanoseconds(playback_total_duration));
		printf ("total_time=%ldns, equal to %s\n",playback_total_duration,total_time.c_str());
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
		rs2::sensor stereo_sensor;

		for (rs2::sensor& sensor : device.query_sensors()) {
			std::string sensor_name = sensor.get_info(RS2_CAMERA_INFO_NAME);
			if (!sensor_name.compare("Stereo Module")) {
				std::cout << "Sensor name is " << sensor_name << "\n";
				stereo_sensor = sensor;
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
		rs2::frameset frames;
		int bad_sequence_ln = 0;

#if ARCH == 0
		std::string line;

		while (1) {
			struct timeval tv;
			ret = gettimeofday(&tv, NULL);
			time_t end_sec = tv.tv_sec;
			if (end_sec - begin_sec > record_time) {
				connected_devices.pipe.stop();
				usleep(50000);
				break;
			}
			if (end_sec - begin_sec > WORK_MODE_START_TIME) {
				frames = connected_devices.pipe.wait_for_frames(FRAME_TIMEOUT + 5);
				int ret = frame_estimation(frames);
				if (ret < 0)
					bad_sequence_ln++;
				else
					bad_sequence_ln = 0;
				if (bad_sequence_ln > BAD_FRAMES_FOR_RESET) {
					printf ("BAD FRAMES, camera reset\n");
					device.hardware_reset(); //Will disconnect the camera and reconnect it.
					break;
				}
			} 
			
		}
#else	// ARCH = 1 || ARCH == 2
#ifdef WDT
		wdt_mark = begin_sec;
#endif
		while(1) {
			struct timeval tv;
			ret = gettimeofday(&tv, NULL);
			time_t end_sec = tv.tv_sec;
			if (heat_ctrl)
				temperature_control (stereo_sensor, heat_dev);
#ifdef WDT
			if (end_sec - wdt_mark > WDT_PERIOD / 5) {
				wdt_mark = end_sec;
				if (write(watchdog_fd, "\0", 1) < 0)
					std::cerr << "cannot ping WDT" << "\n";
			}
#endif
			if (end_sec - begin_sec > record_time) {
				connected_devices.pipe.stop();
				usleep(50000);
				break;
			}
			if (end_sec - begin_sec > WORK_MODE_START_TIME) {
				if (!((end_sec - begin_sec) % 8)) {
					frames = connected_devices.pipe.wait_for_frames(FRAME_TIMEOUT + 5);
					int ret = frame_estimation(frames);
					if (ret < 0)
						bad_sequence_ln++;
					else
						bad_sequence_ln = 0;
					if (bad_sequence_ln > BAD_FRAMES_FOR_RESET) {
						printf ("BAD FRAMES, camera reset\n");
						device.hardware_reset(); //Will disconnect the camera and reconnect it.
						break;
					}
				}
			}
		}
//		connected_devices.pipe.stop();
		if (heat_ctrl)
			heat_dev->unexport_gpio();
		delete heat_dev;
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
