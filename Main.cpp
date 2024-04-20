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

std::shared_ptr<Recogniser> recogniserFactory(string recogniser){
    if(recogniser == "fake"){
        return std::make_shared<FakeRecogniser>();
    }else if(recogniser == "opencv"){
        return std::make_shared<OpencvRecogniser>();
    }else{
        return std::make_shared<FakeRecogniser>();
    }
}

std::shared_ptr<Sender> senderFactory(string sender){
    if(sender == "json"){
        return std::make_shared<JSONSender>();
    }else{
        return std::make_shared<JSONSender>();
    }
}
std::shared_ptr<Print> printFactory(string print){
    if(print == "normal"){
        return std::make_shared<NormalPrint>();
    }else{
        return std::make_shared<NormalPrint>();
    }
}
int main(int argc, char** argv) {
    std::string parametersFileName;
    if(argc == 1){
        parametersFileName = "ParameterValues.txt";
    }else{
        parametersFileName = argv[1];
    }
    std::unordered_map<std::string, std::string> parameters = loadParameters(parametersFileName);    
    App app;
    std::shared_ptr<Recogniser> recogniser = recogniserFactory(parameters["recogniser"]);
    std::shared_ptr<Sender> sender = senderFactory(parameters["sender"]);
    std::shared_ptr<Print> print = printFactory(parameters["print"]);
    app.run(
        recogniser, 
        sender,
        print,
        parameters["true_img_num"],
        parameters["false_img_num"],
        parameters["show_steps"]
    );
}
