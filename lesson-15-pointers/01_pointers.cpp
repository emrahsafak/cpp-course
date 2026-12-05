#include <iostream>
using namespace std;

int main()
{
	int x = 4;
	int y = 12;

	cout << " x'in degeri :" << x << endl;
	cout << " x'in adresi :" << &x << endl;

	cout << " y'in degeri :" << y << endl;
	cout << " y'in adresi :" << &y << endl;

	cout << endl;

	int* ptr; // Pointer icinde adres tutan yapidir.
	ptr = &y;
	cout << *ptr << endl;

	*ptr = 31;
	cout << y << " : " << &y << endl;

	ptr = &x;
	*ptr = 62;
	cout << x << " : " << &x << endl;
}

// =====================================================================
// HARITA
// =====================================================================
// Bu not: tek bir pointer'in once y'yi, sonra x'i degistirmesi.
// Okuma sirasi: 1 degisken = isim + adres + icerik -> 2 & ile adresi gormek
// -> 3 pointer tipi -> 4 *ptr ile hedefe yazmak -> 5 oku cevirmek -> iz surme.
//
// Her sey unutulursa kalacak uc cumle:
//   - Her degiskenin bir ADRESI (yeri) ve bir ICERIGI (degeri) vardir.
//   - ptr = &a;  oku cevirir (pointer'in kendisi degisir).
//   - *ptr = 5;  okun gosterdigi yere yazar (hedef degisir, pointer degil).
//
// Detayli surum: 15/001 (bayt/adres, &/* baglami, retarget vs write-through).
//
// =====================================================================
// 1. DEGISKEN = ISIM + ADRES + ICERIK                            [CEKIRDEK]
// =====================================================================
// int x = 4; satiri stack'te sizeof(int) baytlik bir yer ayirir (MSVC x64'te
// 4 bayt; standart sadece en az 16 bit garanti eder, 16-bit MCU'larda 2
// bayttir) ve icine 4 yazar. "x" o yere verilen isimdir; derleyici ismi
// adrese cevirir, calisan programda isim yoktur, sadece adres vardir.
//
//     isim   adres (ornek)        icerik
//     x      000000A1B2CFF6E4     4
//     y      000000A1B2CFF704     12
//
// =====================================================================
// 2. & ILE ADRESI GORMEK                                          [CEKIRDEK]
// =====================================================================
// cout << x   -> ICERIGI basar: 4.
// cout << &x  -> x'in ADRESINI basar (address-of operatoru): hex bir sayi.
//
// Adres her calistirmada degisebilir: isletim sistemi programa her seferinde
// farkli bir sanal bellek yerlesimi verir (ASLR).
//
// x ile y'nin adresleri farklidir, ama aradaki boslugu ve SIRAYI derleyici
// secer; koddaki yazilis sirasi bunu belirlemez. y, x'ten dusuk adreste de
// olabilir. Visual Studio Debug'da /RTC her local degiskenin etrafina guard
// bayt (0xCC) koyar; bu yuzden fark genelde 4 degil, 32 (0x20) civarindadir.
// Release'de guard kalkar ve degiskenler bitisik durabilir.
//
// =====================================================================
// 3. POINTER TIPI: int*                                           [CEKIRDEK]
// =====================================================================
// int* ptr;  -> "int gosteren pointer". ptr deger degil ADRES saklar.
//
// Neden tipi var? Adres sadece BASLANGICI soyler. Derleyici o adresten kac
// bayt okuyacagini ve o baytlari nasil yorumlayacagini tipten ogrenir:
// int* -> 4 bayt oku, tam sayi olarak yorumla.
//
// Pointer'in kendisi de bir degiskendir ve kendi yeri vardir: x64'te 8 bayt
// (64-bit adres), gosterdigi tipten bagimsiz. sizeof(ptr) = 8, sizeof(*ptr) = 4.
//
// TUZAK: bu satirda ptr baslatilmadi, icinde cop bir adres var (MSVC Debug'da
// 0xCCCCCCCCCCCCCCCC). Bu haliyle *ptr kullanmak undefined behavior olurdu.
// Bu kodda guvenli, cunku bir sonraki satirda gecerli adres atanip ancak
// sonra kullaniliyor. Daha iyi aliskanlik:
//     int* ptr = &y;        // tanimlarken bagla
//     int* ptr = nullptr;   // hedef henuz yoksa
//
// =====================================================================
// 4. *ptr ILE HEDEFE YAZMAK                                       [CEKIRDEK]
// =====================================================================
// ptr = &y;        y'nin adresi ptr'ye yazilir. Artik ptr y'yi gosterir.
// cout << *ptr;    dereference: "adrese git, oradakini oku" -> 12.
// *ptr = 31;       adrese git, oraya 31 yaz.
//
// Kod hic "y" demedi ama y degisti, cunku ptr ile y AYNI yere bakiyor.
// Kanit: cout << y << " : " << &y; -> 31 ve ilk basilan adresin AYNISI.
// Deger degisti, yer degismedi.
//
// Ayni sembol, baglama gore farkli anlam:
//   int* ptr      -> TIP tanimi icindeki *  : "pointer tipi"
//   *ptr          -> IFADE icindeki *       : "adresteki degere git"
//   &y            -> IFADE icindeki &       : "adresini al"
//   int& r = y;   -> TIP tanimi icindeki &  : reference (15/001)
// Kural: once TIPE bak, sonra sembolu oku.
//
// =====================================================================
// 5. OKU CEVIRMEK                                                 [CEKIRDEK]
// =====================================================================
// ptr = &x;   pointer'in KENDISI degisir: artik x'i gosterir. y'ye dokunulmaz,
//             y 31 olarak kalir.
// *ptr = 62;  yeni hedef olan x'e 62 yazilir.
//
//   ptr = ...   -> oku cevirir   (retarget)
//   *ptr = ...  -> hedefe yazar  (write-through)
//
// Tek bir pointer sirayla iki farkli degiskeni degistirdi.
//
// =====================================================================
// 6. IZ SURME: SATIR SATIR DURUM TABLOSU                          [CEKIRDEK]
// =====================================================================
// Kodu ilk degerlerden okuma; durumu degistiren her satiri isle.
//
//   satir               x    y    ptr neyi gosteriyor
//   int x = 4;          4    -    -
//   int y = 12;         4    12   -
//   int* ptr;           4    12   cop (dokunma!)
//   ptr = &y;           4    12   y
//   *ptr = 31;          4    31   y
//   ptr = &x;           4    31   x
//   *ptr = 62;          62   31   x
//
// ALISTIRMA (cevaplar asagida). Kodun sonuna su satirlar eklenseydi:
//   a) cout << *ptr;            ne basar?
//   b) ptr = &y; cout << *ptr;  ne basar?
//   c) cout << ptr;             deger mi adres mi basar? Hangi degiskenin?
//   d) *ptr = *ptr + 1; cout << y;   (b'den sonra) ne basar?
//
// CEVAPLAR:
//   a) 62  (ptr hala x'i gosteriyor)
//   b) 31  (ok y'ye cevrildi; y'nin icerigi 31)
//   c) ADRES: y'nin adresi (b'den sonra). Tip int* -> deger degil adres.
//   d) 32  (y'nin icerigini oku, 1 ekle, ayni yere yaz)
//
// =====================================================================
// 7. GEREKLI AMA MEKANIZMA TASIMAYAN SATIRLAR                      [REFERANS]
// =====================================================================
// #include <iostream>    cout ve endl'in tanimini getirir.
// using namespace std;   std:: yazmamak icin; buyuk projelerde isim cakismasi
//                        riskinden tercih edilmez.
// int main()             giris noktasi; return yazilmazsa derleyici
//                        return 0 kabul eder (sadece main icin).
// cout << endl;          ciktida bos satir, iki bolumu ayirir.
//
// =====================================================================
// BEKLENEN CIKTI (adresler her calistirmada farkli)
// =====================================================================
//  x'in degeri :4
//  x'in adresi :<x'in adresi>
//  y'in degeri :12
//  y'in adresi :<y'nin adresi>
//
// 12
// 31 : <y'nin adresi>
// 62 : <x'in adresi>
//
// =====================================================================
// DERLEME
// =====================================================================
// Visual Studio: Ctrl+F5 (x64, Debug)
// g++ -std=c++17 -Wall -Wextra pointers.cpp -o program
