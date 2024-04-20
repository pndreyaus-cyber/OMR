#ifndef PRINT_H
#define PRINT_H
#include <vector>
#include <string>

using namespace std;
class Print{
public:
    virtual ~Print(){}
    virtual string print(vector <vector<int>> Mist1) = 0;
};

#endif