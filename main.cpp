#include <vector>
#include <cstdlib>
#include "app.h"
#include "recogniser.h"
#include "sender.h"

using namespace cv;

Recogniser* factory(int recogniser_type){
    switch(recogniser_type){
        case 1:
            return new FakeRecogniser();
            break;
        default:
            return new FakeRecogniser();
    }
}

int main(int argc, char** argv) {    
    App app;
    Recogniser* recogniser = factory(1);
    Sender* sender = new JSONSender();
    app.run(recogniser, sender, std::atoi(argv[1]), std::atoi(argv[2]));
    delete recogniser;
    delete sender;
}
