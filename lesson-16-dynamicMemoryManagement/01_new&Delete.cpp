// Harita: new ile heap'te bir object olusturulur, delete ile o object yok
// edilip bellegi iade edilir, p = NULL ile pointer temizlenir. Akilda kalacak:
// - delete object'in omrunu bitirir ve bellegi iade eder; pointer'a dokunmaz,
//   p eski adresi tutmaya devam eder.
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

// Adresler okunabilsin diye secildi: p'nin kendi bellegi 1100 (stack), heap
// object'leri 5000 ve 6000. Gercek adresler hex'tir ve her calistirmada
// degisir.
//
// 1. OBJECT, ADRES, DEGER
//    object: tipi olan bir bellek bolgesi (standardin tanimi: "a region of
//    storage"). int icin 4 bayt. C#'tan farkli olarak class olmasi gerekmez;
//    int de bir object'tir. Her object'in iki ozelligi vardir:
//      adres: object'in bellekteki yeri (NEREDE)
//      deger: o baytlarin icinde yazan sey (NE VAR)
//
//        adres 5000 -> [ 5 ] <- deger
//
// 2. STACK VE HEAP: p NEREDE, OBJECT NEREDE
//    STACK: yerel degiskenler. main bitince otomatik yok edilir. p'nin
//    KENDISI de bir object'tir ve burada yasar (x64'te 8 bayt).
//    HEAP: new ile olusturulan object'ler. Otomatik yok edilmez; delete ile
//    elle iade edilir.
//
//    int *p = new int;
//    - new int: heap'te 4 baytlik ISIMSIZ bir int object olusturur, adresini
//      (5000) dondurur. Baslatmaz; icinde cop deger vardir.
//    - p'nin stack bellegine 5000 yazilir.
//
//        isim   | adres        | deger
//        p      | 1100 (stack) | 5000
//        (yok)  | 5000 (heap)  | ???
//
//    *p = 5;  -> 5000'e git, 5 yaz. cout 5 basar.
//
// 3. delete OBJECT'IN ETRAFINDAKI CIZGIYI KALDIRIR, POINTER'A DOKUNMAZ
//    4 baytin her birinin kendi adresi vardir (5000-5003); object'in adresi
//    ilk baytinkidir. Bu 4 baytin etrafina bir cizgi cekildigini dusun. Cizgi
//    iki katmandir:
//      dil katmani      : "burada yasayan bir int object var" (lifetime)
//      allocator katmani: "5000'den baslayan 4 bayt kullanimda" kaydi
//
//    delete p;
//    p'nin gosterdigi object'in omrunu bitirir ve cizgiyi kaldirir: bellegi
//    allocator'a "bos" diye iade eder. Icerik hakkinda artik hicbir garanti
//    yoktur:
//      - Release: allocator o baytlara kendi kayitlarini yazabilir; 5 kalabilir
//        de bozulabilir de.
//      - Visual Studio Debug: iade edilen baytlara bilerek 0xDD yazilir; *p
//        okunursa 0xDDDDDDDD gorulur.
//    p'ye dokunulmaz: p stack'te, cizginin disinda, hala 5000 tutar.
//
//                     p (stack, 1100)    heap 5000-5003
//        baslangic    5000               ( 5 )    <- cizgi var
//        delete p     5000               ? ? ? ?  <- cizgi kalkti, p ayni
//        p = NULL     0                  ? ? ? ?  <- sadece p degisti
//
//    Ikinci satirdaki p DANGLING POINTER'dir: omru bitmis bir object'in
//    adresini tutan pointer. *p kullanmak use-after-free'dir (undefined
//    behavior). Sessizce "calisiyor" gorunmesi en tehlikeli hali. Visual
//    Studio Debug (/sdl acik) delete'ten sonra p'ye de bilerek 0x8123 yazar;
//    boylece *p hemen access violation ile coker.
//
// 4. p = NULL: POINTER'I TEMIZLEMEK
//    p = NULL;
//    Heap'e hic dokunmaz. Sadece stack'teki p'ye "hicbir yeri gostermiyorum"
//    degerini yazar. delete heap'teki cizgiyi kaldirir, bu satir stack'teki
//    adresi temizler; iki ayri istir (tablonun son satiri).
//
//    Neden: dangling bir adres disaridan gecerli bir adresten ayirt
//    edilemez, NULL edilebilir. func bunu kullanir:
//      if (p != NULL)  -> NULL'u dereference etmek undefined behavior'dir;
//                         pratikte isletim sistemi 0 civarini korudugu icin
//                         program aninda coker. fonksiyon kendini korur.
//    func'taki p, main'deki p'nin kopyasidir (ayni isim, farkli scope).
//    Bu programda func cagrilmiyor; NULL kontrolunun deseni icin duruyor.
//
//    Tuzak: NULL C'den kalma bir makrodur, aslinda 0, yani bir int; yanlis
//    overload'a gidebilir. Modern C++'ta nullptr yazilir: tipi
//    std::nullptr_t'dir, her pointer tipine donusur ama int'e donusmez.
//
// 5. AYNI POINTER, YENI OBJECT
//    p = new int;  -> heap'te yeni object (6000), adresi ayni p'ye yazilir.
//    *p = 10;      -> 6000'e 10. cout 10 basar.
//
//        p      | 1100 (stack) | 6000
//        (yok)  | 6000 (heap)  | 10
//
//    Pointer bir degiskendir; icindeki adres degistirilebilir. Iade edilen
//    bellek sonraki new'e tekrar verilebilir, yani 6000 aslinda 5000 de
//    olabilir. Dangling pointer'i tehlikeli yapan da budur: eski pointer
//    habersizce baska birinin yeni object'ini gosterebilir.
//
// 6. SON delete VE LEAK HESABI
//    delete p;  -> 6000'deki object yok edilir, bellegi iade edilir.
//    2 new, 2 delete: memory leak yok. Bu delete'ten sonra p = NULL
//    yazilmamis; p dangling kalir ama program hemen bittigi icin
//    kullanilmaz. return 0 ile p'nin stack bellegi de otomatik yok edilir.
//
// BEKLENEN CIKTI:
//   5
//   10
//
// COMPILE: g++ -std=c++17 -Wall -Wextra nullpointer.cpp -o program
