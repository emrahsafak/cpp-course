#include <iostream>
using namespace std;

int main()
{
    int x = 7;
    int *p = &x;
    int y = *p + 8;
    int *z = &y;
    int w = *z + 5;
    cout << w;
}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
// Soru: "Asagidaki programin ciktisi ne olur?"  Cevap: 20
// Adresler okunabilsin diye secildi (x 1000, y 1004 ...). Gercek adresler
// hex'tir ve her calistirmada degisir; ayrica derleyici degiskenleri
// yazilma sirasiyla yan yana dizmek zorunda degildir. Cevap adreslere
// bagli degildir, sadece "hangi kutu hangisini gosteriyor" iliskisine.
//
// SATIR: #include <iostream>
//   cout'u iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout kullanmayi saglar.
//
// SATIR: int main()
//   Programin giris noktasi. return yazilmamis; main'e ozel olarak
//   derleyici sona otomatik return 0 ekler.
//
// SATIR: int x = 7;
//   4 baytlik bir int kutusu, icinde 7.
//       x  | adres 1000 | 7
//
// SATIR: int *p = &x;
//   p, int* tipinde bir pointer. &x = x'in adresi = 1000; p'nin icine
//   1000 yazilir. p'nin kendisi de ayri bir kutudur (x64'te 8 bayt).
//       p  | adres 2000 | 1000   -> x'i gosterir
//
// SATIR: int y = *p + 8;
//   Sag taraf once hesaplanir. * isareti + dan once islenir:
//   *p + 8 = (*p) + 8. *p = "p'deki adrese (1000) git, oku" = 7.
//   7 + 8 = 15. y adinda YENI bir kutu acilir, icine 15 yazilir.
//       y  | adres 1004 | 15
//   x'e dokunulmadi; *p burada sadece OKUMA icin kullanildi. y, x'e bagli
//   degil: hesaplanan sonucun kopyasini tutar. Sonradan x degisse y
//   degismez.
//
// SATIR: int *z = &y;
//   z ikinci bir pointer. &y = 1004; z'nin icine 1004 yazilir.
//       z  | adres 2008 | 1004   -> y'yi gosterir
//   TUZAK: z'nin degeri 15 DEGILDIR. z bir adres tutar (1004).
//   15 olan sey *z'dir. Kural: z  -> adres,  *z -> o adresteki deger.
//
// SATIR: int w = *z + 5;
//   *z + 5 = (*z) + 5. *z = "1004'e git, oku" = 15. 15 + 5 = 20.
//       w  | adres 1008 | 20
//   Zincir: w, y uzerinden hesaplandi; y de x uzerinden. Ama her adimda
//   pointer sadece OKUMA icin kullanildi, hicbir kutunun degeri sonradan
//   degismedi.
//
// SATIR: cout << w;
//   w'nin degerini basar: 20.
//
// SON BELLEK DURUMU:
//   x  | 1000 | 7
//   y  | 1004 | 15
//   w  | 1008 | 20
//   p  | 2000 | 1000   (x'in adresi)
//   z  | 2008 | 1004   (y'nin adresi)
//
//   p  = 1000      *p = 7
//   z  = 1004      *z = 15
//
// BEKLENEN CIKTI:
//   20
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra pointerquiz.cpp -o program
