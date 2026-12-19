#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;

int main(){

    cv::Mat img = cv::imread("/home/bilal/Desktop/sumela-manastiri.jpg");

    cv::Mat bnrImg,gryImg;

    cv::cvtColor(img,gryImg,cv::COLOR_BGR2GRAY);//bnr tek kanallı olduğu için önceliikle BGR resimi GRAY e çeviririz


    cv::threshold(gryImg,bnrImg,100,255,cv::THRESH_BINARY);//Threshold bir resimde eşik değere göre her gri değeri üst veya alt değere atar.yani siyah beyaz yapar.
    /*
     * gryImg: Giriş görüntüsü. Tek kanallı (gri) olmalıdır.
     * bnrImg: Sonucun yazılacağı çıkış görüntüsü.
     * 100: Eşik değeri. Pikselin bu sayıdan büyük olup olmadığına bakılır.
     * 255: Maksimum değer. Eşiği geçen piksellere verilecek değerdir.
     * cv::THRESH_BINARY: Eşikleme türü.
     *
     * THreshold türleri
     * THRESH_BINARY : piksel > eşik ise 255, değilse 0
     * THRESH_BINARY_INV :	Tersi: piksel > eşik ise 0, değilse 255
     * THRESH_TRUNC	: Eşiğin üstündeki pikseller eşik değerine sabitlenir, altındakiler aynen kalır
     * THRESH_TOZERO :	Eşiğin altındakiler 0 olur, üstündekiler aynen kalır
     * THRESH_OTSU : Eşiği sizin yerinize otomatik hesaplar (THRESH_BINARY | THRESH_OTSU şeklinde kullanılır)
    */


    cv::imshow("gray image",gryImg);
    cv::imshow("binary image",bnrImg);

    cv::waitKey(0);


}
