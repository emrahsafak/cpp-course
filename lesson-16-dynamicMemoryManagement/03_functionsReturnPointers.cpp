// Harita: fonksiyon heap'te bir object olusturur ve onun adresini dondurur.
// Akilda kalacak:
// - return bir adresi kopyalar; object kopyalanmaz, yerinde kalir.
// - Disari donen adres heap'teki bir object'i gostermeli: stack'teki yerel
//   degiskenin adresi fonksiyon bitince dangling olur.
// - new fonksiyonun icinde, delete main'de: sahiplik cagirana gecer.

#include <iostream>
using namespace std;

int* fonksiyon() {
	int* p = new int;
	*p = 37;
	return p;
}


int main()
{
	int *ptr;
	ptr = fonksiyon();
	if (ptr != NULL)
	{
		cout << *ptr << endl;
		delete ptr;
	}

	return 0;
}

// Adresler okunabilsin diye secildi: fonksiyon'un p'si 1200, main'in ptr'si
// 1100 (stack); heap object'i 5000. Gercek adresler hex'tir ve her
// calistirmada degisir. new/delete ve dangling pointer: nullpointer.cpp
// bolum 2-3. NULL kontrolu: nullcheck.cpp bolum 2.
//
// 1. DONUS TIPI int*: FONKSIYON BIR ADRES DONDURUR
//    int* fonksiyon()
//    Donus tipindeki * ile degisken tanimindaki * ayni anlamdadir: "bu bir
//    int'in adresidir". Fonksiyonun disariya verdigi sey bir sayi (adres).
//
// 2. return ADRESI KOPYALAR, OBJECT'I DEGIL
//    int* p = new int;  -> heap'te int object (5000), adresi yerel p'ye.
//    *p = 37;           -> 5000'e 37.
//    return p;          -> p'nin DEGERI, yani 5000, cagirana kopyalanir.
//                          Parametre gecisindeki kopyalama kuralinin aynisi;
//                          kopyalanan sey bir adres.
//
//        fonksiyon icinde, return'den hemen once:
//        p      | 1200 (stack, fonksiyon) | 5000
//        (yok)  | 5000 (heap)             | 37
//
//    Fonksiyon bitince yerel p (1200) yok olur. Heap'teki object yok olmaz:
//    onun cizgisini sadece delete kaldirir.
//
//        ptr = fonksiyon(); sonrasi:
//        ptr    | 1100 (stack, main)      | 5000
//        (yok)  | 5000 (heap)             | 37
//
//    37 hic kopyalanmadi; hep 5000'de durdu. El degistiren tek sey adres.
//
// 3. NEDEN new: YEREL DEGISKENIN ADRESI DONDURULMEZ
//    Ayni fonksiyonu new olmadan yazsaydik:
//
//      int* kotu() {
//          int x = 37;
//          return &x;
//      }
//
//    x fonksiyonun stack bolgesinde yasar ve fonksiyon bitince omru biter.
//    Donen adres artik omru bitmis bir object'i gosterir: dangling pointer.
//    *kotu() undefined behavior'dir; o stack bolgesi bir sonraki fonksiyon
//    cagrisinda baska degiskenlerle ustune yazilir. Derleyici bunu yakalar:
//
//      warning: address of local variable 'x' returned [-Wreturn-local-addr]
//
//    Heap object'i ise fonksiyonun omrune bagli degildir; delete edilene
//    kadar yasar. Disari verilen adresin gecerli kalmasini saglayan budur.
//
// 4. SAHIPLIK: new BURADA, delete ORADA
//    new fonksiyon'un icinde, delete main'de. Bu gecerlidir: kural "her new
//    icin tam bir delete", ayni fonksiyonda olmasi gerekmez. Ama adres
//    main'e gectigi anda iade etme sorumlulugu da main'e gecer. Buna
//    ownership (sahiplik) denir: object'i delete etmekle yukumlu olan taraf.
//    Tuzak: imzaya bakan biri int* donen bir fonksiyonun sahipligi verip
//    vermedigini anlayamaz. Bu yuzden modern C++'ta sahiplik veren fonksiyon
//    std::unique_ptr<int> dondurur; delete otomatik olur.
//
// 5. BU KODDAKI NULL KONTROLU ASLINDA HIC TETIKLENMEZ
//    if (ptr != NULL) deseni dogru: pointer donduren bir fonksiyon "bir sey
//    yok" demek icin NULL dondurebilir. Ama bu fonksiyon dondurmez. new
//    bellek bulamazsa NULL dondurmez, std::bad_alloc exception firlatir;
//    program if'e hic ulasmaz. Kontrol, fonksiyonun kendisi NULL dondurmeyi
//    tasarladiginda anlam kazanir.
//
// BEKLENEN CIKTI:
//   37
//
// COMPILE: g++ -std=c++17 -Wall -Wextra returnpointer.cpp -o program
