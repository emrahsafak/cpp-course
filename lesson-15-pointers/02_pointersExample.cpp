#include <iostream>
using namespace std;

int ucaginyonbilgilerinihesapla(int x_)
{
	// cok fazla sayida matematiksel hesaplama satirlari icerdigini dusunun  ...

	x_ = 32;
	return x_;

}

void ucaginyonbilgilerinihesapla(int* p)
{
	// cok fazla sayida matematiksel hesaplama satirlari icerdigini dusunun  ...
	*p = 36;

}



int main()
{

	int x = 30;

	// x = ucaginyonbilgilerinihesapla(x);

	int* p;
	p = &x;

	ucaginyonbilgilerinihesapla(p);
	cout << " yeni yon bilgisi : " << x << endl;



}

// =====================================================================
// KODUN ACIKLAMASI
// =====================================================================
//
// SATIR: #include <iostream>
//   cout ve endl'i iceren standart kutuphane header'ini ekler.
//
// SATIR: using namespace std;
//   std:: yazmadan cout, endl kullanmayi saglar.
//
// SATIR: int ucaginyonbilgilerinihesapla(int x_)
//   Call by value versiyonu. Parametre int x_: fonksiyon cagrildiginda
//   stack'te YENI bir kutu acilir ve cagridaki degerin KOPYASI buraya
//   yazilir. Gizli satir: int x_ = <gonderilen deger>;
//   x_ ile main'deki x iki ayri kutudur, ayri adresleri vardir.
//
// SATIR: // cok fazla sayida matematiksel hesaplama satirlari icerdigini dusunun  ...
//   Yorum satiri. Gercek projede burada uzun bir hesaplama olacagini
//   temsil eder; derleyici bu satiri yok sayar.
//
// SATIR: x_ = 32;
//   Sadece kopyanin kutusuna 32 yazilir. main'deki x'e dokunulmaz,
//   cunku fonksiyonun elinde x'in kendisi degil, kopyasi var.
//
// SATIR: return x_;
//   32 degeri fonksiyondan disari gonderilir. Fonksiyon bitince x_'nin
//   kutusu silinir. Sonucu main'e tasimanin tek yolu bu return'dur;
//   cagiran taraf x = ... diye atamazsa sonuc kaybolur.
//
// SATIR: void ucaginyonbilgilerinihesapla(int* p)
//   Call by pointer versiyonu. Ayni isim, farkli parametre tipi (int*):
//   bu function overloading'dir. Derleyici cagridaki argumanin tipine
//   bakip hangisini cagiracagina compile time'da karar verir.
//   Parametre p bir pointer: icine bir int'in ADRESI kopyalanir.
//   Kural degismedi, yine kopyalama var; ama kopyalanan sey adres oldugu
//   icin p, main'deki x'in kutusunu gosterir.
//   void: return gerekmez, cunku sonuc dogrudan hedef kutuya yaziliyor.
//
// SATIR: // cok fazla sayida matematiksel hesaplama satirlari icerdigini dusunun  ...
//   Ayni temsil yorumu; derlenmez.
//
// SATIR: *p = 36;
//   *p = dereference: "p'deki adrese git". O adres main'deki x'in yeri
//   oldugu icin 36 dogrudan x'in kutusuna yazilir. Fonksiyon x adini
//   hic bilmeden x'i degistirdi; x'e adresi uzerinden ulasti.
//
// SATIR: int main()
//   Programin giris noktasi. return yazilmamis; main'e ozel olarak
//   derleyici sona otomatik return 0 ekler.
//
// SATIR: int x = 30;
//   main'in stack'inde x kutusu acilir, icine 30 yazilir.
//
// SATIR: // x = ucaginyonbilgilerinihesapla(x);
//   Yorum satirina alinmis call by value kullanimi. Calissaydi:
//   x'in degeri (30) x_'ye kopyalanir, fonksiyon 32 dondurur ve x
//   ancak bu atama sayesinde 32 olurdu. Fonksiyonun kendisi x'i
//   degistiremez; degisikligi yapan, return + atamadir.
//
// SATIR: int* p;
//   main'de int'in adresini tutabilen bir pointer kutusu acilir.
//   Bu anda icinde cop (rastgele) adres var; bu haliyle *p kullanmak
//   undefined behavior olurdu. Bir sonraki satirda baglandigi icin
//   burada sorun yok.
//   Not: bu p, fonksiyondaki parametre p'den AYRI bir degiskendir;
//   ayni isim, farkli scope, farkli kutu.
//
// SATIR: p = &x;
//   &x = x'in adresi. Bu adres p'ye yazilir; artik p x'i gosterir.
//
// SATIR: ucaginyonbilgilerinihesapla(p);
//   Arguman tipi int* oldugu icin overload resolution pointer
//   versiyonunu secer. Gizli satir: int* p(parametre) = p(main);
//   yani ADRESIN kopyasi gider. Iki pointer da ayni yeri (x'i)
//   gosterir; fonksiyondaki *p = 36 dogrudan x'e yazar.
//   Donus degeri void oldugu icin atama yok, gerek de yok.
//   Kisa yol: ayri pointer acmadan ucaginyonbilgilerinihesapla(&x);
//   ayni sonucu verir.
//
// SATIR: cout << " yeni yon bilgisi : " << x << endl;
//   x'in guncel degerini basar: 36. Kanit: x'e main'de hic yeni deger
//   atanmadi, degisikligi fonksiyon adres uzerinden yapti.
//
// OZET FARK:
//   int x_  -> DEGERIN kopyasi gider; fonksiyon kopyayla calisir,
//              sonucu disari almak icin return + atama gerekir.
//   int* p  -> ADRESIN kopyasi gider; fonksiyon orijinal kutuya ulasir,
//              degisiklik dogrudan disariya yansir.
//   Iki durumda da kural ayni: cagrida arguman parametreye kopyalanir.
//   Farki yaratan, NEYIN kopyalandigidir.
//
// BEKLENEN CIKTI:
//    yeni yon bilgisi : 36
//
// =====================================================================
// COMPILE: g++ -std=c++17 -Wall -Wextra pointerparams.cpp -o program
