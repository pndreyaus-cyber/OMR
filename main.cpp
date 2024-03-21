#include <vector>
#include "app.h"
#include "recogniser.h"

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
    app.run(recogniser);
    delete recogniser;
}
