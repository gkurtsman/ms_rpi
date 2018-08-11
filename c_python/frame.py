import numpy as np
import argparse
import imutils
import cv2
 
# construct the argument parse and parse the arguments
ap = argparse.ArgumentParser()
ap.add_argument("-v", "--video", help="path to the video file")
args = vars(ap.parse_args())


# load the video
#camera = cv2.VideoCapture(args["video"])
camera = cv2.VideoCapture(0)

# keep looping
while True:
	# grab the current frame and initialize the status text
	(grabbed, frame) = camera.read()
	status = "No Targets"
 
	# check to see if we have reached the end of the
	# video
	if not grabbed:
		break
 
	# show the frame and record if a key is pressed
	cv2.imshow("Original", frame)

	key = cv2.waitKey(1) & 0xFF
 
	# if the 'q' key is pressed, stop the loop
	if key == ord("q"):
		break
 
# cleanup the camera and close any open windows
camera.release()
cv2.destroyAllWindows()


