#ifndef NORMAL_PRINT_H
#define NORMAL_PRINT_H

#include "Print.h"

class NormalPrint : public Print{  
public:
    NormalPrint(){}
    void print(vector <vector<int>> Mist1) override;
};

#endif