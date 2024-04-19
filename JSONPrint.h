#ifndef JSONPRINT_H
#define JSONPRINT_H

#include "Print.h"

class JSONPrint : public Print{  
public:
    JSONPrint(){}
    void print(vector <vector<int>> Mist1) override;
};

#endif