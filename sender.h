#ifndef SENDER_H
#define SENDER_H

#include "opencv2/opencv.hpp"
#include <vector>

using namespace cv;

class Sender{
public:
    virtual ~Sender(){}
    virtual void send(std::vector<Vec4i>& lines) = 0;
};

class JSONSender : public Sender{  
public:
    JSONSender(){}
    void send(std::vector<Vec4i>& lines) override;
};

#endif