#include <opencv2/highgui/highgui.hpp>
#include<opencv2/core/core.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace  std;

int main(){

    cv::Mat img = cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");

    if (img.empty()) {
        cout << "resim bulunamadi" << endl;
        return -1;
    }

    int img_column = img.cols; //column sayısı
    int img_row    = img.rows; // row sayısı
    cout << "Satir:" << img_row << endl << "Sutun:" << img_column << endl;

    cv::Mat small, large;


    //resimi yarıya küçültür
    cv::resize(img,small,cv::Size(img_column/2,img_row/2));

    //resimi 2 katına büyütür
    cv::resize(img,large,cv::Size(img_column*2,img_row*2));

    cv::namedWindow("fixed",cv::WINDOW_AUTOSIZE);
    cv::namedWindow("small",cv::WINDOW_AUTOSIZE);
    cv::namedWindow("large",cv::WINDOW_AUTOSIZE);
    cv::imshow("fixed",img);
    cv::imshow("small",small);
    cv::imshow("large",large);
    cv::waitKey(0);
    cv::destroyAllWindows();





}
