#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;

cv::Mat img;
int i=0;
cv::Point sPoint;

//
void func(int event,int x,int y,int flags,void * userdata ){

    if(event == cv::EVENT_MOUSEMOVE){//mmouse konumu değiştiyse
        cout<<"Blue:"<<(int)img.at<cv::Vec3b>(y,x)[0]<<"\tGreen:"<<(int)img.at<cv::Vec3b>(y,x)[1]<<"\tRed:"<<(int)img.at<cv::Vec3b>(y,x)[2]<<endl;
    }

    if(event == cv::EVENT_LBUTTONDOWN){//sol kliğe tıklandıysa
        cout<<"L button clicked"<<endl;
        i++;
        if(i == 1){
            sPoint.x=x;
            sPoint.y=y;
            cout<<"once"<<endl;
        }
        else if(i==2){
            i=0;
            cv::line(img,sPoint,cv::Point(x,y),cv::Scalar(0,0,240),5,8,0);
            imshow("MauseEvent", img);//değişikliik olduğunda tekrar imshow yapmak önemli!!!
            cout<<"twice"<<endl;
        }

    }

}

int main()
{
    img= cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");

    cv::namedWindow("MauseEvent");

    cv::setMouseCallback("MauseEvent",func,NULL);

    cv::imshow("MauseEvent",img);

    cv::waitKey(0);
    cv::destroyWindow("MauseEvent");

}
