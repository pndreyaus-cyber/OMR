#include <string>
#include <cmath>
#include <fstream>
#include <sstream>
#include <map>
#include "opencv2/opencv.hpp"
#include "table.h"
#include "app.h"
#include "recogniser.h"
#include "sender.h"

const int MIN_VAL = 10;

Mat recogniseStickersByThreshold(Mat& image) { // Обрезает таблицу по контурам
    Mat image_hsv; 
    std::vector< std::vector<Point> > contours;
    cvtColor(image, image_hsv, COLOR_BGR2HSV ); // Преобразуем в hsv
    Mat tmp_img(image.size(),CV_8U);
    Mat mask1, mask2; 
    // Выделение подходящих по цвету областей. Цвет задается константой :) 
    inRange(image_hsv, Scalar(0, 0, 0), 
    Scalar(60, 255, 130), mask1); // 
    inRange(image_hsv, Scalar(50, 0, 0), Scalar(150, 255, 255), mask2);
    tmp_img = mask1 | mask2;
    // "Замазать" огрехи в при выделении по цвету 
    dilate(tmp_img,tmp_img,Mat(),Point(-1,-1), 1); 
    erode(tmp_img,tmp_img,Mat(),Point(-1,-1), 1);
    //Выделение непрерывных областей 
    findContours(tmp_img,contours, RETR_EXTERNAL, CHAIN_APPROX_NONE); 
    for (uint i = 0; i<contours.size(); i++) { 
        Mat sticker; 
        //Для каждой области определяем ограничивающий прямоугольник 
        Rect rect = boundingRect(contours[i]); 
        image(rect).copyTo(sticker); 
        if(sticker.size().width < MIN_VAL || sticker.size().height < MIN_VAL){
            continue;
        }
        return sticker;
    } 
} 

void App::run(Recogniser* recogniser, Sender* sender, int OP, int img_num){
    Mat edges;
    namedWindow("edges",1);

    Mat frame = imread("../img/img" + std::to_string(img_num) + ".jpg");
    resize(frame, frame, Size(), 0.15, 0.15, INTER_LINEAR);
    
    Mat cropped_img = recogniseStickersByThreshold(frame);
    Mat cropped_contours, gray_cropped_img;
    cvtColor(cropped_img, gray_cropped_img, COLOR_BGR2GRAY);
    double thresh = OP; // 300 -

    std::cout << "OP " << thresh << '\n';
    std::cout << "gray_cropped_img\n";
    imshow("edges", gray_cropped_img);
    waitKey(0);
    std::cout << "ended gray_cropped_img\n"; 
    Canny(gray_cropped_img, cropped_contours, thresh, 2 *thresh, 5);

    int dilationSize = 2; // Change this to adjust the thickness
    Mat element = getStructuringElement(MORPH_RECT, Size(2*dilationSize + 1, 2*dilationSize+1));
    dilate(cropped_contours, cropped_contours, Mat(), Point(-1, -1), 2, 1, 1);

    std::cout << "contours show\n";
    imshow("edges", cropped_contours);
    waitKey(0);
    std::cout << "end contours\n";

    std::vector<Vec4i> lines; // Создать вектор для хранения линий
    // Выполнить преобразование хафа
    HoughLinesP(cropped_contours, lines, 1, CV_PI/180, 50, 50, 30);
    
    std::cout << "Lines size " << lines.size() << '\n';
    // Нарисовать линии
    for (size_t i=0; i<lines.size(); i++) {
        Vec4i l = lines[i];
        line(cropped_img, Point(l[0], l[1]), Point(l[2], l[3]), Scalar(255, 0, 0), 3, LINE_AA);
    }
    std::cout << "lines showing\n";
    imshow("edges", cropped_img);
    waitKey(0);
    std::cout << "lines done\n";
    sender->send(lines);


    Table t = recogniser->recognise(&frame);
    std::cout << "Table " << t.rows << ' ' << t.cols << '\n';
}

