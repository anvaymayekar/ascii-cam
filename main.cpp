#include <iostream>
#include <opencv2/opencv.hpp>

int main() {
    std::cout << "OpenCV version: " << CV_VERSION << std::endl;

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Could not open camera!" << std::endl;
        return -1;
    }

    std::cout << "Camera opened successfully!" << std::endl;
    cap.release();
    return 0;
}