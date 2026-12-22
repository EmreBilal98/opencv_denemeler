#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;

//kaynak image,başlangıç,bitiş,renk,kalınlık
void line(cv::Mat frame,cv::Point sPoint,cv::Point ePoint,cv::Scalar color,int thickness){

    for(int i=sPoint.x;i<ePoint.x;i++){
        for(int j=sPoint.y;j<ePoint.y+thickness;j++){
            frame.at<cv::Vec3b>(j,i)[0]=color[0];//(j,i) çünnkü satır ssütun olması  için
            frame.at<cv::Vec3b>(j,i)[1]=color[1];
            frame.at<cv::Vec3b>(j,i)[2]=color[2];
        }

    }
}

int main()
{
    cv::Mat image(500,500,CV_8UC3,cv::Scalar(100,150,50));

    line(image,cv::Point(300,50),cv::Point(400,50),cv::Scalar(0,0,255),3);

    //opencv kaynaklı line fonksiyonu.kaynak image,başlangıç,bitiş,renk,kalınlık,çizgi tipi,kayma
    cv::line(image,cv::Point(100,50),cv::Point(200,50),cv::Scalar(240,0,0),5,cv::LINE_AA,0);

    //opencv kaynaklı circle fonksiyonu.kaynak image,merkez,nokta,yarıçap,renk,kalınlık,çizgi tipi,kayma
    cv::circle(image,cv::Point(250,50),50,cv::Scalar(0,120,150),5,cv::LINE_AA,0);

    cv::imshow("Drawing",image);

    cv::waitKey(0);

}
