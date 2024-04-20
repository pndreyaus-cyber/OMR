#include <vector>
#include <cstdlib>
#include <memory>
#include <map>
#include <fstream>
#include <unordered_map>
#include "App.h"
#include "Recogniser.h"
#include "FakeRecogniser.h"
#include "OpencvRecogniser.h"
#include "Sender.h"
#include "JSONSender.h"
#include "Parameters.h"
#include "NormalPrint.h"
#include "Print.h"
using namespace cv;
//std::unordered_map<std::string, int> parameters;

std::shared_ptr<Recogniser> recogniserFactory(string recogniser){
    switch(recogniser){
        case 1:
            return std::make_shared<FakeRecogniser>();
            break;
        case 2:
            return std::make_shared<OpencvRecogniser>();
            break;
        default:
            return std::make_shared<FakeRecogniser>();
    }
}

std::shared_ptr<Sender> senderFactory(string sender){
    switch(sender){
        case 1:
            return std::make_shared<JSONSender>();
            break;
        default:
            return std::make_shared<JSONSender>();
    }
}
std::shared_ptr<Print> printFactory(string print){
    switch(print){
        case 1:
            return std::make_shared<FakePrint>();
            break;
        default:
            return std::make_shared<FakePrint>();
    }
}
int main(int argc, char** argv) {
    loadParameters();    
    App app;
    std::shared_ptr<Recogniser> recogniser = recogniserFactory();
    std::shared_ptr<Sender> sender = senderFactory();
    std::shared_ptr<Print> print = printFactory();
    app.run(recogniser, sender, print);
}
