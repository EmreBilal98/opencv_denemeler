#include<iostream>
#include<opencv2/core/core.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc/imgproc.hpp>

using namespace std;
using namespace cv;


int main()
{
    Mat orgimg, dst, cdst;                  // orijinal, kenar resmi, renkli çizim resmi
    orgimg = imread("myImages/line_image.jpg");   // yol, çalışma dizinine göre aranır

    // HoughLines'tan önce Canny ile kenar tespiti yapılır.
    // 50: alt eşik, 100: üst eşik, 3: Sobel kernel boyutu
    Canny(orgimg, dst, 50, 100, 3);

    // Tek kanallı kenar resmini 3 kanala çevirir (renk eklemez).
    // Amaç üzerine kırmızı çizgi çizebilmek.
    cvtColor(dst, cdst, COLOR_GRAY2BGR);

    vector<Vec2f> lines;                    // her eleman bir doğru: (rho, theta)

    // dst: tek kanallı kenar resmi (giriş)
    // lines: bulunan doğrular (çıkış)
    // 1: rho hassasiyeti (piksel)
    // CV_PI / 180: theta hassasiyeti (1 derece, tarama 0-180 derece)
    // 300: doğrunun kabul edilmesi için oy sayısı 300'den büyük olmalı
    HoughLines(dst, lines, 1, CV_PI / 180, 300);

    for (size_t i = 0; i< lines.size(); i++)
    {
        // rho: (0,0)'dan doğruya dik uzaklık
        // theta: bu dikmenin x ekseniyle açısı (radyan)
        float rho = lines[i][0], theta = lines[i][1];
        Point pt1, pt2;                             // çizginin iki ucu
        double a = cos(theta), b = sin(theta);
        double x0 = a * rho, y0 = b * rho;          // dikmenin doğruya değdiği nokta

        // (-b, a): doğrunun yön vektörü (uzunluğu 1)
        // (x0, y0)'dan iki zıt yöne 1000'er piksel gidilir
        pt1.x = cvRound(x0 + 1000 * (-b));
        pt1.y = cvRound(y0 + 1000 * (a));
        pt2.x = cvRound(x0 - 1000 * (-b));
        pt2.y = cvRound(y0 - 1000 * (a));

        // pt1'den pt2'ye kırmızı (BGR: 0,0,255), 3 piksel kalınlığında çizgi
        line(cdst, pt1, pt2, Scalar(0, 0, 255), 3);
    }

    imshow("orginal image", orgimg);
    imshow("color image", cdst);

    waitKey(0);                             // bir tuşa basılana kadar bekle
    return 0;
}
