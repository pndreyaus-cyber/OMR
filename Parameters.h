#ifndef PARAMETERS_H
#define PARAMETERS_H

#include <unordered_map>
#include <string>
extern std::unordered_map<std::string, int> parameters;
void loadParameters();
#endif