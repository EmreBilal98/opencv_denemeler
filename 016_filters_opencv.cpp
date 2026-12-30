#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>
#include<iostream>

using namespace std;
using namespace cv;

Mat orgimg, mblurImg,gaussImg,dst;
int tracksharpen=1,trackval = 1;//median blur filtresine verilecek değeri tutacak


void track(int, void* )//trackbarın etkiyeceği fonksiyon
{


    if (trackval % 2 == 1)		// medianblura verilen değere göre merkez piksel çevresinde mesela 3 için 3*3 lük piksele bakılır.ve median değeri o piksel değeri olur
    {
        medianBlur(orgimg, mblurImg, trackval);//gürültü pikselleri yok etmek için kullanılır
        GaussianBlur(orgimg, gaussImg, Size(trackval, trackval), 0);	// input, output matrix, Filtre size, Standart S.(Gauss Dagilimindaki Sigma)
        /*Gaussian blur, her pikselin yeni değerini komşularının ağırlıklı ortalaması olarak hesaplar.
         Merkeze yakın pikseller daha çok, uzaktakiler daha az etki eder. Ağırlıklar çan eğrisi (Gauss dağılımı) şeklindedir.

        Gaussian merkeze en büyük ağırlığı verdiği için tek bir gürültü pikselini daha fazla korur.
        Bu yüzden tuz-biber gürültüsünde median daha iyidir. Gaussian ise sensör kaynaklı ince kumlanmayı yumuşatmada ve kenar tespiti (ör. Canny) öncesi hazırlıkta yaygın kullanılır.
        */

        imshow("Median Blur", mblurImg);			// median blur penceresi
        imshow("Gaussian Blur image", gaussImg);    //gaussian blur penceresi
    }
}

void trackSharpen(int, void* )//trackbarın etkiyeceği fonksiyon
{
    addWeighted(orgimg, tracksharpen / 7.0, dst, -0.5, 0, dst);	// Sharpen
    imshow("Sharpen filter", dst);
}

int main()
{
    orgimg = imread("/home/bilal/Desktop/sumela-manastiri.jpg");
    Mat blrimg,bltimg,holdimg,gryimg,laplaceimg;

    resize(orgimg, orgimg, Size(400, 600));			// hiz kazanmak icin yeniden boyutlandiralim

    GaussianBlur(orgimg, dst, Size(3, 3), 10);		// Gaussian Filter
    GaussianBlur(orgimg, holdimg, Size(3, 3), 1);		// Gaussian Filter


    cvtColor(holdimg,gryimg,COLOR_RGB2GRAY); //laplace filter için önce resim griye çevrilmeli

    // Filter Size -> Ayarlanarak, tespit edilen kenar kalinligi degistirilebilir
    Laplacian(gryimg, laplaceimg, CV_16S, 5);			// input, output matrix, 16 bites image, Filter Size

    convertScaleAbs(laplaceimg, laplaceimg);// uygulandiktan sonra ise  matrisin mutlak degeri alinmali, sebebi ise Laplace filtresinde negative degerlerin bulunmasidir



    namedWindow("Window", WINDOW_AUTOSIZE);
    blur(orgimg, blrimg, Size(7, 7));	// Size(9,9) -> blur filtresinin boyutu arttikca, orgimg daha fazla bulaniklasir

    bilateralFilter(orgimg, bltimg, 15, 100,100);// Bileteral Filter -> Kenar korumasi yaparak duzlestirir bu da gauss filter gore daha iyi duzlestirme yaptigini gosterir.Her komşunun ağırlığı şöyle hesaplanır:ağırlık = uzaklık ağırlığı × renk benzerliği ağırlığı
    /*155: komşuluk çapı (d). Büyüdükçe işlem belirgin şekilde yavaşlar.
    İlk 100 (sigmaColor): ne kadar farklı renklerin birbirine karışacağını belirler. Çok büyürse filtre Gaussian'a benzer.
    İkinci 100 (sigmaSpace): uzaktaki piksellerin ne kadar etkili olacağını belirler.
     */

    createTrackbar("MedianBlur", "Window", &trackval, 100, track);
    createTrackbar("Sharpen", "Window", &tracksharpen, 100, trackSharpen);		// trackbar for sharpen filter

    imshow("Window", orgimg);
    imshow("blur image", blrimg);
    imshow("bilateral filter image", bltimg);
    imshow("Laplacian Filter image", laplaceimg);

    waitKey(0);
    return 0;
}
