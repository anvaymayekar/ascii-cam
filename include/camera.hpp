#pragma once
#include <opencv2/opencv.hpp>

#include "frame.hpp"

struct Camera {
    cv::VideoCapture cap;
    int device_id;

    Camera(int device_id = 0);
    bool open();
    bool capture(Frame &frame);
    void close();
    bool is_open();
};