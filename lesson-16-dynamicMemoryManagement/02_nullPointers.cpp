#include <iostream>
using namespace std;


int main()
{
	int *p;
	p = NULL;  // NULL Pointer

	if (p != NULL)
	{
		*p = 5;
	}
	else
	{
		p = new int(5);
	}

	cout << *p << endl;


	return 0;
}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
// Konu: NULL pointer ve kullanmadan once kontrol etmek.
// Adresler okunabilsin diye secildi (p'nin kendi kutusu 1100 stack'te,
// heap kutusu 5000). Gercek adresler hex'tir ve her calistirmada degisir.
//
// SATIR: #include <iostream>
//   cout ve endl'i iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout, endl kullanmayi saglar.
//
// SATIR: int main()
//   Programin giris noktasi.
//
// SATIR: int *p;
//   STACK'te p'nin kendi kutusu acilir (x64'te 8 bayt). Baslatilmadigi
//   icin icinde cop bir adres vardir; bu haliyle *p kullanmak undefined
//   behavior olurdu. Bir sonraki satirda temizleniyor.
//
// SATIR: p = NULL;  // NULL Pointer
//   p'ye "hicbir yeri gostermiyorum" degeri yazilir. Cop adresle NULL'un
//   farki: cop adres GECERLI gibi gorunur ve kontrol edilemez; NULL ise
//   bilinen, test edilebilir bir "bos" isaretidir.
//   NULL C'den kalma bir makrodur (0). Modern C++'ta ayni is tur guvenli
//   nullptr ile yapilir: int *p = nullptr;
//   Yorum satiri derleyici tarafindan yok sayilir.
//       p | 1100 (stack) | NULL (0)
//
// SATIR: if (p != NULL)
//   p gecerli bir yeri gosteriyor mu? p NULL oldugu icin kosul false;
//   if blogu atlanir, else'e gecilir.
//
// SATIR: *p = 5;   (if blogunun icinde)
//   Sadece p bir kutuyu gosteriyorsa o kutuya 5 yazardi. NULL'a yazmaya
//   calismak programi "access violation" ile cokertir; if kontrolu bunu
//   engeller. Bu programda bu satir calismaz.
//
// SATIR: else
//   if kosulu false oldugunda, yani p NULL iken calisacak blok.
//
// SATIR: p = new int(5);
//   Heap'te yeni bir int kutusu ayrilir ve PARANTEZ ICINDEKI degerle
//   baslatilir: icinde dogrudan 5 olur. new int (parantezsiz) ise kutuyu
//   baslatmaz, cop deger kalir. Kutunun adresi p'ye yazilir.
//       p      | 1100 (stack) | 5000
//       [isim] | 5000 (heap)  | 5
//   Desen: "p bossa, kullanmadan once ona gecerli bir kutu ver."
//
// SATIR: cout << *p << endl;
//   Bu noktada p, if ya da else hangisi calisirsa calissin gecerli bir
//   kutuyu gosterir; dereference guvenlidir. 5 basar.
//
// SATIR: return 0;
//   Program biter. p (stack) otomatik silinir. new ile alinan heap kutusu
//   icin delete cagrilmadigindan bu bellek iade edilmeden kalir (memory
//   leak). Program burada bittigi icin isletim sistemi bellegi geri alir;
//   uzun calisan bir programda ise birikir. Kural: her new icin bir delete.
//
// BEKLENEN CIKTI:
//   5
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra nullcheck.cpp -o program
