#ifndef APP_H
#define APP_H

#include "recogniser.h"
#include "sender.h"

class App{
public:
    void run(Recogniser *recogniser, Sender* sender, int OP, int img_num);
};

#endif