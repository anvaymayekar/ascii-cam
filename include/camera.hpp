#pragma once
#include <opencv2/opencv.hpp>
#include <string>

#include "frame.hpp"

struct Camera {
    cv::VideoCapture cap;
    int device_id;
    std::string video_path;
    bool is_video_file;

    Camera(int device_id = 0);
    Camera(const std::string &path);
    bool open();
    bool capture(Frame &frame);
    void close();
    bool is_open();
};