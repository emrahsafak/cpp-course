#include <iostream>
using namespace std;

struct Ogrenci {
    int ogrenciNo;
    string isim;
    double notOrtalama;
};


int main() {
    Ogrenci ogrenci1;
    // 1. Yöntem
    ogrenci1.ogrenciNo = 100;
    ogrenci1.isim = "Ahmet Yilmaz";
    ogrenci1.notOrtalama = 85.5;

    // 2. Yöntem
    Ogrenci ogrenci2 = { 102, "Ali Kaya", 90.2 };

    cout << "ogr1: " << ogrenci1.ogrenciNo << "  " << ogrenci1.isim << "  " << ogrenci1.notOrtalama << endl;
    cout << "ogr2: " << ogrenci2.ogrenciNo << "  " << ogrenci2.isim << "  " << ogrenci2.notOrtalama << endl;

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
//   std isim alanindaki isimleri std:: yazmadan kullandirir: cout, endl ve
//   string (aslinda std::string). Kucuk orneklerde rahat; buyuk projelerde
//   isim cakismasi riski yuzunden header dosyalarinda kacinilir.
//
// SATIR: struct Ogrenci {
//   "Ogrenci" adinda yeni bir TIP tanimlanir. Bu bir kaliptir, bellek
//   ayirmaz. '{' ile uye listesi baslar.
//
// SATIR: int ogrenciNo;
//   Ilk uye (member). Her Ogrenci nesnesinin kendine ait bir ogrenciNo'su olur.
//
// SATIR: string isim;
//   Ikinci uye. Bir struct'in uyesi baska bir tip olabilir; burada
//   std::string. Uyeler bellekte tanim siralariyla art arda durur
//   (aralarina padding girebilir).
//
// SATIR: double notOrtalama;
//   Ucuncu uye. Ondalikli deger icin double (8 bayt).
//
// SATIR: };
//   Tanimin sonu. ';' zorunlu: C mirasi geregi '}' ile ';' arasina degisken
//   adi yazilabildigi icin derleyici tanimin bittigini ';' ile anlar.
//
// SATIR: int main() {
//   Programin giris noktasi; isletim sistemi calistirmaya buradan baslar.
//
// SATIR: Ogrenci ogrenci1;
//   Ogrenci tipinde ogrenci1 nesnesi olusturulur; stack'te sizeof(Ogrenci)
//   kadar yer ayrilir. Ilk deger verilmedigi icin ogrenciNo ve notOrtalama
//   COP (belirsiz) deger tasir, okumak undefined behavior'dur. isim ise
//   std::string oldugu icin kendi constructor'u calisir ve bos ("") olur.
//
// SATIR: // 1. Yöntem
//   Yorum satiri, derleyici gormez. Asagida uyeleri tek tek atama yontemi var.
//
// SATIR: ogrenci1.ogrenciNo = 100;
//   Nokta (.) operatoru: "ogrenci1 nesnesinin ogrenciNo uyesi". Derleyici
//   bunu nesnenin adresi + uyenin sabit ofseti olarak cozer; calisma
//   aninda arama yoktur. Uyeye 100 yazilir.
//
// SATIR: ogrenci1.isim = "Ahmet Yilmaz";
//   string uyeye metin atanir. string'in atama operatoru metni kendi
//   icine kopyalar; ogrenci1 baska bir nesneyle veri paylasmaz.
//
// SATIR: ogrenci1.notOrtalama = 85.5;
//   double uyeye 85.5 yazilir. Bu satirdan sonra ogrenci1'in uc uyesi de
//   doludur; 1. yontemin dezavantaji: her uye icin ayri bir satir gerekir.
//
// SATIR: // 2. Yöntem
//   Yorum satiri. Asagida nesneyi olustururken sirayla doldurma yontemi var.
//
// SATIR: Ogrenci ogrenci2 = { 102, "Ali Kaya", 90.2 };
//   Nesne olusturulurken suslu parantezle ilk deger verilir (aggregate
//   initialization). Degerler uyelerin STRUCT ICINDE YAZILDIGI SIRAYA gore
//   eslesir: 102 -> ogrenciNo, "Ali Kaya" -> isim, 90.2 -> notOrtalama.
//   Isimle degil siraya baglidir; struct'ta uye sirasi degisirse bu satir
//   sessizce yanlis uyeye yazabilir. Eksik birakilan uyeler 0 / bos olur
//   (ornek: { 102 } -> isim "", notOrtalama 0.0). Uyeler hic belirsiz
//   kalmaz; 1. yontemin tersine nesne tek satirda tam dolu dogar.
//
// SATIR: cout << "ogr1: " << ogrenci1.ogrenciNo << "  " << ogrenci1.isim << "  " << ogrenci1.notOrtalama << endl;
//   Uyeler normal degisken gibi cout'a zincirlenir. Cikti:
//   ogr1: 100  Ahmet Yilmaz  85.5
//   "  " iki bosluk ekler; endl satir sonu ekler ve buffer'i bosaltir.
//
// SATIR: cout << "ogr2: " << ogrenci2.ogrenciNo << "  " << ogrenci2.isim << "  " << ogrenci2.notOrtalama << endl;
//   Ayni kalip ogrenci2 icin. Cikti:
//   ogr2: 102  Ali Kaya  90.2
//   Iki nesnenin farkli degerleri, bagimsiz bellek bloklari oldugunun kaniti.
//
// SATIR: return 0;
//   main'den isletim sistemine 0 (basarili) doner.
//
// SATIR: }
//   main'in sonu; ogrenci1 ve ogrenci2 burada omurlerini tamamlar, stack
//   alani serbest kalir.
//
// COMPILE: g++ -std=c++17 -Wall -Wextra definition.cpp -o program
