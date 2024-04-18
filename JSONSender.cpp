// rapidjson/example/simpledom/simpledom.cpp`
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "opencv2/opencv.hpp"
#include "JSONSender.h"
#include "httplib.h"
#include <iostream>
#include <sstream>

using namespace rapidjson;
using namespace cv;
using namespace httplib;

void JSONSender::send(std::vector<Vec4i>& lines){
    StringBuffer s;
    Writer<StringBuffer> writer(s);
    writer.StartObject();
    writer.Key("lines");
    writer.StartArray();
    for (unsigned i = 0; i < lines.size(); ++i){
        Vec4i& line = lines[i];
        writer.StartArray();
        for(unsigned j = 0; j < 4; ++j){
            writer.Uint(line[j]);
        }
        writer.EndArray();
    }
    writer.EndArray();
    writer.EndObject();

    std::cout << "SENDING: " << s.GetString() << std::endl;

    Client cli("localhost", 8080);
    auto res = cli.Post("/post", s.GetString(), "application/json");
    if (res && res->status == 200) {
        std::cout << "Response: " << res->body << std::endl;
    } else {
        std::cerr << "Request failed, error code: " << (res ? res->status : -1) << std::endl;
    }


}