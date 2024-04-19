#include <string>
#include <cmath>
#include <memory>
#include "opencv2/opencv.hpp"
#include "Table.h"
#include "App.h"
#include "Recogniser.h"
#include "Sender.h"
#include "Parameters.h"
#include "Print.h"
const int MIN_VAL = 10;
vector < vector<int> > Check(Table t1, Table t2);
void App::run(std::shared_ptr<Recogniser> recogniser, std::shared_ptr<Sender> sender, std::shared_ptr<Print> print){
    cv::Mat frame1 = cv::imread("../true/img" + std::to_string(parameters["true_img_num"]) + ".jpg");
    std::cout << "r1\n";
    Table t1 = recogniser->recognise(frame1);
    t1.print();
    std::cout << "r1\n";
    cv::Mat frame2 = cv::imread("../false/img"+ std::to_string(parameters["false_img_num"]) +".jpg");
    std::cout << "r2\n";
    Table t2 = recogniser->recognise(frame2);
    t2.print();
    vector<vector<int>> Mist1 = Check(t1,t2);
    print->print(Mist1);
    
    
   
    
}
