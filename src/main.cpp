#include "utils.h"
#include <iostream>
#include <opencv2/opencv.hpp>

int main()
{
    cv::VideoCapture cap("input.mp4");
    if (!cap.isOpened())
    {
        std::cerr << "Error opening video file" << std::endl;
        return -1;
    }

    cv::Mat frame;
    cap >> frame;
    std::cout << "Frame shape: " << frame.size() << std::endl;

    int width = frame.cols;
    int height = frame.rows;
    cv::Rect roi(width / 2, height / 2, width / 2, height / 2);
    cv::Mat bl_quadrant = frame(roi).clone();

    CircleEstimate circle = estimateFisheyeCircle(bl_quadrant);

    cv::Point center(bl_quadrant.cols / 2, bl_quadrant.rows / 2);
    std::cout << circle.radius << "\n" << circle.center << "\n" << center << "\n";

    cv::circle(bl_quadrant, circle.center, circle.radius, cv::Scalar(0, 255, 0), 2, cv::LINE_AA);
    cv::circle(bl_quadrant, circle.center, 4, cv::Scalar(0, 0, 255), // Red
               cv::FILLED);

    const std::string windowName = "Frame";
    cv::namedWindow(windowName, cv::WINDOW_AUTOSIZE);
    while (true)
    {
        cv::imshow(windowName, bl_quadrant);

        // Process UI events
        cv::waitKey(30);

        // Exit if the window has been closed
        if (cv::getWindowProperty(windowName, cv::WND_PROP_VISIBLE) < 1)
        {
            break;
        }
    }
    cap.release();
    cv::destroyAllWindows();
    return 0;
}
