#include "httplib.h"
#include "rapidjson/document.h"
#include "rapidjson/error/en.h"
#include <string>

using namespace rapidjson;
int main() {
    httplib::Server svr;
    svr.Post("/post", [](const httplib::Request& req, httplib::Response& res) {
        std::string body = req.body;
        Document d;
        d.Parse(body.c_str());
        if (d.HasParseError()){
            std::cout << "Parse Error at offset " << d.GetErrorOffset()
            << ". "
            << GetParseError_En(d.GetParseError())
            << '\n';
        }else{
            std::cout << "RECEIVED: " << body << '\n';
            res.set_content("Response from server!", "text/plain");
        }
    });
    svr.listen("0.0.0.0", 8080);
}