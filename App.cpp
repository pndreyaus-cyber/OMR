#include <string>
#include <cmath>
#include <memory>
#include "opencv2/opencv.hpp"
#include "Table.h"
#include "App.h"
#include "Recogniser.h"
#include "Sender.h"
#include "Parameters.h"

const int MIN_VAL = 10;

void App::run(std::shared_ptr<Recogniser> recogniser, std::shared_ptr<Sender> sender){
    cv::Mat frame1 = cv::imread("../true/img1.jpg");
    std::cout << "r1\n";
    Table t1 = recogniser->recognise(frame1);
    t1.print();
    std::cout << "r1\n";
    cv::Mat frame2 = cv::imread("../false/img5.jpg");
    std::cout << "r2\n";
    Table t2 = recogniser->recognise(frame2);
    t2.print();
    int mist=0;
    //std::cout << "Таблица размером " << t.getRowNum() << " на " << t.getColNum() << '\n';
    for(int r = 0; r < t1.getRowNum(); ++r){
        bool cor=1;
        for(int c = 0; c < t1.getColNum(); ++c){
            
            if (cor==1 && t1.get(r,c)!=t2.get(r,c)){
                std::cout << t1.get(r,c) << ' ' << t2.get(r,c) << ' ' << r << ' ' << c << '\n';
                cor=0;
                mist++;
            }
            else {
                if (cor==0) break;
            }
            
            //std::cout << t.get(r, c) << ' ';
        }
        //std::cout << '\n';
    }
    std::cout<<mist<<'\n';
    //cv::imshow("edges", frame);
    //cv::waitKey(0);
}
