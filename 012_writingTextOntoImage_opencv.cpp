#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;



int main()
{
    cv::Mat image(300,300,CV_8UC3,cv::Scalar(255,0,0));

    cv::putText(image,"Fenerbahce",cv::Point(100,100),cv::FONT_HERSHEY_COMPLEX,0.5,cv::Scalar(0, 255, 255),2,cv::LINE_8);

    cv::imshow("Image",image);
    cv::waitKey(0);
}
