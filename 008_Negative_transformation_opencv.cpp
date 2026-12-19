#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;


int main()
{
    cv::Mat orgimg, negimg;
    orgimg = cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");

    // orgimg matrisinin tum degerleri bitwise logic not islevi ile negative matris elde edilir
    cv::bitwise_not(orgimg, negimg);

    cout<<"org image pixel:"<<orgimg.col(22).row(14)<<endl;//[43,32,5]
    cout<<"negative filtered image pixel:"<<negimg.col(22).row(14)<<endl;//[212,223,250]
    //burada img nin 22,14 deki [B,G,R] si veriliyor.Gözlemleniyorki bu filtre yeni noktada değerin 255 e tümleyenini o noktaya yazıyor

    /*
     *Benzer şekilde doğrudan pikseli  bir değere atıpda okuyabiliriz
     *
     * cv::Vec3b piksel = orgimg.at<cv::Vec3b>(14, 22);   // (satır, sütun) = (y, x)

        cout << "B: " << (int)piksel[0] << endl;
        cout << "G: " << (int)piksel[1] << endl;
        cout << "R: " << (int)piksel[2] << endl;
    */
    cv::imshow("original image", orgimg);
    cv::imshow("negative image", negimg);
    cv::waitKey(0);
    return 0;
}
