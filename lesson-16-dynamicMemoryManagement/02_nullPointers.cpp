// Harita: pointer'i kullanmadan once NULL mu diye kontrol etmek, bossa ona
// gecerli bir object vermek. Akilda kalacak:
// - Baslatilmamis pointer cop bir adres tutar ve kontrol edilemez; NULL
//   bilinen, test edilebilir bir "bos" isaretidir.
// - new int(5) object'i 5 ile baslatir; new int baslatmaz.
// - Her new'e bir delete.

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

	delete p;  // eklendi: orijinalde yoktu, memory leak vardi (bolum 4)

	return 0;
}

// Adresler okunabilsin diye secildi: p'nin kendi bellegi 1100 (stack), heap
// object'i 5000. Gercek adresler hex'tir ve her calistirmada degisir.
// object, adres, deger ve delete'in ne yaptigi nullpointer.cpp bolum 1-4'te.
//
// 1. BASLATILMAMIS POINTER VE NULL
//    int *p;
//    p'nin stack bellegi acilir ama icine bir sey yazilmaz: orada daha once
//    ne kaldiysa o durur, yani cop bir adres.
//
//        p | 1100 (stack) | ???  <- gecerli bir adres gibi gorunur
//
//    Sorun: cop adres disaridan gecerli bir adresten ayirt edilemez.
//    if (p != NULL) onu yakalayamaz, cunku cop adres de NULL degildir.
//    Bu haliyle *p kullanmak undefined behavior'dir.
//
//    p = NULL;
//        p | 1100 (stack) | 0     <- bilinen, test edilebilir "bos"
//
//    Bu yuzden kural: pointer'i tanimladigin satirda baslat.
//    Modern C++: int *p = nullptr;  (NULL/nullptr farki: nullpointer.cpp
//    bolum 4)
//
// 2. KONTROL DESENI: KULLANMADAN ONCE BAK
//    if (p != NULL) -> p NULL oldugu icin false; if blogu atlanir.
//    *p = 5;        -> sadece p gecerli bir object'i gosterseydi calisirdi.
//                      NULL'a yazmak access violation ile cokertir; if
//                      bunu engeller.
//    else           -> p bossa: kullanmadan once ona gecerli bir object ver.
//
//    Bu programda p her zaman NULL oldugu icin if blogu hic calismaz; desen
//    gostermek icin duruyor. Gercek kullanim yeri, pointer'in disaridan
//    geldigi yerlerdir (nullpointer.cpp'deki func gibi): orada neyin
//    gelecegini bilemezsin.
//
// 3. new int(5) VE new int FARKI
//    p = new int(5);
//    Heap'te bir int object olusturur ve parantezdeki degerle BASLATIR.
//    Adresi p'ye yazilir.
//
//        p      | 1100 (stack) | 5000
//        (yok)  | 5000 (heap)  | 5
//
//    new int (parantezsiz) object'i baslatmaz: icinde cop deger kalir
//    (nullpointer.cpp bolum 2). Hangi yoldan gelirse gelsin, cout'a
//    gelindiginde p gecerli bir object'i gosterir; *p guvenlidir, 5 basar.
//
// 4. EKLENEN delete: MEMORY LEAK
//    Orijinal kodda delete yoktu. Sonuc: 5000'deki bellegin cizgisi hic
//    kaldirilmaz, allocator onu hala "kullanimda" sayar. p (stack) return
//    ile yok olunca o adresi tutan kimse kalmaz; bellek artik ne
//    kullanilabilir ne iade edilebilir. Buna memory leak denir.
//    Bu programda zarari gorunmez: program bitince isletim sistemi tum
//    bellegi geri alir. Uzun calisan bir programda (oyun dongusu, sunucu)
//    her turda biriken leak bellegi tuketir.
//    Kural: her new icin tam bir delete.
//
// BEKLENEN CIKTI:
//   5
//
// COMPILE: g++ -std=c++17 -Wall -Wextra nullcheck.cpp -o program
