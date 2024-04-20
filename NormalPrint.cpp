
#include "NormalPrint.h"
#include "Table.h"
#include <vector>
#include <iostream>
#include <sstream>
using namespace std;
string NormalPrint::print(vector <vector<int>> Mist1) {
    std::stringstream sout;
    for (int i=0;i<Mist1.size();i++){
        for (int j=0;j<Mist1[i].size();j++){
            sout<<Mist1[i][j]+1<<" ";
        }
        sout<<endl;
    }
    sout<<Mist1.size()<<endl;
    return sout.str();
}