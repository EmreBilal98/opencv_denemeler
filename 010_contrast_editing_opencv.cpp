#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;

int main()
{
    cv::Mat orgImg= cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");

    cv::Mat highImg,lowImg,bhighImg,blowImg;

    orgImg.convertTo(highImg,-1,2,0);//yüksek kontrast için alfa değeri 1 den büyük girilirr.Bu piksele  çarpan görevi görür
    orgImg.convertTo(lowImg,-1,0.2,0);//düşük kontrast için alfa değeri 0 1 arası girilirr.Bu piksele  çarpan görevi görür

    orgImg.convertTo(bhighImg,-1,1,100);//yüksek brightness için beta değeri yüksek bir değer girilir.Bu  deeğer pikselin değeri ile toplanır
    orgImg.convertTo(blowImg,-1,1,-100);//düşük brightness için beta değeri - değerli çok düşük bir değer girilir.Bu  değer pikselin değeri ile toplanır.

    //convertTo => (piksel_değeri*alpha)+beta

    cv::imshow("org img",orgImg);
    cv::imshow("high contrast image",highImg);
    cv::imshow("low contrast img",lowImg);

    cv::imshow("high brightness image",bhighImg);
    cv::imshow("low brightness img",blowImg);

    cv::waitKey(0);


}
