#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;
using namespace cv;

// Canny Kenar Tespiti Filtresi -> Laplace Filtresinden farkli olarak Threshold degerlerine bagli sekilde kenarlara filtre uygular.

Mat orgimg,gryimg;
int a=0;
int trackValue=0;

void track(int,void *){

    Mat cannyImgHeight(gryimg.rows,gryimg.cols,CV_8UC1,Scalar(0));
    Mat cannyImgWidth(gryimg.rows,gryimg.cols,CV_8UC1,Scalar(0));

    for(int i=0;i<gryimg.rows;i++){

        for(int j=0;j<gryimg.cols;j++){

            a=gryimg.at<uchar>(i,j)-gryimg.at<uchar>(i+1,j);

            cannyImgWidth.at<uchar>(i,j)=(abs(a)>trackValue)?255:0;

        }

    }

    for(int i=0;i<gryimg.rows;i++){

        for(int j=0;j<gryimg.cols;j++){

            a=gryimg.at<uchar>(i,j)-gryimg.at<uchar>(i,j+1);

            cannyImgHeight.at<uchar>(i,j)=(abs(a)>trackValue)?255:0;

        }

    }

    imshow("height",cannyImgHeight);
    imshow("width",cannyImgWidth);
    imshow("Canny Filter image", cannyImgHeight + cannyImgWidth);	// kolon ve satir kenar matrislerini birlestir

}

int main()
{
    Mat  openCVnew;
    orgimg = imread("myImages/opening_image.jpg");

    imshow("original image", orgimg);

    cvtColor(orgimg, gryimg, COLOR_BGR2GRAY);

    namedWindow("Trackbar", WINDOW_AUTOSIZE);
    createTrackbar("Threshold", "Trackbar", &trackValue, 100, track);

    Canny(gryimg, openCVnew, 50, 150);	// input, output image, first threshold value , second threshold value

    imshow("opencv func canny filter image", openCVnew);


    waitKey(0);
    return 0;
}
