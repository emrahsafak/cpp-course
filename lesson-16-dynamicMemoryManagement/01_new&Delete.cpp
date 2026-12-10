// Harita: new ile heap'ten kutu alinir, delete ile iade edilir, p = NULL ile
// pointer temizlenir. Akilda kalacak olan:
// - delete kutuyu siler, pointer'i silmez; p eski adresi tutmaya devam eder.
// - Iade edilmis adresi tutan pointer dangling'dir; NULL'a cekmek onu
//   kontrol edilebilir hale getirir.
// - Her new'e tam bir delete: leak yok.

#include <iostream>
using namespace std;


void func(int *p)
{
	if (p != NULL)
		cout << *p << endl;
}


int main()
{
	int *p = new int;
	*p = 5;

	cout << *p << endl;
	delete p;

	p = NULL;

	p = new int;
	*p = 10;

	cout << *p << endl;
	delete p;

	return 0;
}

// Adresler okunabilsin diye secildi: p'nin kendi kutusu 1100 (stack), heap
// kutulari 5000 ve 6000. Gercek adresler hex'tir ve her calistirmada degisir.
//
// 1. STACK VE HEAP: p NEREDE, KUTU NEREDE
//    STACK: yerel degiskenler. main bitince otomatik silinir. p'nin KENDISI
//    burada yasar (x64'te 8 bayt).
//    HEAP: new ile istenen kutular. Otomatik silinmez; delete ile elle iade
//    edilir.
//
//    int *p = new int;
//    - new int: heap'te 4 baytlik ISIMSIZ bir kutu ayirir, adresini (5000)
//      dondurur. Kutuyu baslatmaz; icinde cop deger vardir.
//    - p'nin stack kutusuna 5000 yazilir.
//
//        isim   | adres        | icerik
//        p      | 1100 (stack) | 5000
//        (yok)  | 5000 (heap)  | ???
//
//    *p = 5;  -> 5000'e git, 5 yaz. cout 5 basar.
//
// 2. delete KUTUYU SILER, POINTER'I DEGIL
//    delete p;
//    p'nin GOSTERDIGI kutu (5000) iade edilir. p'nin kendisi stack'te
//    durmaya devam eder ve icinde hala 5000 yazar:
//
//        p      | 1100 (stack) | 5000   <- artik bize ait olmayan adres
//        (yok)  | 5000 (heap)  | iade edildi
//
//    Bu haldeki pointer DANGLING POINTER'dir: gecersiz bir adresi tutan
//    pointer. *p kullanmak use-after-free'dir (undefined behavior): bazen
//    eski degeri basar, bazen cop, bazen cokme. Sessizce "calisiyor"
//    gorunmesi en tehlikeli hali. Visual Studio Debug (/sdl acik) delete'ten
//    sonra p'ye bilerek 0x8123 yazar; boylece *p hemen access violation ile
//    coker ve hata gizlenmez.
//
// 3. p = NULL: POINTER'I TEMIZLEMEK
//    p = NULL;
//    p'ye "hicbir yeri gostermiyorum" degeri yazilir. delete kutuyu iade
//    eder, bu satir pointer'i temizler; iki ayri istir.
//
//        p      | 1100 (stack) | 0
//
//    Neden: dangling bir adres disaridan gecerli bir adresten ayirt
//    edilemez, NULL edilebilir. func bunu kullanir:
//      if (p != NULL)  -> NULL'u dereference etmek programi cokertir;
//                         fonksiyon kendini bu ihtimale karsi korur.
//    func'taki p, main'deki p'nin kopyasidir (ayni isim, farkli scope).
//    Bu programda func cagrilmiyor; NULL kontrolunun deseni icin duruyor.
//
//    Tuzak: NULL C'den kalma bir makrodur, aslinda 0. Modern C++'ta tur
//    guvenli karsiligi nullptr'dir ve yeni kodda o yazilir.
//
// 4. AYNI POINTER, YENI KUTU
//    p = new int;  -> heap'te yeni kutu (6000), adresi ayni p'ye yazilir.
//    *p = 10;      -> 6000'e 10. cout 10 basar.
//
//        p      | 1100 (stack) | 6000
//        (yok)  | 6000 (heap)  | 10
//
//    Pointer bir degiskendir; icindeki adres degistirilebilir. Iade edilen
//    bir adres sonraki new'e tekrar verilebilir, yani 6000 aslinda 5000 de
//    olabilir. Dangling pointer'i tehlikeli yapan da budur: eski pointer
//    habersizce baska birinin yeni kutusunu gosterebilir.
//
// 5. SON delete VE LEAK HESABI
//    delete p;  -> 6000 iade edilir.
//    2 new, 2 delete: memory leak yok. Bu delete'ten sonra p = NULL
//    yazilmamis; p dangling kalir ama program hemen bittigi icin
//    kullanilmaz. return 0 ile p'nin stack kutusu da otomatik silinir.
//
// BEKLENEN CIKTI:
//   5
//   10
//
// COMPILE: g++ -std=c++17 -Wall -Wextra nullpointer.cpp -o program
