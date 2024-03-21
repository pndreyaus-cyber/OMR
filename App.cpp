#include "opencv2/opencv.hpp"
#include "table.h"
#include "app.h"
#include "recogniser.h"

void recogniseStickersByThreshold(Mat& image,std::vector<Mat> &stickers) {
    Mat image_hsv; 
    std::vector< std::vector<Point> > contours;
    cvtColor(image, image_hsv, COLOR_BGR2HSV ); // Преобразуем в hsv
    Mat tmp_img(image.size(),CV_8U); 
    // Выделение подходящих по цвету областей. Цвет задается константой :) 
    inRange(image_hsv, Scalar(0, 0, 0), 
    Scalar(180, 255, 120), tmp_img); 
    // "Замазать" огрехи в при выделении по цвету 
    imshow("edges", tmp_img);
    waitKey(0);
    dilate(tmp_img,tmp_img,Mat(),Point(-1,-1),3); 
    erode(tmp_img,tmp_img,Mat(),Point(-1,-1),1);
    imshow("edges", tmp_img);
    waitKey(0); 

    //Выделение непрерывных областей 
    findContours(tmp_img,contours, RETR_EXTERNAL, CHAIN_APPROX_NONE); 
    for (uint i = 0; i<contours.size(); i++) { 
        Mat sticker; 
        //Для каждой области определяем ограничивающий прямоугольник 
        Rect rect = boundingRect(contours[i]); 
        image(rect).copyTo(sticker); 
        stickers.push_back(sticker); //Добавить к массиву распознанных стикеров
    } 
} 

void App::run(Recogniser* recogniser){
    Mat edges;
    namedWindow("edges",1);
    Mat frame = imread("../img/img2.jpg");
    resize(frame, frame, Size(), 0.25, 0.25, INTER_LINEAR);
    std::vector<Mat> stickers;
    recogniseStickersByThreshold(frame, stickers);
    //cvtColor(frame, edges, COLOR_BGR2GRAY); //    
    //GaussianBlur(edges, edges, Size(7,7), 1.5, 1.5); // 
    //Canny(edges, edges, 0, 30, 3); //  
    imshow("edges", frame);
    waitKey(0);
    Table t = recogniser->recognise(&frame);
    std::cout << "Table " << t.rows << ' ' << t.cols << '\n';
}

