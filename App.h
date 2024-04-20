#ifndef APP_H
#define APP_H
#include "Sender.h"
#include <memory>

class App{
public:
    void run(std::shared_ptr<Sender> sender);
};

#endif