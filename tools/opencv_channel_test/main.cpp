#include <opencv2/opencv.hpp>
#include <iostream>

int main()
{
  cv::Mat bgr(120, 360, CV_8UC3, cv::Scalar(0, 0, 0));

  bgr(cv::Rect(0, 0, 120, 120)).setTo(cv::Scalar(0, 0, 255));     // red in BGR
  bgr(cv::Rect(120, 0, 120, 120)).setTo(cv::Scalar(0, 255, 0));   // green in BGR
  bgr(cv::Rect(240, 0, 120, 120)).setTo(cv::Scalar(255, 0, 0));   // blue in BGR

  const cv::Vec3b red_pixel = bgr.at<cv::Vec3b>(60, 60);
  const cv::Vec3b green_pixel = bgr.at<cv::Vec3b>(60, 180);
  const cv::Vec3b blue_pixel = bgr.at<cv::Vec3b>(60, 300);

  std::cout << "OpenCV CV_8UC3 default convention is BGR." << std::endl;
  std::cout << "Red block   raw bytes: [" << static_cast<int>(red_pixel[0]) << ", "
            << static_cast<int>(red_pixel[1]) << ", " << static_cast<int>(red_pixel[2]) << "]"
            << std::endl;
  std::cout << "Green block raw bytes: [" << static_cast<int>(green_pixel[0]) << ", "
            << static_cast<int>(green_pixel[1]) << ", " << static_cast<int>(green_pixel[2]) << "]"
            << std::endl;
  std::cout << "Blue block  raw bytes: [" << static_cast<int>(blue_pixel[0]) << ", "
            << static_cast<int>(blue_pixel[1]) << ", " << static_cast<int>(blue_pixel[2]) << "]"
            << std::endl;

  cv::Mat rgb_from_bgr;
  cv::cvtColor(bgr, rgb_from_bgr, cv::COLOR_BGR2RGB);
  const cv::Vec3b red_pixel_rgb = rgb_from_bgr.at<cv::Vec3b>(60, 60);
  std::cout << "After cv::COLOR_BGR2RGB, red block bytes become: ["
            << static_cast<int>(red_pixel_rgb[0]) << ", "
            << static_cast<int>(red_pixel_rgb[1]) << ", "
            << static_cast<int>(red_pixel_rgb[2]) << "]" << std::endl;

  cv::imwrite("opencv_bgr_blocks.png", bgr);
  cv::imshow("opencv_channel_test", bgr);
  std::cout << "Saved image to ./opencv_bgr_blocks.png" << std::endl;
  std::cout << "Window shows correctly because OpenCV imshow expects BGR input." << std::endl;
  std::cout << "Press any key in the window to exit." << std::endl;
  cv::waitKey(0);
  return 0;
}
