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
    cv::Mat frame = cv::imread("../img/img" + std::to_string(parameters["img_num"]) + ".jpg");
    Table t = recogniser->recognise(frame);
    std::cout << "Таблица размером " << t.getRowNum() << " на " << t.getColNum() << '\n';
    for(int r = 0; r < t.getRowNum(); ++r){
        for(int c = 0; c < t.getColNum(); ++c){
            std::cout << t.get(r, c) << ' ';
        }
        std::cout << '\n';
    }
}
