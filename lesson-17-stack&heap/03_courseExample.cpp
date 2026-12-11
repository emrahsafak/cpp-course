#include <iostream>
using namespace std;


int main() {

	int x, y;
	int z = 10;

	int* p = new int(5);
	delete p;

	int w = 20;
	p = &w;
	cout << *p << endl;


	return 0;
}

// HARITA
// Bir pointer'i baska bir kutuya cevirmek (retargeting) bellegi iade etmez,
// sadece p'nin icine yeni bir adres yazar. Bu yuzden sira onemli: heap
// kutusu, son anahtari ezilmeden ONCE delete edilmeli. Burada sira dogru:
// leak yok, cikti 20. (Genel resim: 15/lifecycle bolum 1-3.)
//
// ------------------------------------------------------------
// 1. STACK FRAME: x, y, z YER KAPLAR AMA ISE KARISMAZ
// ------------------------------------------------------------
// main acildiginda butun yerel degiskenler (x, y, z, p, w) main'in stack
// frame'inde yer alir.
//   x, y -> baslatilmadi, icleri cop (VS Debug'da 0xCCCCCCCC).
//   z    -> 10.
// Ucu de kodda kullanilmiyor. Derleyicinin gercek mesaji:
//   warning: unused variable 'x' [-Wunused-variable]
//   warning: unused variable 'y' [-Wunused-variable]
//   warning: unused variable 'z' [-Wunused-variable]
// Bu uyarilar hocanin cizimindeki stack'i gostermek icin bilerek birakildi.
//
// ------------------------------------------------------------
// 2. new: IKI BOLGE, IKI KUTU
// ------------------------------------------------------------
// int* p = new int(5);
//   STACK: p icin 8 bayt (x64'te pointer boyutu).
//   HEAP : isimsiz 4 baytlik kutu, icinde 5.
//   new bu kutunun adresini dondurur, adres p'ye yazilir.
//
//   STACK                      HEAP
//   p [ 0x1010 ] ----------->  [ 5 ]  @0x1010
//
// Hocanin cizimindeki "1005" sadece bir etiket. Gercek adres 16'nin
// katidir, cunku new x64'te 16 bayt hizali (aligned) adres dondurur.
//
// ------------------------------------------------------------
// 3. delete p: KUTU GIDER, ANAHTAR KALIR
// ------------------------------------------------------------
// Heap manager 5'in kutusunu "bos" isaretler. Standart C++'ta p'ye
// dokunulmaz: p hala 0x1010'u tutar -> dangling pointer.
// (MSVC /sdl acikken derleyici p'ye bilerek 0x8123 yazar ki dangling
// kullanim hemen coksun.)
// Bu anda *p okumak undefined behavior olurdu.
//
//   p [ 0x1010 ] ----------->  [ ??? ]  iade edildi
//
// ------------------------------------------------------------
// 4. p = &w: RETARGETING
// ------------------------------------------------------------
// int w = 20;  stack'te yeni bir int.
// p = &w;      p'nin ICINE w'nun adresi yazilir; eski heap adresi ezilir.
//              Silme yok, sadece uzerine yazma.
//
//   p [ &w ] ---> w [ 20 ]          (heap'te canli kutu yok)
//
// Sira dogru: heap kutusu once iade edildi, sonra anahtar baska yere
// cevrildi. Ters sira (once p = &w) 5'in kutusunun tek adresini ezerdi:
// leak.
// Artik p STACK'i gosteriyor: bundan sonra delete p undefined behavior.
//
// cout << *p;  -> p'nin gosterdigi adrese gider, w'yu okur: 20.
//
// ------------------------------------------------------------
// 5. } : KIM NEYI TEMIZLER
// ------------------------------------------------------------
// main'in stack frame'i kalkar: x, y, z, p, w ayni anda yok olur.
// w'yu temizleyen bu }, delete degil. Heap'te bekleyen kutu yok,
// cunku 5'in kutusu zaten iade edildi: leak yok.
//
// CIKTI: 20
// COMPILE: g++ -std=c++17 -Wall -Wextra retarget.cpp -o program
