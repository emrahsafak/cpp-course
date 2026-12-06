// STRUCT DIZISI + POINTER: new Ogrenci[n] / delete[]
//
// HARITA
//   1. new Ogrenci  vs  new Ogrenci[n]  vs  Ogrenci s[5]
//   2. new Ogrenci[n] ne yapar? (ardisik blok, baslangic degerleri)
//   3. Eleman erisimi: o[i].x  ve  (o + i)->x
//   4. Bellek resmi: stack'te pointer, heap'te blok, string'in kendi bellegi
//   5. delete[] ve destructor sayisi
//   6. Fonksiyona gecirme: pointer + n
//   7. Girdi: cin >>, ignore, getline
//   8. new basarisiz olursa, n <= 0
//   9. Modern karsilik: vector
//  10. Ders programi (hepsi bir arada)
//
// UNUTURSAN SUNLARI TUT
//   a) new T[n] ile alinan blok delete[] ile geri verilir (n = 1 olsa bile).
//   b) o[i] bir NESNE (nokta kullan), o + i bir ADRES (ok kullan).
//   c) Pointer dizinin boyunu bilmez: fonksiyona n'i de gonder.
//
// Baglanti: 15/002 (dizi-pointer), 16/001 (new/delete), 16/003 (bellek
// hatalari), 18/06 (struct dizisi + size), 18/07 (. ve ->, const Ogrenci*)

#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <new>
#include <vector>
#include <cstdint>
using namespace std;

struct Ogrenci
{
	int ogrenciNo = 0;
	string isim;            // string kendiliginden bos baslar
	double notOrtlama = 0;
};

struct Nokta                // varsayilan degeri YOK (bolum 2'deki tuzak)
{
	int x;
	int y;
};

// ----------------------------------------------------------------------------
// 1. UC KAVRAM CIFTI
// ----------------------------------------------------------------------------
//
// new Ogrenci      -> heap'te TEK nesne      -> delete p;
// new Ogrenci[n]   -> heap'te n nesne yan yana -> delete[] p;
//   Ikisi de Ogrenci* dondurur. Pointer'a bakip "tek mi, dizi mi?"
//   anlasilmaz; bunu SEN bilirsin.
//
// Ogrenci s[5];     boyut derleme zamaninda sabit, stack'te, kendisi biter.
// new Ogrenci[n];   boyut calisma zamaninda belli, heap'te, SEN silersin.
//   "Ogrenci s[n];" (n degisken) standart C++ degil. g++ kabul edebilir,
//   Visual Studio reddeder:
//     g++ -pedantic: warning: ISO C++ forbids variable length array [-Wvla]
//
// Ogrenci* o = new Ogrenci[n];
//   o sadece ILK elemanin adresidir. Eleman sayisi o'nun icinde YOK.

// ----------------------------------------------------------------------------
// 2. new Ogrenci[n] NE YAPAR?
// ----------------------------------------------------------------------------
//
//   1) heap'ten n * sizeof(Ogrenci) bayt'lik TEK ardisik blok ayirir,
//   2) her elemani olusturur (varsayilan degerler yazilir),
//   3) ilk elemanin adresini dondurur.
//
// Ogrenci'de varsayilan degerler var: doldurmadan okursan 0 / bos string gorursun.
// Nokta'da yok:
//   new Nokta[3]     -> x, y COPLUK. Okumak undefined behavior.
//   new Nokta[3]{}   -> hepsi 0.

namespace s2
{
	void demo()
	{
		cout << "\n--- 2. new Ogrenci[n] ---\n";

		int n = 3;
		Ogrenci* o = new Ogrenci[n];

		cout << "Doldurmadan once:\n";
		for (int i = 0; i < n; ++i)
			cout << "  [" << i << "] no=" << o[i].ogrenciNo
			     << " isim=[" << o[i].isim << "] not=" << o[i].notOrtlama << '\n';

		// Ardisik mi? Iki komsu elemanin adres farki = sizeof(Ogrenci)
		// (char* yapiyoruz ki fark BAYT cinsinden ciksin; Ogrenci* farki 1 cikar)
		const char* a0 = reinterpret_cast<const char*>(&o[0]);
		const char* a1 = reinterpret_cast<const char*>(&o[1]);
		cout << "sizeof(Ogrenci) = " << sizeof(Ogrenci)
		     << ", &o[1] - &o[0] = " << (a1 - a0) << " bayt\n";
		delete[] o;

		// Baslangic listesi: verilmeyen elemanlar varsayilan kalir
		Ogrenci* l = new Ogrenci[3]{ {1, "Ali", 80.0}, {2, "Veli", 70.5} };
		cout << "Liste ile: " << l[0].isim << ", " << l[1].isim
		     << ", ucuncu no=" << l[2].ogrenciNo << '\n';
		delete[] l;

		Nokta* np = new Nokta[3]{};      // {} sifirlar
		cout << "Nokta{} ile: x=" << np[0].x << " y=" << np[0].y << '\n';
		// Nokta* kotu = new Nokta[3];   // x, y belirsiz; OKUMA.
		delete[] np;
	}
}

// ----------------------------------------------------------------------------
// 3. ELEMAN ERISIMI: NOKTA MI, OK MU?
// ----------------------------------------------------------------------------
//
//   o[i]       -> i. elemanin KENDISI (Ogrenci)    -> o[i].isim
//   o + i      -> i. elemanin ADRESI  (Ogrenci*)   -> (o + i)->isim
//   *(o + i)   -> o[i] ile ayni                    -> (*(o + i)).isim
//   o->isim    -> o[0].isim
//
// KURAL: "." nesneye, "->" adrese uygulanir. ONCE TIPE BAK.
//
//   cout << o[0]->isim;
//     error: base operand of '->' has non-pointer type 'Ogrenci'
//   Ogrenci* p = o;  cout << p.isim;
//     error: request for member 'isim' in 'p', which is of pointer type
//     'Ogrenci*' (maybe you meant to use '->' ?)

namespace s3
{
	void demo()
	{
		cout << "\n--- 3. Eleman erisimi ---\n";

		Ogrenci* o = new Ogrenci[3];
		o[0].isim = "Ali";
		o[1].isim = "Veli";
		o[2].isim = "Ayse";

		cout << "o[1].isim       = " << o[1].isim << '\n';
		cout << "(o + 1)->isim   = " << (o + 1)->isim << '\n';
		cout << "(*(o + 1)).isim = " << (*(o + 1)).isim << '\n';
		cout << "o->isim         = " << o->isim << '\n';

		Ogrenci* p = o + 2;     // p, 2. elemanin adresi
		p->isim = "Zeynep";     // p uzerinden yazmak diziyi degistirir
		cout << "o[2].isim       = " << o[2].isim << '\n';

		delete[] o;
	}
}

// ----------------------------------------------------------------------------
// 4. BELLEK RESMI
// ----------------------------------------------------------------------------
//
//   STACK              HEAP
//   +-----+            +----------+----------+----------+
//   |  o  | ---------> | Ogrenci0 | Ogrenci1 | Ogrenci2 |   <- tek blok
//   +-----+            +----------+----------+----------+
//   8 bayt (x64)
//
//   o stack'te: fonksiyon bitince gider.
//   Blok heap'te: delete[] gelene kadar yasar. Omurleri AYRI.
//
// Ikinci katman: string'in harfleri
//   Kisa isim (genelde <= 15 karakter) string nesnesinin ICINDE durur.
//   Uzun isim icin string AYRI bir heap blogu alir.
//   delete[] her elemanin destructor'unu calistirir, string destructor'u
//   kendi blogunu geri verir. Isimleri elle silmezsin.

namespace s4
{
	// Harflerin adresi Ogrenci nesnesinin bayt araliginda mi?
	bool isimNesneIcinde(const Ogrenci& s)
	{
		uintptr_t bas   = reinterpret_cast<uintptr_t>(&s);
		uintptr_t harf  = reinterpret_cast<uintptr_t>(s.isim.data());
		return harf >= bas && harf < bas + sizeof(Ogrenci);
	}

	void demo()
	{
		cout << "\n--- 4. Bellek resmi ---\n";

		Ogrenci* o = new Ogrenci[2];
		o[0].isim = "Ali";
		o[1].isim = "Cok uzun bir ogrenci ismi: Mehmet Emin Yildirim Oglu";

		cout << "kisa isim: " << (isimNesneIcinde(o[0]) ? "nesnenin ICINDE" : "ayri heap blogunda") << '\n';
		cout << "uzun isim: " << (isimNesneIcinde(o[1]) ? "nesnenin ICINDE" : "ayri heap blogunda") << '\n';

		delete[] o;   // uzun ismin blogu da burada geri verilir
	}
}

// ----------------------------------------------------------------------------
// 5. delete[]
// ----------------------------------------------------------------------------
//
//   new T     <->  delete p
//   new T[n]  <->  delete[] p
//
// delete[]: kac eleman oldugunu bulur, HER elemanin destructor'unu calistirir,
// sonra blogu geri verir. Dizi uzerinde duz "delete" undefined behavior.
// Derleyici hata vermez; yeni g++ sadece uyarir:
//   warning: ... called on pointer returned from a mismatched allocation
//   function [-Wmismatched-new-delete]
//
// delete[] nullptr  -> guvenli, hicbir sey yapmaz.
// Double delete / dangling: 16/003. Silince p = nullptr yap.

namespace s5
{
	int olusan = 0, yokOlan = 0;

	struct Iz
	{
		Iz()  { ++olusan; }    // constructor: her olusumda sayar
		~Iz() { ++yokOlan; }   // destructor:  her yok olusta sayar
	};

	void demo()
	{
		cout << "\n--- 5. delete[] ---\n";

		Iz* d = new Iz[4];
		cout << "new Iz[4] sonrasi: olusan=" << olusan << " yokOlan=" << yokOlan << '\n';
		delete[] d;
		cout << "delete[] sonrasi:  olusan=" << olusan << " yokOlan=" << yokOlan << '\n';
		// delete d;   // YANLIS: undefined behavior, calistirma.

		Ogrenci* bos = nullptr;
		delete[] bos;
		cout << "delete[] nullptr: sorun yok\n";
	}
}

// ----------------------------------------------------------------------------
// 6. FONKSIYONA GECIRME: POINTER + n
// ----------------------------------------------------------------------------
//
// Kopyalanan sadece pointer (8 bayt). Fonksiyon AYNI blok uzerinde calisir,
// bu yuzden notlariArtir cagiranin dizisini degistirir.
//
// sizeof tuzagi: fonksiyonda sizeof(dizi) = 8 (pointer boyu). Dizinin boyu
// geri hesaplanamaz; n'i tasi.
//
// const Ogrenci*: "elemanlari degistirmeyecegim". Sadece okuyan fonksiyonda yaz.

namespace s6
{
	void yazdirHepsi(const Ogrenci* dizi, int n)
	{
		cout << "  sizeof(dizi) = " << sizeof(dizi)
		     << ", n * sizeof(Ogrenci) = " << n * sizeof(Ogrenci) << '\n';
		for (int i = 0; i < n; ++i)
			cout << "  " << dizi[i].ogrenciNo << " " << dizi[i].isim
			     << " " << dizi[i].notOrtlama << '\n';
	}

	void notlariArtir(Ogrenci* dizi, int n, double miktar)
	{
		for (int i = 0; i < n; ++i)
			dizi[i].notOrtlama += miktar;
	}

	void demo()
	{
		cout << "\n--- 6. Fonksiyona gecirme ---\n";

		int n = 2;
		Ogrenci* o = new Ogrenci[n]{ {101, "Ali Kaya", 77}, {105, "Kaan Kara", 85.7} };

		yazdirHepsi(o, n);
		notlariArtir(o, n, 5);
		cout << "5 puan eklendi:\n";
		yazdirHepsi(o, n);

		delete[] o;
	}
}

// ----------------------------------------------------------------------------
// 7. GIRDI: cin >>, ignore, getline
// ----------------------------------------------------------------------------
//
// "101" yazip Enter -> tampon: "101\n"
//   cin >> no       "101"i alir, '\n' tamponda KALIR.
//   getline(cin, s) '\n'a kadar okur -> hemen '\n' gorur -> BOS satir.
// Cozum: ikisinin arasina ignore.
//
//   >> sonra >>        ignore GEREKMEZ (>> bastaki bosluk/'\n'i kendi atlar)
//   >> sonra getline   ignore SART
//
//   in.ignore();                                          tek karakter atar
//   in.ignore(numeric_limits<streamsize>::max(), '\n');   satir sonuna kadar atar
// Ikincisi saglam: "101   \n" gibi sonda bosluk varsa tek karakterlik ignore
// bir bosluk atar, getline kalan bosluklari isim sanir.
//
// Demolar cin yerine istringstream kullanir (hazir metin). Ikisi de istream;
// ayni fonksiyona klavyeden cin verilebilir.

namespace s7
{
	void dene(const string& metin, int ignoreTuru, const string& etiket)
	{
		istringstream in(metin);
		int no; string isim;
		in >> no;
		if (ignoreTuru == 1) in.ignore();
		if (ignoreTuru == 2) in.ignore(numeric_limits<streamsize>::max(), '\n');
		getline(in, isim);
		cout << etiket << ": no=" << no << " isim=[" << isim << "]\n";
	}

	void demo()
	{
		cout << "\n--- 7. Girdi ---\n";
		dene("101\nAli Kaya\n",    0, "ignore YOK          ");
		dene("101\nAli Kaya\n",    1, "ignore()            ");
		dene("101   \nAli Kaya\n", 1, "ignore() + bosluk   ");
		dene("101   \nAli Kaya\n", 2, "ignore(max, '\\n')   ");
	}
}

// Bir ogrenci okur (no, isim, not). Basariliysa true.
bool ogrenciOku(istream& in, Ogrenci& o)
{
	in >> o.ogrenciNo;
	in.ignore(numeric_limits<streamsize>::max(), '\n');   // getline'dan once SART
	getline(in, o.isim);
	in >> o.notOrtlama;
	in.ignore(numeric_limits<streamsize>::max(), '\n');   // sonraki okuma icin temizle
	return static_cast<bool>(in);                         // hata yoksa true
}

// ----------------------------------------------------------------------------
// 8. new BASARISIZ OLURSA, n <= 0
// ----------------------------------------------------------------------------
//
// new nullptr DONDURMEZ; bellek yetmezse std::bad_alloc firlatir.
//   "if (o == nullptr)" kontrolu anlamsiz. Kontrol edilecek sey new'den ONCE n.
//
// n < 0 : int -> cok buyuk isaretsiz sayi -> alinamaz -> istisna.
//         (Standart bad_array_new_length der, g++ bad_alloc atti; ikisini de
//         "catch (const bad_alloc&)" yakalar.)
// n = 0 : yasal. Pointer gecerli ama eleman yok. Yine delete[] gerekir.
// "abc" girilirse cin >> n basarisiz olur, n = 0 olur. Kontrol et.
//
// [REFERANS] new (nothrow) T[n]: istisna yerine nullptr dondurur;
// o zaman kontrol ZORUNLU. Yeni kodda duz new yeterli.

namespace s8
{
	int eksiDeger() { return -1; }   // derleyici sabit gormesin diye

	void demo()
	{
		cout << "\n--- 8. new basarisiz olursa ---\n";

		try
		{
			Ogrenci* o = new Ogrenci[eksiDeger()];
			delete[] o;
		}
		catch (const bad_alloc&)
		{
			cout << "n = -1        -> bad_alloc yakalandi\n";
		}

		Ogrenci* sifir = new Ogrenci[0];
		cout << "n = 0         -> pointer " << (sifir ? "nullptr degil" : "nullptr") << '\n';
		delete[] sifir;

		size_t dev = numeric_limits<size_t>::max() / sizeof(Ogrenci) / 2;
		try
		{
			Ogrenci* o = new Ogrenci[dev];
			delete[] o;
		}
		catch (const bad_alloc&)
		{
			cout << "asiri buyuk n -> bad_alloc yakalandi (nullptr DONMEDI)\n";
		}

		Ogrenci* q = new (nothrow) Ogrenci[dev];
		cout << "nothrow ile   -> " << (q ? "pointer dondu" : "nullptr dondu") << '\n';
		delete[] q;
	}
}

// ----------------------------------------------------------------------------
// 9. SAHIPLIK RISKI VE vector
// ----------------------------------------------------------------------------
//
//   Ogrenci* o = new Ogrenci[n];
//   if (hata) return;        // delete[] atlandi -> LEAK
//   delete[] o;
//
// Istisna ya da erken return delete[]'i atlatir. Cozum: silmeyi nesneye
// devret. vector<Ogrenci> kapsam bitince bellegini kendisi geri verir ve
// boyunu kendisi bilir (v.size()). Bu fikrin adi RAII (Checkpoint 5).
// new[] / delete[] mekanizmayi ogretir; gercek kodda ilk tercih vector.

namespace s9
{
	void demo()
	{
		cout << "\n--- 9. vector ---\n";

		vector<Ogrenci> v(3);    // 3 eleman, varsayilan degerli; delete yok
		v[1].isim = "Veli";
		cout << "v.size() = " << v.size() << ", v[1].isim = " << v[1].isim << '\n';
	}   // v burada kendini temizler
}

// ----------------------------------------------------------------------------
// 10. DERS PROGRAMI (HEPSI BIR ARADA)
// ----------------------------------------------------------------------------
//
// Kullanici n verir -> heap'te n ogrenci -> okunur -> yazdirilir -> delete[].
// Dersten farki:
//   - n kontrol edilir; hataliysa new hic cagrilmaz,
//   - her is ayri fonksiyon, hepsi pointer + n alir,
//   - yazdirmada pointer ile dolasma: ++p bir ELEMAN ilerler (15/002),
//   - girdi yarida kesilirse sadece okunanlar yazdirilir.

namespace s10
{
	// Pointer ile dolasma. n = 2 icin bellek:
	//
	//   dizi + 0  -> Ali      (yazdir)
	//   dizi + 1  -> Kaan     (yazdir)
	//   dizi + 2  -> BITIS    (= dizi + n; p buraya gelince dur, ICINE BAKMA)
	//
	// Son eleman dizi + (n-1)'dedir; dizi + n dizinin bittigi yer.
	// "p != dizi + n" = "p henuz dizinin sonuna gelmedi".
	// ++p 1 bayt degil 1 ELEMAN (sizeof(Ogrenci) bayt) ilerler.
	//
	// Ayni dongunun indeksli hali:
	//   i = 0        <->  p = dizi
	//   i < n        <->  p != dizi + n
	//   ++i          <->  ++p
	//   dizi[i].isim <->  p->isim      (dizi[i] NESNE -> nokta, p ADRES -> ok)
	void yazdir(const Ogrenci* dizi, int n)                // const: sadece okur, degistiremez
	{
		cout << " Ogrenci Bilgileri:\n";
		for (const Ogrenci* p = dizi;                      // p ilk ogrencinin adresiyle baslar
		     p != dizi + n;                                // sona (dizi + n) gelmediyse devam
		     ++p)                                          // p bir sonraki ogrenciye kayar
			cout << " " << p->ogrenciNo << " " << p->isim   // p adres oldugu icin -> kullanilir
			     << " " << p->notOrtlama << '\n';
	}

	double ortalama(const Ogrenci* dizi, int n)
	{
		if (n <= 0) return 0.0;                            // 0'a bolmeyi engelle
		double toplam = 0;
		for (int i = 0; i < n; ++i)
			toplam += dizi[i].notOrtlama;                  // dizi[i] nesne -> nokta
		return toplam / n;
	}

	void program(istream& in)                              // klavyeden: program(cin);
	{
		int n = 0;
		cout << " Kac ogrenci kaydedilecek: ";
		if (!(in >> n) || n <= 0)                          // okuma basarisiz ya da n gecersiz
		{
			cout << "\n Gecersiz sayi, program bitti.\n";
			return;                                        // new'den ONCE cikiyoruz: leak yok
		}
		in.ignore(numeric_limits<streamsize>::max(), '\n'); // n'den kalan '\n'i at

		Ogrenci* ogrenciler = new Ogrenci[n];              // heap'te n ogrenci, varsayilan degerli

		int okunan = 0;                                    // basariyla okunan ogrenci sayisi
		while (okunan < n && ogrenciOku(in, ogrenciler[okunan])) // yer var VE okuma basarili
			++okunan;                                      // ise bir sonrakine gec

		cout << '\n';
		yazdir(ogrenciler, okunan);                        // n degil okunan: bos olanlari yazma
		cout << " Ortalama: " << ortalama(ogrenciler, okunan) << '\n';

		delete[] ogrenciler;                               // new[] <-> delete[]
		ogrenciler = nullptr;                              // dangling kalmasin
	}

	void demo()
	{
		cout << "\n--- 10. Ders programi ---\n";

		istringstream tam("2\n101\nAli Kaya\n77\n105\nKaan Kara\n85.7\n");
		program(tam);                                      // 2 ogrenci, tam

		cout << "\n[3 denildi, 1 ogrenci girildi]\n";
		istringstream eksik("3\n101\nAli Kaya\n77\n");
		program(eksik);                                    // okunan = 1, sadece Ali yazilir

		cout << "\n[gecersiz girdi]\n";
		istringstream gecersiz("abc\n");
		program(gecersiz);                                 // in >> n basarisiz, new cagrilmaz
	}
}

int main()
{
	s2::demo();
	s3::demo();
	s4::demo();
	s5::demo();
	s6::demo();
	s7::demo();
	s8::demo();
	s9::demo();
	s10::demo();
}

// COMPILE: g++ -std=c++17 -Wall -Wextra structarray.cpp -o program
