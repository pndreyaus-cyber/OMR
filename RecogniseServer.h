#ifndef SERVER_H
#define SERVER_H
#include "Recogniser.h"
#include "Print.h"
#include <memory>

class RecogniseServer{
public:
    void run(std::shared_ptr<Recogniser> recogniser, std::shared_ptr<Print> print);
};

#endif