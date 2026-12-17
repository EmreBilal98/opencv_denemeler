#include <iostream>
#include <opencv4/opencv2/highgui.hpp>
#include <opencv4/opencv2/imgproc.hpp>
using namespace std;

int main()
{
    //cv::Mat img = cv::imread("/home/bilal/Desktop/main_screen.png",cv::IMREAD_GRAYSCALE);//opencv ye img verdik
    cv::Mat img = cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");//opencv ye img verdik

    cv::Mat bilateralImg,gaussianImg,medianImg;

    cv::bilateralFilter(img,bilateralImg,15,95,45);
    cv::GaussianBlur(img,gaussianImg,cv::Size(15,15),0);
    cv::medianBlur(img,medianImg,15);


    cv::imshow("window",img);//img yi göstermesini istedik
    cv::imshow("bilateral",bilateralImg);//img yi göstermesini istedik
    cv::imshow("Gaussian",gaussianImg);
    cv::imshow("Median",medianImg);

    cv::waitKey(0);//göstereceği süreyi belirttik,0 ise herhangi bir tuşa basana kadar bekler.ms olarak alır




    return 0;
}
