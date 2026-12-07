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

// HARITA
//   Ayni hesaplama fonksiyonunun iki versiyonu: biri int alir (call by value),
//   biri int* alir (call by pointer). Unutulursa akilda kalacak olan:
//   - Cagrida arguman HER ZAMAN parametreye kopyalanir. Fark, neyin
//     kopyalandigidir: deger mi, adres mi.
//   - Deger kopyalanirsa fonksiyon orijinale dokunamaz; sonuc ancak
//     return + atama ile disari cikar.
//   - Adres kopyalanirsa fonksiyon *p ile orijinal kutuya yazar; return gerekmez.
//
// 1. CALL BY VALUE: KOPYA ILE CALISMAK
//   int x_ parametresi = fonksiyon cagrildiginda stack'te acilan YENI kutu.
//   Gizli satir: int x_ = <gonderilen deger>;
//   x_ = 32 sadece bu kutuya yazar; main'deki x'in adresi farkli oldugu icin
//   ona hicbir sey olmaz. Fonksiyon bitince x_ kutusu yok olur, elde kalan tek
//   sey return ile disari gonderilen 32'dir. Cagiran taraf
//   x = ucaginyonbilgilerinihesapla(x); demezse bu 32 kaybolur.
//   Demo: demo_deger -> x_ ile x'in adresleri farkli, x degismiyor.
//
// 2. CALL BY POINTER: ADRESIN KOPYASI
//   int* p parametresine bir int'in ADRESI kopyalanir (pointer temeli: 15/001).
//   Kural ayni, yine kopya var; ama kopya bir adres oldugu icin parametre p,
//   main'deki x'in kutusunu gosterir. *p = 36 "p'deki adrese git, oraya 36 yaz"
//   demektir: fonksiyon x adini hic bilmeden x'i degistirir.
//   void olmasinin nedeni bu: sonuc zaten hedef kutuya yazildi, tasinacak
//   bir deger yok.
//   Demo: demo_pointer -> parametre p ile main'deki p ayri kutular (adresleri
//   farkli), ama ICLERINDEKI adres ayni: ikisi de x'i gosterir.
//
// 3. AYNI ISIM, IKI FONKSIYON: OVERLOADING
//   Iki fonksiyonun adi ayni, parametre tipleri farkli (int ve int*). Buna
//   function overloading denir: derleyici cagridaki argumanin TIPINE bakip
//   hangisinin calisacagina compile time'da karar verir.
//     ucaginyonbilgilerinihesapla(x)  -> arguman int  -> value versiyonu
//     ucaginyonbilgilerinihesapla(p)  -> arguman int* -> pointer versiyonu
//     ucaginyonbilgilerinihesapla(&x) -> &x de int*   -> pointer versiyonu
//   Son satir ayri bir pointer degiskeni acmadan ayni isi yapar.
//   Donus tipi overload secimine katilmaz; secim sadece parametrelerden yapilir.
//
// 4. main'DEKI p ILE PARAMETRE p AYNI DEGISKEN DEGIL
//   Ayni isim, farkli scope, farkli kutu. Cagri aninda gizli satir:
//     int* p(parametre) = p(main);
//   Yani bir pointer'in degeri (x'in adresi) baska bir pointer'a kopyalanir.
//   Parametre p'yi fonksiyon icinde baska yere cevirmek (p = nullptr gibi)
//   main'deki p'yi etkilemez; ama *p ile yazmak x'i etkiler.
//   Ayrica: int* p; satirinda p henuz baglanmamistir, icinde cop adres vardir.
//   O anda *p kullanmak undefined behavior olurdu. Modern C++ aliskanligi:
//   pointer'i tanimladigi satirda baglamak -> int* p = &x;
//
// 5. IZ SURME: main SATIR SATIR
//   satir                                  | x  | main p     | not
//   ---------------------------------------+----+------------+----------------
//   int x = 30;                            | 30 | -          |
//   int* p;                                | 30 | cop        | *p kullanma!
//   p = &x;                                | 30 | &x         | p x'i gosteriyor
//   ucaginyonbilgilerinihesapla(p);        | 36 | &x         | *p = 36 x'e yazdi
//   cout << x                              | 36 | &x         | ekrana 36
//   x'e main'de hic yeni deger atanmadi; degisikligi fonksiyon adres uzerinden
//   yapti. Kanit cikti: " yeni yon bilgisi : 36".

namespace demo_deger
{
	const int* orijinalAdres = nullptr;

	int hesapla(int x_)
	{
		cout << "  x_ adresi == x adresi mi? " << (&x_ == orijinalAdres) << endl;
		x_ = 32;
		return x_;
	}

	void calistir()
	{
		cout << "[1] call by value" << endl;
		int x = 30;
		orijinalAdres = &x;

		hesapla(x);
		cout << "  atama yok   -> x = " << x << endl;

		x = hesapla(x);
		cout << "  x = hesapla -> x = " << x << endl;
	}
}

namespace demo_pointer
{
	const int* const* mainPAdres = nullptr;

	void hesapla(int* p)
	{
		cout << "  parametre p'nin adresi == main p'nin adresi mi? "
		     << (&p == mainPAdres) << endl;
		cout << "  parametre p'nin icindeki adres == main p'ninki mi? "
		     << (p == *mainPAdres) << endl;
		*p = 36;
		p = nullptr; // sadece parametre kutusu degisir
	}

	void calistir()
	{
		cout << "[2] call by pointer" << endl;
		int x = 30;
		int* p = &x;
		mainPAdres = &p;

		hesapla(p);
		cout << "  x = " << x << endl;
		cout << "  main p hala x'i gosteriyor mu? " << (p == &x) << endl;
	}
}

namespace demo_overload
{
	void calistir()
	{
		cout << "[3] overload secimi" << endl;
		int x = 30;

		int sonuc = ucaginyonbilgilerinihesapla(x);   // int  -> value versiyonu
		cout << "  (x)  -> donen = " << sonuc << ", x = " << x << endl;

		ucaginyonbilgilerinihesapla(&x);              // int* -> pointer versiyonu
		cout << "  (&x) -> x = " << x << endl;
	}
}

int main()
{

	int x = 30;

	// x = ucaginyonbilgilerinihesapla(x);

	int* p;
	p = &x;

	ucaginyonbilgilerinihesapla(p);
	cout << " yeni yon bilgisi : " << x << endl;

	cout << endl;
	cout << boolalpha;
	demo_deger::calistir();
	demo_pointer::calistir();
	demo_overload::calistir();

}

// CIKTI:
//  yeni yon bilgisi : 36
//
// [1] call by value
//   x_ adresi == x adresi mi? false
//   atama yok   -> x = 30
//   x_ adresi == x adresi mi? false
//   x = hesapla -> x = 32
// [2] call by pointer
//   parametre p'nin adresi == main p'nin adresi mi? false
//   parametre p'nin icindeki adres == main p'ninki mi? true
//   x = 36
//   main p hala x'i gosteriyor mu? true
// [3] overload secimi
//   (x)  -> donen = 32, x = 30
//   (&x) -> x = 36
