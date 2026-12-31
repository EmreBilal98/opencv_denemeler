#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace  std;

//erosion piksel size ı verdiğin bölgedeki min değeri piksele atar
//erosion piksel size ı verdiğin bölgedeki max değeri piksele atar
//gürültü engellemek için kullanılır.erosion beyaz gürültü dilotion siyah gürült için
//genelde siyah beyaz resimlerde kullanılır ama renklilerde de çalışır.her kanal için  ayrı işler

int main(){

    cv::Mat orgimg,dste,dstd;

    orgimg=cv::imread("myImages/erosion_image.jpg");

    cv::erode(orgimg,dste,cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7,7)));//size artışı etkiyi artırır
    cv::dilate(orgimg, dstd, cv::getStructuringElement(cv::MORPH_RECT, cv::Size(10, 10))); //size artışı etkiyi artırır

    cv::imshow("original image", orgimg);
    cv::imshow("erode", dste);
    cv::imshow("dilote", dstd);
    cv::waitKey(0);

    return 0;


}
