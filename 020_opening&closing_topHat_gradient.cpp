#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace  std;

//erosion piksel size ı verdiğin bölgedeki min değeri piksele atar
//erosion piksel size ı verdiğin bölgedeki max değeri piksele atar
//gürültü engellemek için kullanılır.erosion beyaz gürültü dilotion siyah gürült için
//genelde siyah beyaz resimlerde kullanılır ama renklilerde de çalışır.her kanal için  ayrı işler

int main(){

    cv::Mat orgimg,element,openImg,closeImg,topHatImg,gradientImg,topSrc,gradSrc;

    orgimg=cv::imread("myImages/image.jpg");
    topSrc=cv::imread("myImages/tophat_image.jpg");
    gradSrc=cv::imread("myImages/tophat_image.jpg");

    element=cv::getStructuringElement(cv::MORPH_RECT,cv::Size(3,3));


    // OPENING (Açma): önce erosion, sonra dilation.
    // Küçük beyaz (açık) gürültüleri ve ince çıkıntıları siler,
    // büyük nesnelerin boyutunu kabaca korur.
    // iterations = 6: önce 6 kez erode, ardından 6 kez dilate uygulanır.
    cv::morphologyEx(orgimg,openImg,cv::MORPH_OPEN,element,cv::Point(-1,-1),6);

    // CLOSING (Kapama): önce dilation, sonra erosion.
    // Nesne içindeki küçük siyah (koyu) delikleri ve dar boşlukları kapatır.
    // iterations = 6: önce 6 kez dilate, ardından 6 kez erode uygulanır.
    cv::morphologyEx(orgimg,closeImg,cv::MORPH_CLOSE,element,cv::Point(-1,-1),6);


    // TOP-HAT: orijinal resim - opening sonucu.
    // Opening'in sildiği küçük/ince AÇIK renkli ayrıntıları ortaya çıkarır.
    // Düzensiz aydınlatılmış zeminde parlak detayları ayırmak için kullanışlıdır.
    // iterations = 5: opening için 5 erode + 5 dilate, sonra orijinalden çıkarılır.
    cv::morphologyEx(topSrc,topHatImg,cv::MORPH_TOPHAT,element,cv::Point(-1,-1),5);

    // GRADIENT: dilation sonucu - erosion sonucu.
    // Nesnelerin sınırlarını (kenar bandını) ortaya çıkarır.
    // iterations = 3: 3 kez dilate ve 3 kez erode edilmiş sonuçların farkı alınır.
    // iterations arttıkça kenar çizgileri kalınlaşır.
    cv::morphologyEx(gradSrc,gradientImg,cv::MORPH_GRADIENT,element,cv::Point(-1,-1),6);


    // iterations arttıkça etki güçlenir: daha büyük gürültüler silinir
    // veya daha büyük boşluklar kapanır. Fazlası ince detayları yok edebilir,
    // yakın nesneleri birleştirebilir.



    cv::imshow("original image", orgimg);
    cv::imshow("open", openImg);
    cv::imshow("close", closeImg);
    cv::imshow("tophat src", topSrc);
    cv::imshow("gradient src", gradSrc);
    cv::imshow("tophat", topHatImg);
    cv::imshow("gradient", gradientImg);
    cv::waitKey(0);

    return 0;


}
