#include <string>
#include <memory>
#include "App.h"
#include "Sender.h"
#include "Parameters.h"
#include "Print.h"
using namespace std;
const int MIN_VAL = 10;
//vector < vector<int> > Check(Table t1, Table t2);
void App::run(std::shared_ptr<Sender> sender, string true_img_num, string false_img_num){
    string trueImgName = "../true/img" + true_img_num + ".jpg";
    sender->sendTrueImage(trueImgName);
    string falseImgName = "../false/img"+ false_img_num +".jpg";
    string res = sender->mistakes(falseImgName);
    cout << "Ошибки:\n" << res << '\n';
}
