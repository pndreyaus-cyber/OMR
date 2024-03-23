#include <string>
#include <cmath>
#include "opencv2/opencv.hpp"
#include "table.h"
#include "app.h"
#include "recogniser.h"
#include "sender.h"


const int MIN_VAL = 10;

void recogniseStickersByThreshold(Mat& image,std::vector<Mat> &stickers) {
    Mat image_hsv; 
    std::vector< std::vector<Point> > contours;
    cvtColor(image, image_hsv, COLOR_BGR2HSV ); // Преобразуем в hsv
    Mat tmp_img(image.size(),CV_8U); 
    // Выделение подходящих по цвету областей. Цвет задается константой :) 
    inRange(image_hsv, Scalar(0, 0, 0), 
    Scalar(180, 255, 120), tmp_img); 
    // "Замазать" огрехи в при выделении по цвету 
#ifdef SHOW_IM
    imshow("edges", tmp_img);
    waitKey(0);
#endif
    dilate(tmp_img,tmp_img,Mat(),Point(-1,-1), 1); 
    erode(tmp_img,tmp_img,Mat(),Point(-1,-1), 1);
#ifdef SHOW_IM
    imshow("edges", tmp_img);
    waitKey(0); 
#endif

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
        stickers.push_back(sticker); //Добавить к массиву распознанных стикеров
    } 
} 

void App::run(Recogniser* recogniser, Sender* sender, int OP, int img_num){
    Mat edges;
    namedWindow("edges",1);

    Mat frame = imread("../img/img" + std::to_string(img_num) + ".jpg");
    resize(frame, frame, Size(), 0.25, 0.25, INTER_LINEAR);
    std::vector<Mat> stickers;
    recogniseStickersByThreshold(frame, stickers);
    //cvtColor(frame, edges, COLOR_BGR2GRAY); //    
    //GaussianBlur(edges, edges, Size(7,7), 1.5, 1.5); // 
    //Canny(edges, edges, 0, 30, 3); //  

    Mat cropped_img = stickers[0];
    Mat cropped_contours, gray_cropped_img;
    cvtColor(cropped_img, gray_cropped_img, COLOR_BGR2GRAY);
    double thresh = OP; // 300 - 
    Canny(gray_cropped_img, cropped_contours, 0.4 * thresh, thresh, 3);

    std::vector<Vec4i> lines; // Создать вектор для хранения линий
    // Выполнить преобразование хафа
    imshow("edges", cropped_contours);
    waitKey(0);
    HoughLinesP(cropped_contours, lines, 1, CV_PI/180, 200, 10, 250);
    std::cout << "LINESE " << lines.size() << '\n';
    // Нарисовать линии
    for (size_t i=0; i<lines.size(); i++) {
        Vec4i l = lines[i];
        line(cropped_img, Point(l[0], l[1]), Point(l[2], l[3]), Scalar(255, 0, 0), 3, LINE_AA);
    }
    imshow("edges", cropped_img);
    waitKey(0);
    sender->send(lines);


    Table t = recogniser->recognise(&frame);
    std::cout << "Table " << t.rows << ' ' << t.cols << '\n';
}

