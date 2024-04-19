#ifndef FAKE_PRINT_H
#define FAKE_PRINT_H

#include "Print.h"

class FakePrint : public Print{  
public:
    FakePrint(){}
    void print(vector <vector<int>> Mist1) override;
};

#endif