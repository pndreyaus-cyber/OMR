#ifndef APP_H
#define APP_H
#include "Print.h"
#include "Recogniser.h"
#include "Sender.h"
#include <memory>

class App{
public:
void run(
    std::shared_ptr<Recogniser> recogniser,
    std::shared_ptr<Sender> sender,
    std::shared_ptr<Print> print,
    string true_img_num,
    string false_img_num,
    string show_steps);
};

#endif