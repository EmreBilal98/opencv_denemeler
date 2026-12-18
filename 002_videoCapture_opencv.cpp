#include <iostream>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/core/core.hpp>
using namespace std;

int main()
{

    cv::VideoCapture vid("/home/bilal/bilal/openCV/workspace/opencv_tutorial_1/150626_14_highlihts.mp4");

    if(!vid.isOpened()){
        cout<<"video is not found";
        return -1;
    }

    double fps_value = vid.get(cv::CAP_PROP_FPS);//fps değeri
    cout<<"fps değeri:"<<fps_value<<endl;

    int delay = cvRound(1000.0 / fps_value);//cvRoundun önemi en yakına yuvarlaması yoksa 31.83 -> 31 olur ama biz 32 bekliyoruz.

    cv::namedWindow("Video",cv::WINDOW_AUTOSIZE);//pencere otomatik videoya göre ölçeklenir
    cv::Mat video;
    bool frame;

    while(true){


    frame=vid.read(video);




    if(frame == false  || cv::waitKey(delay)>=0){//video biterse veya herhangi bir tuşa basılırsa,waitkey()==27 esc ye denk gelir,delay burda video sahne geçiş süresini ayarlıyor
        cv::destroyWindow("Video");//pencereyi öldür
        break;
    }


    cv::imshow("Video",video);

    }




    return 0;
}
