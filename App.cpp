#include <string>
#include <memory>
#include "App.h"
#include "Sender.h"
#include "Parameters.h"
#include "Print.h"

using namespace std;

//vector < vector<int> > Check(Table t1, Table t2);
void App::run(shared_ptr<Sender> sender){
    string trueImgName = "../true/img" + std::to_string(parameters["true_img_num"]) + ".jpg";
    sender->sendImage(trueImgName);
    string falseImgName = "../false/img"+ std::to_string(parameters["false_img_num"]) +".jpg";
    sender->sendImage(falseImgName);
    string res = sender->mistakes();
    cout << "Ошибки:\n" << res << '\n';
}
