#include <vector>
#include <memory>
#include "App.h"
#include "Sender.h"
#include "JSONSender.h"
#include "Parameters.h"

std::shared_ptr<Sender> senderFactory(string sender){
    if(sender == "json"){
        return std::make_shared<JSONSender>();
    }else{
        return std::make_shared<JSONSender>();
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
    std::shared_ptr<Sender> sender = senderFactory(parameters["sender"]);
    app.run( 
        sender,
        parameters["true_img_num"],
        parameters["false_img_num"]
    );
}
