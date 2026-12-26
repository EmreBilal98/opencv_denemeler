#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;

cv::Mat img,newImg,cutImg;
int i=0;
cv::Point sPoint,ePoint;
cv::Rect area;


//
void func(int event,int x,int y,int flags,void * userdata ){

    if(event == cv::EVENT_LBUTTONDOWN){

        sPoint.x=x;
        sPoint.y=y;
    }

    if(event == cv::EVENT_MOUSEMOVE && flags == cv::EVENT_FLAG_LBUTTON){

        ePoint.x=x;
        ePoint.y=y;

        cv::Mat rect=cv::Mat::zeros(img.size(), CV_8UC3);

        area.x=sPoint.x;
        area.y=sPoint.y;

        ePoint.x=x;
        ePoint.y=y;

        area.width=x-sPoint.x;
        area.height=y-sPoint.y;


        cv::rectangle(rect,area,cv::Scalar(0,0,240),1,8,0);
        newImg=img+rect;
        cv::imshow("MauseEvent",newImg);

    }

    if(event == cv::EVENT_LBUTTONUP){

        ePoint.x > img.cols ? ePoint.x=img.cols : (ePoint.x < 0 ? (ePoint.x = sPoint.x,ePoint.x=0) : true);
        ePoint.y > img.rows ? ePoint.y=img.rows : (ePoint.y < 0 ? (ePoint.y = sPoint.y,ePoint.y=0) : true );

        area.x=sPoint.x;
        area.y=sPoint.y;

        area.width=ePoint.x-sPoint.x;
        area.height=ePoint.y-sPoint.y;

        cutImg = img(area);
        cv::imshow("Cut",cutImg);


    }

}

int main()
{
    img= cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");

    cv::namedWindow("MauseEvent");

    cv::setMouseCallback("MauseEvent",func,NULL);

    cv::imshow("MauseEvent",img);

    cv::waitKey(0);
    cv::destroyAllWindows();

}
