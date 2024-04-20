#include <vector>
//#include <cstdlib>
#include <memory>
//#include <fstream>
#include <unordered_map>
#include "Recogniser.h"
#include "FakeRecogniser.h"
#include "OpencvRecogniser.h"
#include "Parameters.h"
#include "FakePrint.h"
#include "JSONPrint.h"
#include "Print.h"
#include "RecogniseServer.h"
//std::unordered_map<std::string, int> parameters;

std::shared_ptr<Recogniser> recogniserFactory(){
    switch(parameters["recogniser"]){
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

std::shared_ptr<Print> printFactory(){
    switch(parameters["printer"]){
        case 1:
            return std::make_shared<FakePrint>();
            break;
        case 2:
            return std::make_shared<JSONPrint>();
        default:
            return std::make_shared<FakePrint>();
    }
}

int main(int argc, char** argv) {
    loadParameters();    
    RecogniseServer srv;
    std::shared_ptr<Recogniser> recogniser = recogniserFactory();
    std::shared_ptr<Print> print = printFactory();
    srv.run(recogniser, print);
}
