#include "Parameters.h"
#include <fstream>
#include <string>

std::unordered_map<std::string, int> parameters;

void loadParameters(){
    std::ifstream file("../ParameterValues.txt");
    std::string line, parameterName;
    int parameterValue;
    while(std::getline(file, line)){
        std::size_t spacePos = line.find(' ');
        parameterName = line.substr(0, spacePos);
        parameterValue = std::stoi(line.substr(spacePos + 1));
        parameters[parameterName] = parameterValue;
    }
}