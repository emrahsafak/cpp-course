#include <iostream>
#include <string>
using namespace std;

struct Ogrenci {
    int ogrenciNo;
    string isim;
    double notOrtalama;
};



void ogrenciDurumYazdir(Ogrenci &ogr) {
    ogr.ogrenciNo = 190;
    if (ogr.notOrtalama < 50) {
        cout << ogr.isim << " sinifta kaldi!\n";
    }
    else {
        cout << ogr.isim << " sinifi gecti, tebrikler!\n";
    }
}



int main() {
    Ogrenci ogrenciler[3];
    /*
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". ogrencinin no: ";
        cin >> ogrenciler[i].ogrenciNo;
        cin.ignore(); // Yeni satır karakterini temizlemek için

        cout << i + 1 << ". ogrencinin isim: ";
        getline(cin, ogrenciler[i].isim);

        cout << i + 1 << ". ogrencinin not Ortalamasi: ";
        cin >> ogrenciler[i].notOrtalama;
    }


    cout << "\n* * Ogrenci Listesi * *\n";
    for (int i = 0; i < 3; i++) {
        cout << ogrenciler[i].ogrenciNo << "  " << ogrenciler[i].isim << "  " <<
                ogrenciler[i].notOrtalama << endl;
    }*/
    Ogrenci ogrenci1 = { 101, "Ali Kaya", 58.5 };
    ogrenciDurumYazdir(ogrenci1);
    cout << "ogrenci isim: " << ogrenci1.isim << "  ogrenci no: " << ogrenci1.ogrenciNo;

    return 0;
}

// ============================================================================
// KODUN ACIKLAMASI
// ============================================================================
//
// ONCE BUYUK RESIM: FONKSIYONA STRUCT GONDERMEK = KOPYA MI, KENDISI MI?
//   Bir fonksiyona struct gonderirken iki yol vardir ve fark tek karakter: &
//
//   KOPYA ILE (by value):   void f(Ogrenci ogr)
//     Cagri aninda gonderilen nesnenin TUM uyeleri yeni bir nesneye
//     kopyalanir. Fonksiyon bu kopya ustunde calisir; fonksiyon bitince
//     kopya yok edilir. Orijinal nesne asla degismez.
//     Maliyet: her cagrida uyelerin hepsi kopyalanir. Uye sayisi 3 degil
//     100 ise ve fonksiyon dongu icinde surekli cagriliyorsa (ornegin
//     surekli gelen sensor verisi), her turda kopyala-sil tekrarlanir.
//     string uyesi varsa kopya, metnin kendi bellegini de kopyalar.
//
//   REFERANS ILE (by reference):   void f(Ogrenci &ogr)
//     Kopya YAPILMAZ. ogr, cagiran tarafin nesnesinin ikinci ADIDIR
//     (takma ad / alias). ogr uzerinde yapilan her islem dogrudan
//     orijinal nesneye yapilmis olur. Derleyici bunu tipik olarak gizli
//     bir adres tasiyarak gerceklestirir, ama dil acisindan onemli olan
//     sudur: ayni nesne, iki isim.
//
//   Bu dosyadaki ogr.ogrenciNo = 190; satiri farki gosterir:
//     "Ogrenci ogr" yazilsaydi 190 kopyaya yazilirdi, main'de ogrenciNo
//     101 olarak kalirdi (bu davranis denenmistir).
//     "Ogrenci &ogr" ile 190 orijinale yazilir, main'de 190 gorunur.
//   Bu paralel C#'ta ref parametresine benzer: ref olmadan struct kopya
//   gider, ref ile orijinali degistirirsin.
//
// SATIR: #include <iostream>
//   Preprocessor, derlemeden once iostream baslik dosyasini buraya yapistirir.
//   cout buradan gelir.
//
// SATIR: #include <string>
//   std::string tipini getirir; struct'in isim uyesi bunu kullanir.
//
// SATIR: using namespace std;
//   std isim alanindaki isimleri std:: yazmadan kullandirir (cout, string).
//   Buyuk projelerde ve header dosyalarinda isim cakismasi riski yuzunden
//   kacinilir.
//
// SATIR: struct Ogrenci {
//   "Ogrenci" adinda yeni bir TIP tanimlanir. Kalip oldugu icin bellek
//   ayirmaz. Fonksiyon parametresi olarak da kullanilabilmesi icin tanim,
//   fonksiyondan ONCE yazilmak zorundadir: derleyici yukaridan asagi
//   okur, tanimadigi tipi parametrede kullanamaz.
//
// SATIR: int ogrenciNo;
//   Ilk uye: ogrenci numarasi.
//
// SATIR: string isim;
//   Ikinci uye: isim, std::string.
//
// SATIR: double notOrtalama;
//   Ucuncu uye: ondalikli not ortalamasi.
//
// SATIR: };
//   Tanimin sonu. ';' zorunlu: C mirasi geregi '}' ile ';' arasina
//   degisken adi yazilabildigi icin derleyici tanimin bittigini ';' ile
//   anlar.
//
// SATIR: void ogrenciDurumYazdir(Ogrenci &ogr) {
//   Fonksiyon basligi (signature), parca parca:
//   void: deger dondurmez; isi ekrana yazmaktir.
//   ogrenciDurumYazdir: fonksiyonun adi.
//   Ogrenci &ogr: parametre. Tip Ogrenci, adi ogr, ve '&' onu REFERANS
//   yapar: cagirirken verilen nesne kopyalanmaz, ogr o nesnenin ikinci
//   adi olur. '&' tipin yanina da yazilabilir (Ogrenci& ogr), anlam ayni.
//   Fonksiyon main'den ONCE tanimlanmistir; main bu fonksiyonu cagiracagi
//   icin derleyici onu daha once gormus olmalidir.
//
// SATIR: ogr.ogrenciNo = 190;
//   ogr referans oldugu icin bu yazma, cagiran tarafin nesnesine gider.
//   Fonksiyon bitince main'deki ogrenci1.ogrenciNo artik 190'dir. Bu
//   satir, referansin "orijinal uzerinde calisir" ozelligini gostermek
//   icin oradadir. Parametre kopya olsaydi (& olmasaydi) yalnizca kopya
//   degisir, orijinal 101 kalirdi.
//
// SATIR: if (ogr.notOrtalama < 50) {
//   Nokta operatoru ile uyeye erisim: ogr'nin notOrtalama uyesi, yani
//   referans uzerinden orijinal nesnenin notu. 50'den kucukse blok
//   calisir. Esit veya buyukse else bolumune gecilir (50 tam notu
//   gecer).
//
// SATIR: cout << ogr.isim << " sinifta kaldi!\n";
//   Kalan ogrencinin adini ve mesaji yazar. "\n" satir sonu karakteridir.
//
// SATIR: }
//   if blogunun sonu.
//
// SATIR: else {
//   if kosulu yanlissa (not >= 50) calisacak blok.
//
// SATIR: cout << ogr.isim << " sinifi gecti, tebrikler!\n";
//   Gecen ogrencinin adini ve mesaji yazar.
//
// SATIR: }
//   else blogunun sonu.
//
// SATIR: }
//   Fonksiyonun sonu. Referans parametre bir kopya olmadigi icin burada
//   yok edilecek bir sey yoktur; orijinal nesne main'de yasamaya devam eder.
//
// SATIR: int main() {
//   Programin giris noktasi; isletim sistemi calistirmaya buradan baslar.
//
// SATIR: Ogrenci ogrenciler[3];
//   Ogrenci tipinde 3 elemanli dizi, stack'te art arda tek blok. Int ve
//   double uyeler belirsiz (cop) deger tasir; string uyeler bos baslar.
//   Bu surumde dizi, asagidaki yorum blogu disinda kullanilmaz.
//
// SATIR: /*
//   Blok yorumunun baslangici. '*/' gorulene kadar her sey derleyici
//   icin yoktur: asagidaki satirlar calismaz (onceki dersin giris/liste
//   kodu, kenarda tutulmus). Bu bolumdeki her satir bu nedenle yalnizca
//   metin olarak okunur.
//
// SATIR: for (int i = 0; i < 3; i++) {
//   Yorum icinde, calismaz: 3 ogrenci icin giris dongusu.
//
// SATIR: cout << i + 1 << ". ogrencinin no: ";
//   Yorum icinde, calismaz: numara sorusu (i + 1: insana uygun sayim).
//
// SATIR: cin >> ogrenciler[i].ogrenciNo;
//   Yorum icinde, calismaz: numarayi klavyeden okur; '\n' tamponda kalir.
//
// SATIR: cin.ignore(); // Yeni satır karakterini temizlemek için
//   Yorum icinde, calismaz: kalan '\n'i atar ki getline bos okumasin.
//
// SATIR: cout << i + 1 << ". ogrencinin isim: ";
//   Yorum icinde, calismaz: isim sorusu.
//
// SATIR: getline(cin, ogrenciler[i].isim);
//   Yorum icinde, calismaz: bosluklu ismi '\n'e kadar okur.
//
// SATIR: cout << i + 1 << ". ogrencinin not Ortalamasi: ";
//   Yorum icinde, calismaz: not sorusu.
//
// SATIR: cin >> ogrenciler[i].notOrtalama;
//   Yorum icinde, calismaz: notu okur.
//
// SATIR: }
//   Yorum icinde: giris dongusunun sonu.
//
// SATIR: cout << "\n* * Ogrenci Listesi * *\n";
//   Yorum icinde, calismaz: liste basligi.
//
// SATIR: for (int i = 0; i < 3; i++) {
//   Yorum icinde, calismaz: liste dongusu (ikinci kez yazilan, yeni i).
//
// SATIR: cout << ogrenciler[i].ogrenciNo << "  " << ogrenciler[i].isim << "  " <<
//   Yorum icinde, calismaz: tek cout deyiminin ilk yarisi.
//
// SATIR:         ogrenciler[i].notOrtalama << endl;
//   Yorum icinde, calismaz: ayni deyimin ikinci yarisi.
//
// SATIR: }*/
//   '}' liste dongusunu kapatir, '*/' blok yorumunu bitirir. Bu satirdan
//   itibaren kod yeniden derlenir ve calisir.
//
// SATIR: Ogrenci ogrenci1 = { 101, "Ali Kaya", 58.5 };
//   Nesne olusturulurken suslu parantezle ilk deger verilir. Degerler
//   uyelerin struct icindeki SIRASINA gore eslesir: 101 -> ogrenciNo,
//   "Ali Kaya" -> isim, 58.5 -> notOrtalama. Bu nesne main'in stack
//   alaninda yasar; fonksiyon ona referansla erisecek.
//
// SATIR: ogrenciDurumYazdir(ogrenci1);
//   Fonksiyon cagrisi. Cagri sozdizimi kopya ve referans icin AYNIDIR:
//   ogrenci1 yazilir, & yazilmaz. Kopya mi referans mi oldugu yalnizca
//   fonksiyonun basligindaki parametre tipine bakarak anlasilir. Burada
//   referans oldugu icin ogr = ogrenci1'in kendisidir. Not 58.5 >= 50
//   oldugu icin ekrana yazilan: Ali Kaya sinifi gecti, tebrikler!
//   Fonksiyon donerken ogrenci1.ogrenciNo 190 olmustur.
//
// SATIR: cout << "ogrenci isim: " << ogrenci1.isim << "  ogrenci no: " << ogrenci1.ogrenciNo;
//   Fonksiyondan sonra ogrenci1'in durumunu yazar. Ciktinin bu satiri:
//   ogrenci isim: Ali Kaya  ogrenci no: 190
//   101 degil 190 gorunmesi, fonksiyonun orijinal nesneyi degistirdiginin
//   kanitidir. Satir sonu karakteri yoktur, cikti imlecle ayni satirda biter.
//
// SATIR: return 0;
//   main'den isletim sistemine 0 (basarili) doner.
//
// SATIR: }
//   main'in sonu; ogrenciler dizisi ve ogrenci1 burada omrunu tamamlar.
//
// COMPILE: g++ -std=c++17 -Wall -Wextra reference.cpp -o program
