import pyrealsense2 as rs
from imutils.video import FPS
import numpy as np
import argparse
import imutils
import cv2
import os.path

DEBUG=1
 
# construct the argument parse and parse the arguments
ap = argparse.ArgumentParser()
ap.add_argument("-i", "--input", type=str, help="path to the video file")
args = ap.parse_args()
if not args.input:
    from_bag_file = False
    print("camera input isn't supported by now")
    exit()
else:
    if os.path.splitext(args.input)[1] != ".bag":
        print("The given file is not of correct file format.")
        print("Only .bag files are accepted")
        exit()
    from_bag_file = True

# load the video

if from_bag_file:
    pipeline = rs.pipeline()
    if DEBUG:
        print("pipeline()=",pipeline)
    config = rs.config()
    if DEBUG:
        print("rs.config()")
    rs.config.enable_device_from_file(config, args.input)
    if DEBUG:
        print("enable_device_from_file()")
    config.enable_stream(rs.stream.color) #, 640, 480, rs.format.rgb8, 15) #TODO: infrared should be here
#    config.enable_stream(rs.stream.color,format=rs.format.rgb8);
    if DEBUG:
        print("enable_stream()")
    pipeline.start(config)
    if DEBUG:
        print("pipeline.start(config)")
else:
    print("to implement input from rs-camera later")
    exit()

# start the FPS counter
fps = FPS().start()

try:
    # keep looping
    while True:
        # grab the current frame and initialize the status text
        if DEBUG:
            print("pipeline()=",pipeline)
        a = pipeline.poll_for_frames(frame)
        a = True
        if a == True:
            print("poll OK")
        else:
            print("poll FAILED")
#        frames = pipeline.wait_for_frames()
#        frame = pipeline.wait_for_frames()
#        color_frame = frames.get_color_frame()
#        color_image = np.asanyarray(color_frame.get_data())
#        status = "No Targets"
    
        # show the frame and record if a key is pressed
#        cv2.imshow("Original", color_image)

#        k = cv2.waitKey(1) & 0xFF

        fps.update()

        # if the `q` key was pressed, break from the loop
#        if k == ord("q"):
#            break

        fps.stop()
        print("[INFO] elasped time: {:.2f}".format(fps.elapsed()))
        print("[INFO] approx. FPS: {:.2f}".format(fps.fps()))

    pipeline.stop()
    cv2.destroyAllWindows()

finally:
    pass
