#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;

int main()
{
    cv::Mat mImg,orgimg= cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");

    cv::imshow("Src",orgimg);

    //split
    cv::Mat sChannels[3];

    cv::split(orgimg,sChannels);

    cv::imshow("channel 1",sChannels[0]);//B değerleinden tek kanal img oluşturuyor
    cv::imshow("channel 2",sChannels[1]);//G değerleinden tek kanal img oluşturuyor
    cv::imshow("channel 3",sChannels[2]);//R değerleinden tek kanal img oluşturuyor

    cv::Vec3b piksel = orgimg.at<cv::Vec3b>(24,13);


    cout<<"B value:"<<(int)piksel[0]<<"Channel 1 value:\t"<<(int)sChannels[0].at<uchar>(24,13)<<endl;
    cout<<"G value:"<<(int)piksel[1]<<"Channel 2 value:\t"<<(int)sChannels[1].at<uchar>(24,13)<<endl;
    cout<<"R value:"<<(int)piksel[2]<<"Channel 3 value:\t"<<(int)sChannels[2].at<uchar>(24,13)<<endl;


    //merge

    vector<cv::Mat> mVector;

    mVector.push_back(sChannels[0]);
    mVector.push_back(sChannels[1]);
    mVector.push_back(sChannels[2]);

    cv::merge(mVector,mImg);//channellar birleşti ve yinee orjinal görsel oluştu

    cv::imshow("merged image",mImg);

    cv::waitKey(0);



}
