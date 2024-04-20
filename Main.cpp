#include <vector>
#include <memory>
//#include <unordered_map>
#include "App.h"
#include "Sender.h"
#include "JSONSender.h"
#include "Parameters.h"
//std::unordered_map<std::string, int> parameters;


std::shared_ptr<Sender> senderFactory(){
    switch(parameters["sender"]){
        case 1:
            return std::make_shared<JSONSender>();
            break;
        default:
            return std::make_shared<JSONSender>();
    }
}

int main(int argc, char** argv) {
    loadParameters();    
    App app;
    std::shared_ptr<Sender> sender = senderFactory();
    app.run(sender);
}
