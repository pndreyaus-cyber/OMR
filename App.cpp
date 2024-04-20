#include <string>
#include <memory>
#include "App.h"
#include "Sender.h"
#include "Parameters.h"
#include "Print.h"
using namespace std;
const int MIN_VAL = 10;
//vector < vector<int> > Check(Table t1, Table t2);
void App::run(std::shared_ptr<Recogniser> recogniser, std::shared_ptr<Sender> sender, std::shared_ptr<Print> print, string true_img_num, string false_img_num){
    string trueImgName = "../true/img" + true_img_num + ".jpg";
    sender->sendImage(trueImgName);
    string falseImgName = "../false/img"+ false_img_num +".jpg";
    sender->sendImage(falseImgName);
    string res = sender->mistakes();
    cout << "Ошибки:\n" << res << '\n';
}
