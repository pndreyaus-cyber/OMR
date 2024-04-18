#ifndef SENDER_H
#define SENDER_H

#include "opencv2/opencv.hpp"
#include <vector>

class Sender{
public:
    virtual ~Sender(){}
    virtual void send(std::vector<cv::Vec4i>& lines) = 0;
};
#endif