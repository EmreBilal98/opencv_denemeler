#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;


int main()
{
    cv::Mat orgimg = cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");
    cv::Mat grayimg,convertedimg;			// formatlar arası geçiş için

    cv::cvtColor(orgimg, grayimg, cv::COLOR_BGR2GRAY);	// BGR to Gray transformation
    cv::cvtColor(grayimg, convertedimg, cv::COLOR_GRAY2BGR);	// BGR to Gray transformation.BU geçiş gerçekleşmez çünkü gray 11 kanallı bgr 3 kanallı olduğu için rengin gerçek kodu kalıcı olarak kaybolmuştur
    imshow("BGR to Gray ", grayimg);
    imshow("Gray oo BGR ", convertedimg);

    cv::waitKey(0);




    return 0;
}
