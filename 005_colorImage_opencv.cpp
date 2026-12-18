#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace cv;

int main()
{
    // 3 kanalli BGR goruntu olustur.opencv tarihsel olarak BGR olarak desteklendiği için RGB değil
    cv::Mat createimg(450, 450, CV_8UC3, Scalar(255, 255, 0));		// height, width, 3 kanalli 8 bits color, Scalar(Blue, Green, Red)

    cv::namedWindow("create image");
    cv::imshow("create image",createimg);

    cv::waitKey(0);

    return 0;
}
