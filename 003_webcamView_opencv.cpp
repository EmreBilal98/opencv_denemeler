#include <opencv2/highgui/highgui.hpp>
#include<opencv2/core/core.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace  std;

int main(){

    cv::VideoCapture cap(0); //0 indexinde kamera var

    if(!cap.open(0)){
        return 0;
    }

    cv::Mat frame;//görüntü matrisi oluşturuldu
    while(true)
    {

        cap >> frame;// kameradan bir kareyi frame e yazar.cap.read(frame) ile aynı işi yapar.
        if(cv::waitKey(30) == 27 || frame.empty()){// esc(27) ye basılırsa veya frame okunamazsa çıkar
            break;
        }

        imshow("webcam",frame);// frame i  "webcam" adlı pencerede gösterir
    }



}
