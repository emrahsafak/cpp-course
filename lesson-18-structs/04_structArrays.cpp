#include <iostream>
#include <string>
using namespace std;

struct Ogrenci {
    int ogrenciNo;
    string isim;
    double notOrtalama;
};



int main() {
    Ogrenci ogrenciler[3];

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
    }


    return 0;
}

// ============================================================================
// KODUN ACIKLAMASI
// ============================================================================
//
// ONCE BUYUK RESIM: KLAVYE TAMPONU (input buffer)
//   Klavyeden yazdiklarin once bir tampona (buffer) girer, program oradan
//   okur. Enter'a basinca tampona '\n' (satir sonu) karakteri de girer.
//   Okuma araclari tampondan farkli sekilde tuketir:
//     cin >> x      : bosluklari atlar, degeri okur, DURUR. Sonraki
//                     bosluk veya '\n' tamponda KALIR.
//     getline(...)  : '\n' gorene kadar HER SEYI (bosluklar dahil) okur,
//                     '\n'i de tampondan alip atar.
//   Ornek: "100" yazip Enter'a basinca tamponda 1 0 0 \n vardir.
//   cin >> okuyunca 100'u alir, '\n' kalir. Hemen ardindan getline
//   calisirsa ilk karakter olarak o '\n'i gorur, "satir bitti" sanir ve
//   bos string dondurur: kullanici isim yazamadan program atlar.
//   cin.ignore() tam bu artik '\n'i silmek icin vardir.
//
// SATIR: #include <iostream>
//   Preprocessor, derlemeden once iostream baslik dosyasini buraya yapistirir.
//   cout, cin ve endl buradan gelir.
//
// SATIR: #include <string>
//   std::string tipini ve getline fonksiyonunu getirir. getline bu
//   basliktadir; iostream'de degil.
//
// SATIR: using namespace std;
//   std isim alanindaki isimleri std:: yazmadan kullandirir (cout, cin,
//   string, getline hepsi std icindedir). Buyuk projelerde ve header
//   dosyalarinda isim cakismasi riski yuzunden kacinilir.
//
// SATIR: struct Ogrenci {
//   "Ogrenci" adinda yeni bir TIP tanimlanir. Kalip oldugu icin bellek
//   ayirmaz. '{' ile uye listesi baslar.
//
// SATIR: int ogrenciNo;
//   Ilk uye. Her Ogrenci nesnesinin kendine ait bir ogrenciNo'su olur.
//
// SATIR: string isim;
//   Ikinci uye, std::string. Isim bosluk icerebilecegi icin (Ali Kaya)
//   string uygundur.
//
// SATIR: double notOrtalama;
//   Ucuncu uye; ondalikli deger icin double.
//
// SATIR: };
//   Tanimin sonu. ';' zorunlu: C mirasi geregi '}' ile ';' arasina
//   degisken adi yazilabildigi icin derleyici tanimin bittigini ';' ile
//   anlar.
//
// SATIR: int main() {
//   Programin giris noktasi; isletim sistemi calistirmaya buradan baslar.
//
// SATIR: Ogrenci ogrenciler[3];
//   Ogrenci tipinde 3 elemanli DIZI. Uc nesne bellekte art arda tek blok
//   halinde ayrilir: toplam 3 x sizeof(Ogrenci) bayt. Elemanlar ogrenciler[0],
//   [1], [2]. Her elemanin icinde ogrenciNo, isim, notOrtalama vardir.
//   Ilk deger verilmedigi icin int ve double uyeler belirsiz (cop) deger
//   tasir; bu programda hepsi okunmadan once cin ile doldurulur. string
//   uyeler kendi constructor'lari sayesinde bos baslar.
//
// SATIR: for (int i = 0; i < 3; i++) {
//   Sayac dongusu: i 0, 1, 2 degerlerini alir (dizi indeksleri 0'dan
//   baslar, gecerli indeksler 0..2). i yalnizca bu dongunun icinde yasar.
//   Dizi boyutu (3) ve donguyu sinirlayan 3 ayri yerlerde yazili; birini
//   degistirip digerini unutmak dizi disina yazmaya (undefined behavior)
//   yol acar.
//
// SATIR: cout << i + 1 << ". ogrencinin no: ";
//   Kullaniciya soru yazar. i + 1 parantezsiz yazilabilir cunku '+'
//   operatoru '<<'dan daha yuksek onceliklidir: once i + 1 hesaplanir
//   (0 tabanli indeksi insana uygun 1, 2, 3'e cevirir), sonra yazdirilir.
//
// SATIR: cin >> ogrenciler[i].ogrenciNo;
//   Klavyeden bir tamsayi okuyup i. ogrencinin ogrenciNo uyesine yazar.
//   ogrenciler[i] dizi elemani, '.' ile uyeye erisim. cin >> degeri
//   okuyunca DURUR; Enter'in urettigi '\n' tamponda kalir.
//
// SATIR: cin.ignore(); // Yeni satır karakterini temizlemek için
//   Tampondan 1 karakter okuyup atar (varsayilan: 1 karakter). Burada o
//   karakter, onceki Enter'dan kalan '\n'dir. Bu satir olmazsa asagidaki
//   getline o '\n'i okur ve isim bos kalir. Yorum kisaca bunu soyluyor.
//
// SATIR: cout << i + 1 << ". ogrencinin isim: ";
//   Isim sorusu. Ayni kalip: once i + 1 hesaplanir.
//
// SATIR: getline(cin, ogrenciler[i].isim);
//   Bu dersin yeni konusu. std::getline(girdi_akisi, hedef_string):
//     1) cin'den karakterleri '\n' gorene kadar okur, BOSLUKLAR DAHIL.
//     2) '\n'i tampondan alir ama string'e KOYMAZ (isimin sonunda satir
//        sonu karakteri olmaz).
//     3) Hedef string'in eski icerigini silip yenisini yazar.
//   Neden cin >> degil: cin >> isim "Ali Kaya" girdisinde bosluga gelince
//   durur ve sadece "Ali" alir; "Kaya" tamponda kalip sonraki okumayi
//   bozar. Isim, adres, cumle gibi bosluklu metin icin getline kullanilir.
//   Bu, cin.getline(char dizisi, boyut) metodundan FARKLI, serbest bir
//   fonksiyondur; string ile calisir, boyut sinirlamasi gerektirmez.
//   Hedef parametre string uyenin kendisidir (ogrenciler[i].isim): metin
//   dogrudan struct'in icine yazilir.
//
// SATIR: cout << i + 1 << ". ogrencinin not Ortalamasi: ";
//   Not ortalamasi sorusu.
//
// SATIR: cin >> ogrenciler[i].notOrtalama;
//   Ondalikli sayi okunur ve notOrtalama uyesine yazilir. Burada da
//   '\n' tamponda kalir ama sorun olmaz: dongunun basinda siradaki
//   cin >> (ogrenciNo) basindaki bosluk/'\n' karakterlerini kendisi atlar.
//   Sorun yalnizca cin >>'den hemen sonra getline geldiginde cikar.
//
// SATIR: }
//   for govdesinin sonu. Kosul (i < 3) tekrar kontrol edilir; 3 tur
//   dondukten sonra dongu biter.
//
// SATIR: cout << "\n* * Ogrenci Listesi * *\n";
//   Baslik yazar. "\n" escape dizisi satir sonu karakteridir; basta bir
//   bos satir birakir, sonda basligi listeden ayirir. Sadece metin
//   oldugu icin degisken yok.
//
// SATIR: for (int i = 0; i < 3; i++) {
//   Ikinci dongu, yeni bir i degiskeni ile (birinci dongunun i'si bitmisti).
//   Bu kez okuma degil, yazdirma yapar.
//
// SATIR: cout << ogrenciler[i].ogrenciNo << "  " << ogrenciler[i].isim << "  " <<
//   Tek bir cout deyiminin ilk yarisi. Deyim ';' gorulene kadar surer;
//   satirin '<<' ile bitmesi derleyiciye "devami var" der. Her ogrencinin
//   numarasi, iki bosluk, ismi, iki bosluk yazdirilir.
//
// SATIR:         ogrenciler[i].notOrtalama << endl;
//   Ayni deyimin ikinci yarisi: not ortalamasi yazilir, endl satir sonu
//   ekler ve tamponu bosaltir (flush). Ornek cikti satiri:
//   100  Ali Kaya  70.2
//
// SATIR: }
//   Ikinci for govdesinin sonu.
//
// SATIR: return 0;
//   main'den isletim sistemine 0 (basarili) doner.
//
// SATIR: }
//   main'in sonu; ogrenciler dizisi burada omrunu tamamlar, stack alani
//   serbest kalir.
//
// COMPILE: g++ -std=c++17 -Wall -Wextra arrays.cpp -o program
