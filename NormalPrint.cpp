
#include "NormalPrint.h"
#include "Table.h"
#include <vector>
#include <iostream>
using namespace std;
void NormalPrint::print(vector <vector<int>> Mist1) {
    for (int i=0;i<Mist1.size();i++){
        for (int j=0;j<Mist1[i].size();j++){
            cout<<Mist1[i][j]+1<<" ";
        }
        cout<<endl;
    }
    cout<<Mist1.size()<<endl;
}