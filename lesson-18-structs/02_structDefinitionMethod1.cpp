#include <iostream>
using namespace std;


struct Point
{
    int x;
    int y;
};

struct Rectangle
{
    double width;
    double height;
};



int main()
{
    Point pt;

    pt.x = 5;
    pt.y = 10;

    Point pt2;

    pt2.x = 50;
    pt2.y = 70;

    Rectangle rec;

    rec.height = 31;
    rec.width = 18;

    cout << "pt  x :" << pt.x << "  pt  y :" << pt.y << endl;
    cout << "pt2 x :" << pt2.x << " pt2 y :" << pt2.y << endl;
    cout << "rec height :" << rec.height << "rec width :" << rec.width << endl;

    return 0;
}

// ============================================================================
// KODUN ACIKLAMASI
// ============================================================================
//
// SATIR: #include <iostream>
//   Preprocessor, derlemeden once iostream baslik dosyasini buraya yapistirir.
//   cout ve endl buradan gelir.
//
// SATIR: using namespace std;
//   std isim alanindaki her seyi std:: yazmadan kullandirir (cout yerine
//   std::cout). Kucuk orneklerde rahat; buyuk projelerde ve header
//   dosyalarinda isim cakismasina yol actigi icin kacinilir.
//
// SATIR: struct Point
//   "Point" adinda yeni bir TIP tanimlanir. Bu bir kaliptir; bu satirlar
//   bellek ayirmaz, sadece derleyiciye Point'in neyden olustugunu anlatir.
//
// SATIR: {
//   Uye (member) listesinin baslangici.
//
// SATIR: int x;
//   Point'in ilk uyesi. Her Point nesnesinin kendine ait bir x'i olur.
//
// SATIR: int y;
//   Ikinci uye. Bellekte x'in hemen ardindan durur:
//   2 x 4 bayt = sizeof(Point) tipik olarak 8 bayt.
//
// SATIR: };
//   Tanimin sonu. ';' zorunludur: C mirasi geregi '}' ile ';' arasina
//   degisken adi yazilabildigi icin derleyici tanimin bittigini ';' ile anlar.
//
// SATIR: struct Rectangle
//   Ikinci bagimsiz tip. Point ile hicbir iliskisi yoktur.
//
// SATIR: {
//   Rectangle uyelerinin baslangici.
//
// SATIR: double width;
//   Genislik; ondalikli deger tutabilmesi icin double (8 bayt).
//
// SATIR: double height;
//   Yukseklik. sizeof(Rectangle) tipik olarak 2 x 8 = 16 bayt.
//
// SATIR: };
//   Rectangle taniminin sonu, yine ';' zorunlu.
//
// SATIR: int main()
//   Programin giris noktasi. Isletim sistemi calistirmaya buradan baslar.
//
// SATIR: {
//   main govdesinin baslangici.
//
// SATIR: Point pt;
//   Point tipinde pt nesnesi olusturulur; stack'te 8 bayt ayrilir.
//   C++'ta C'deki gibi "struct Point pt;" yazmaya gerek yoktur.
//   Ilk deger verilmedigi icin x ve y su an COP (belirsiz) deger tasir;
//   atama yapilmadan okunmasi undefined behavior olurdu.
//
// SATIR: pt.x = 5;
//   Nokta (.) operatoru: "pt nesnesinin x uyesi". Derleyici bunu
//   pt'nin adresi + x'in ofseti (0) olarak cozer, calisma aninda arama yok.
//
// SATIR: pt.y = 10;
//   pt'nin y uyesine 10 yazilir (ofset 4).
//
// SATIR: Point pt2;
//   Ayni kaliptan IKINCI, tamamen bagimsiz nesne. Kendi x ve y'si vardir;
//   pt ile bellek paylasmaz.
//
// SATIR: pt2.x = 50;
//   Yalnizca pt2'nin x'i degisir; pt.x hala 5.
//
// SATIR: pt2.y = 70;
//   pt2'nin y uyesine 70 yazilir.
//
// SATIR: Rectangle rec;
//   Rectangle tipinde rec nesnesi; stack'te 16 bayt. Uyeleri henuz belirsiz.
//
// SATIR: rec.height = 31;
//   int literal 31, double uyeye atanirken otomatik olarak 31.0'a cevrilir
//   (int -> double kayipsiz donusum, uyari yok).
//
// SATIR: rec.width = 18;
//   Ayni sekilde 18 -> 18.0. Atama sirasi uyelerin tanim sirasina bagli
//   degildir; nokta ile isimle eristigin icin istedigin sirada yazabilirsin.
//
// SATIR: cout << "pt  x :" << pt.x << "  pt  y :" << pt.y << endl;
//   Uyeler normal degisken gibi cout'a verilir. Cikti:
//   pt  x :5  pt  y :10
//   endl satir sonu ekler ve buffer'i bosaltir (flush).
//
// SATIR: cout << "pt2 x :" << pt2.x << " pt2 y :" << pt2.y << endl;
//   pt2'nin uyeleri yazilir: pt2 x :50 pt2 y :70
//   pt'den farkli degerler, iki nesnenin bagimsiz oldugunun kaniti.
//
// SATIR: cout << "rec height :" << rec.height << "rec width :" << rec.width << endl;
//   double uyeler yazilir. cout, ondalik kismi sifir olan double'i "31"
//   seklinde gosterir (31.0 degil). Cikti:
//   rec height :31rec width :18
//
// SATIR: return 0;
//   main'den isletim sistemine 0 (basarili) doner.
//
// SATIR: }
//   main'in sonu; pt, pt2 ve rec burada omurlerini tamamlar, stack alani
//   serbest kalir.
//
// COMPILE: g++ -std=c++17 -Wall -Wextra point.cpp -o program
