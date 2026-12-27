import ctypes # call C libraries
import cv2 # opencv for camera & image processing
import numpy as np


# -------------------------- ARG & RES TYPES ------------------------------- #
lib = ctypes.CDLL("./dither.so") # loads the compiled library
lib.invert.argtypes = [
        np.ctypeslib.ndpointer(np.uint8, flags="C_CONTIGUOUS"), # np array of bytes but a pointer to the first element
        ctypes.c_int,
        ctypes.c_int,
        ctypes.c_int,
] # tells what the invert function expects so it converts and type checks
lib.invert.restype = None # function returns void

lib.grayscale_dither.argtypes = [
        np.ctypeslib.ndpointer(np.uint8, flags="C_CONTIGUOUS"),
        ctypes.c_int,
        ctypes.c_int,
        ctypes.c_int,
]
lib.grayscale_dither.restype = None

lib.bayernxn_dither.argtypes = [
        np.ctypeslib.ndpointer(np.uint8, flags="C_CONTIGUOUS"),
        ctypes.c_int,
        ctypes.c_int,
        ctypes.c_int,
        ctypes.c_int,
]
lib.bayernxn_dither.restype = None


cam = cv2.VideoCapture(0) # opens first camera
cv2.namedWindow("camera", cv2.WINDOW_NORMAL) # creates resizable window
cv2.resizeWindow("camera", 960, 720) # set size

while True:
    ok, frame = cam.read()
    if not ok:
        break
    img = cv2.resize(frame, (320, 240))

    lib.bayernxn_dither(img, *img.shape, 8) # * unpacks the tuple

    cv2.imshow("camera", img)
    if cv2.waitKey(1) & 0xFF == ord("q"): # always waits 1 ms & keep 8 lowest bits
        break

cam.release()
cv2.destroyAllWindows()
