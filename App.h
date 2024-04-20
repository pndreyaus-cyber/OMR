#ifndef APP_H
#define APP_H
#include "Sender.h"
#include <memory>
#include <string>

class App{
public:
void run(
    std::shared_ptr<Sender> sender,
    std::string true_img_num,
    std::string false_img_num
);
};

#endif