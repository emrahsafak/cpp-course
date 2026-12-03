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

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
// Konu: new / delete ve NULL pointer.
// STACK : yerel degiskenler (p'nin KENDISI). Fonksiyon bitince otomatik
//         silinir.
// HEAP  : new ile istenen kutular. Otomatik silinmez; delete ile elle iade
//         edilir.
// Adresler okunabilsin diye secildi (p'nin kendi kutusu 1100, heap
// kutulari 5000 ve 6000). Gercek adresler hex'tir ve her calistirmada
// degisir; iade edilen bir heap adresi sonraki new'e tekrar verilebilir.
//
// SATIR: #include <iostream>
//   cout ve endl'i iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout, endl kullanmayi saglar.
//
// SATIR: void func(int *p)
//   int* parametre alan, deger dondurmeyen bir fonksiyon. Cagrildiginda
//   arguman olan ADRES bu p'ye kopyalanir (75. videodaki kural). Bu p,
//   main'deki p'den ayri bir degiskendir; ayni isim, farkli scope.
//   Not: bu programda func hic cagrilmiyor; NULL kontrolunun bir fonksiyon
//   icinde nasil kullanildigini gostermek icin tanimli.
//
// SATIR: if (p != NULL)
//   Gelen pointer bir yeri gosteriyor mu diye kontrol eder. Fonksiyon,
//   kendisine NULL gonderilme ihtimaline karsi kendini korur:
//   NULL'u dereference etmek programi cokertir.
//
// SATIR: cout << *p << endl;
//   Sadece p gecerliyse calisir: gosterdigi degeri basar.
//   if'in suslu parantezi yok; tek satirlik govde sadece bu satirdir.
//
// SATIR: int main()
//   Programin giris noktasi.
//
// SATIR: int *p = new int;
//   - new int: HEAP'te 4 baytlik ISIMSIZ bir kutu ayrilir, adresi (5000)
//     dondurulur. new int kutuyu baslatmaz; icinde cop deger vardir.
//   - int *p: STACK'te p'nin kendi kutusu (x64'te 8 bayt), icine 5000.
//       p      | 1100 (stack) | 5000
//       [isim] | 5000 (heap)  | ???
//
// SATIR: *p = 5;
//   5000'e git, 5 yaz.
//
// SATIR: cout << *p << endl;
//   5 basar.
//
// SATIR: delete p;
//   p'nin GOSTERDIGI heap kutusu (5000) iade edilir. p'nin kendisi
//   silinmez; icinde hala 5000 yazar ama o adres artik bize ait degil.
//   Bu haldeki pointer'a DANGLING POINTER denir; *p kullanmak
//   use-after-free'dir (undefined behavior). Visual Studio Debug modunda
//   delete'ten sonra p'ye bilerek 0x8123 yazar; *p hemen "access
//   violation" ile coker.
//
// SATIR: p = NULL;
//   p'yi bosaltir: "hicbir yeri gostermiyorum". delete kutuyu iade eder,
//   bu satir pointer'i temizler; iki ayri istir. Boylece p yanlislikla
//   kullanilirsa NULL kontrolu (func'taki gibi) bunu yakalayabilir.
//   NULL C'den kalma bir makrodur (0); modern C++'ta tur guvenli karsiligi
//   nullptr'dir.
//
// SATIR: p = new int;
//   Heap'te YENI bir kutu (6000), adresi ayni p'ye yazilir. p tekrar
//   kullanilabilir; sadece eski adres artik tutulmuyor.
//
// SATIR: *p = 10;
//   6000'e 10 yazilir.
//
// SATIR: cout << *p << endl;
//   10 basar.
//
// SATIR: delete p;
//   Ikinci heap kutusu iade edilir. Her new icin tam bir delete
//   yapildigi icin programda memory leak yoktur. Bu delete'ten sonra
//   p = NULL yazilmamis; p dangling kalir ama hemen ardindan program
//   bittigi icin kullanilmaz.
//
// SATIR: return 0;
//   Program basariyla biter. p (stack) otomatik silinir.
//
// BEKLENEN CIKTI:
//   5
//   10
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra nullpointer.cpp -o program
