
#include "JSONPrint.h"
#include "Table.h"
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include <vector>
#include <iostream>
using namespace std;
using namespace rapidjson;

void JSONPrint::print(vector <vector<int>> Mist1) {
    StringBuffer s;
    Writer<StringBuffer> writer(s);
    writer.StartObject();
    writer.Key("mistakes");
    writer.StartArray();
    for(int i = 0; i < Mist1.size(); ++i){
        writer.StartArray();
        for(int j = 0; j < Mist1.size(); ++j){
            writer.Uint(Mist1[i][j]);
        }
        writer.EndArray();
    }
    writer.EndArray();
    writer.EndObject();

    std::cout << "Ошибки в формате JSON:\n";
    std::cout << s.GetString() << '\n';

}