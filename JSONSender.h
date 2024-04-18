#ifndef JSON_SENDER_H
#define JSON_SENDER_H

#include "opencv2/opencv.hpp"
#include "Sender.h"
#include <vector>

class JSONSender : public Sender{  
public:
    JSONSender(){}
    void send(std::vector<cv::Vec4i>& lines) override;
};

#endif