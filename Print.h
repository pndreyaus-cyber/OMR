#ifndef PRINT_H
#define PRINT_H
#include <vector>

using namespace std;
class Print{
public:
    virtual ~Print(){}
    virtual void print(vector <vector<int>> Mist1) = 0;
};

#endif