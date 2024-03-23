#include "httplib.h"
#include <string>
int main() {
    httplib::Server svr;
    svr.Post("/post", [](const httplib::Request& req, httplib::Response& res) {
        std::string body = req.body;
        std::cout << "RECEIVED: " << body << '\n';
        res.set_content("Hello World!", "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
}