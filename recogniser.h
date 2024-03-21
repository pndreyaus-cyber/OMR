#ifndef RECOGNISER_H
#define RECOGNISER_H

#include "table.h"
#include "opencv2/opencv.hpp"

using namespace cv;

class Recogniser{
public:
    virtual ~Recogniser(){}
    virtual Table recognise(Mat* image) = 0;
};

class FakeRecogniser : public Recogniser{  
public:
    FakeRecogniser(){}
    Table recognise(Mat* image) override;
};

#endif