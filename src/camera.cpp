#include "camera.hpp"

Camera::Camera(int device_id) : device_id(device_id) {
}

bool Camera::open() {
    cap.open(device_id);
    return cap.isOpened();
}

bool Camera::capture(Frame &frame) {
    cv::Mat mat;
    if (!cap.read(mat)) return false;

    cv::cvtColor(mat, mat, cv::COLOR_BGR2RGB);
    cv::resize(mat, mat, cv::Size(frame.width, frame.height));

    for (int row = 0; row < frame.height; row++) {
        for (int col = 0; col < frame.width; col++) {
            cv::Vec3b pixel = mat.at<cv::Vec3b>(row, col);
            frame.at(row, col) = {pixel[0], pixel[1], pixel[2]};
        }
    }
    return true;
}

void Camera::close() {
    cap.release();
}

bool Camera::is_open() {
    return cap.isOpened();
}