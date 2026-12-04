// ============================================================================
// STRUCT DIZISI + POINTER: new Ogrenci[n] / delete[]   (heap'te struct dizisi)
// ============================================================================
//
// 0. HARITA VE OKUMA ROTASI
//
//   1. [ANLA]      Kavram ciftleri: new vs new[], tek nesne vs dizi, stack vs heap dizi
//   2. [CEKIRDEK]  new Ogrenci[n]: ne olur, baslangic degerleri, ardisik bellek
//   3. [CEKIRDEK]  Eleman erisimi: o[i].x ile (o+i)->x ve nokta/ok kurali
//   4. [ANLA]      Bellek resmi: stack'te pointer, heap'te blok, string'in kendi bellegi
//   5. [CEKIRDEK]  delete[]: eslesme kurali ve yikici (destructor) sayisi
//   6. [CEKIRDEK]  Fonksiyonlara gecirme: pointer + n, sizeof tuzagi, const
//   7. [CEKIRDEK]  Girdi: cin >>, ignore, getline (hangi ignore gerekli?)
//   8. [CEKIRDEK: 8.1-8.2 | REFERANS: 8.3]  new basarisiz olursa, n <= 0, nothrow
//   9. [ANLA]      Sahiplik riski ve modern karsilik: vector
//  10. [CEKIRDEK]  Ders programinin bastan kurulmus hali (hepsi bir arada)
//
//   OKUMA ROTASI
//   - 1. gecis: [CEKIRDEK] zinciri (2, 3, 5, 6, 7, 8.1-8.2, 10). Kod yazmak
//     icin bu kadari yeter; burada durabilirsin.
//   - 2. gecis: [ANLA] zinciri (1, 4, 9). Bir kere oku, anla, ezberleme.
//   - Ezberlenmez: [REFERANS] (8.3: nothrow).
//   - Unutursan sunlari tut:
//       a) new T[n] ile alinan blok delete[] ile geri verilir. Tek eleman bile olsa.
//       b) p[i] bir NESNEdir (nokta), p+i bir ADRESTIR (ok). Ikisini karistirma.
//       c) Fonksiyon dizinin boyunu bilmez: pointer'in yaninda n de gonder.
//   - Takilirsan: okumayi birak, 5 satirlik kod yaz, derleyicinin mesajini oku.
//
//   Onceki derslerle baglanti:
//     15/002  dizi-pointer iliskisi (decay, p+1 = bir eleman ilerler)
//     16/001  new / delete / delete[] temelleri
//     16/003  bellek hatalari (leak, double delete, delete vs delete[])
//     18/06   struct dizisinin fonksiyona gonderilmesi (size ayri parametre)
//     18/07   struct pointer: . ve ->, nullptr, const Ogrenci*
//
// ============================================================================

#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <new>
#include <vector>
#include <cstddef>
#include <cstdint>
using namespace std;

// Dersin struct'i. Uc alanin hepsinde varsayilan deger / bos string var.
struct Ogrenci
{
	int ogrenciNo = 0;
	string isim;
	double notOrtlama = 0;
};

// Varsayilan degeri OLMAYAN struct (bolum 2'deki tuzak icin).
struct Nokta
{
	int x;
	int y;
};

// ----------------------------------------------------------------------------
// 1. KAVRAM CIFTLERI  [ANLA]
// ----------------------------------------------------------------------------
//
// Cift 1: new Ogrenci   vs   new Ogrenci[n]
//   new Ogrenci      -> heap'te TEK bir Ogrenci nesnesi. Geri ver: delete p;
//   new Ogrenci[n]   -> heap'te yan yana n tane Ogrenci. Geri ver: delete[] p;
//   Iki durumda da donen sey Ogrenci* tipindedir. Pointer'in tipine bakarak
//   "bu tek mi, dizi mi?" ayirt EDILEMEZ. Hangisi oldugunu SEN bilirsin ve
//   delete / delete[] secimini ona gore yaparsin.
//
// Cift 2: stack dizisi   vs   heap dizisi
//   Ogrenci s[5];            boyut DERLEME ZAMANINDA sabit; stack'te; kendi kendine biter.
//   new Ogrenci[n];          boyut CALISMA ZAMANINDA belli olur; heap'te; sen silersin.
//   "Ogrenci s[n];" (n degisken) standart C++ degildir. g++ bunu uzanti olarak
//   kabul edebilir, Visual Studio (MSVC) reddeder. Boyutu kullanici
//   belirleyecekse yol new[] (ya da bolum 9'daki vector) olur.
//     g++ -pedantic ile:  warning: ISO C++ forbids variable length array 'arr' [-Wvla]
//
// Cift 3: dizinin adi   vs   dizinin boyu
//   Ogrenci* o = new Ogrenci[n];  -> o sadece ILK elemanin adresini tutar.
//   Eleman sayisi pointer'in icinde YOKTUR. n'i sen ayri bir degiskende saklarsin.
//   (Bolum 6 bunun sonucunu gosterir.)

// ----------------------------------------------------------------------------
// 2. new Ogrenci[n]  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// new Ogrenci[n] su isleri yapar:
//   1) heap'ten n * sizeof(Ogrenci) bayt'lik TEK ardisik blok ayirir,
//   2) bloktaki her elemani sirayla olusturur (constructor calisir),
//   3) ilk elemanin adresini Ogrenci* olarak verir.
//
// Constructor calistigi icin varsayilan degerler (ogrenciNo = 0, notOrtlama = 0,
// isim bos string) HER ELEMANDA gecerlidir. Boylece "doldurmadan okudum" hatasi
// zararsiz bir 0 / bos string verir.
//
// Tuzak: Nokta gibi varsayilan degeri olmayan bir struct'ta durum farklidir.
//   new Nokta[3]     -> x ve y BELIRSIZ (copluk). Okumak undefined behavior.
//   new Nokta[3]()   -> hepsi 0.   (ayni sey: new Nokta[3]{})
//   Kural: yeni alinan bellegi doldurmadan okuma; emin degilsen {} ile sifirla.

namespace s2
{
	// Iki adres ayni mi? (karsilastirmayi parametreler uzerinden yaptiriyoruz)
	bool ayniAdres(const Ogrenci* a, const Ogrenci* b) { return a == b; }

	void demo()
	{
		cout << "\n--- 2. new Ogrenci[n] ---\n";

		int n = 3;
		Ogrenci* o = new Ogrenci[n];

		cout << "Doldurmadan once:\n";
		for (int i = 0; i < n; ++i)
			cout << "  [" << i << "] no=" << o[i].ogrenciNo
			     << " isim=[" << o[i].isim << "] not=" << o[i].notOrtlama << '\n';

		o[0].ogrenciNo = 101; o[0].isim = "Ali Kaya";  o[0].notOrtlama = 77;
		o[1].ogrenciNo = 105; o[1].isim = "Kaan Kara"; o[1].notOrtlama = 85.7;

		// Ardisik bellek: komsu iki eleman arasindaki bayt farki sizeof(Ogrenci).
		const char* a0 = reinterpret_cast<const char*>(&o[0]);
		const char* a1 = reinterpret_cast<const char*>(&o[1]);
		cout << "sizeof(Ogrenci) = " << sizeof(Ogrenci)
		     << ", &o[1] - &o[0] = " << (a1 - a0) << " bayt\n";
		int k = 1;
		cout << "(o + k) ve &o[k] ayni adres mi? (k = 1) " << (ayniAdres(o + k, &o[k]) ? "evet" : "hayir") << '\n';

		delete[] o;

		// Baslangic degerlerini baslangicta vermek: kisa liste, kalanlar varsayilan.
		Ogrenci* l = new Ogrenci[3]{ {1, "Ali", 80.0}, {2, "Veli", 70.5} };
		cout << "Liste ile: " << l[0].isim << ", " << l[1].isim
		     << ", ucuncu eleman no=" << l[2].ogrenciNo << '\n';
		delete[] l;

		// Varsayilan degeri olmayan struct: () / {} sifirlar.
		Nokta* np = new Nokta[3]{};
		cout << "Nokta{} ile: x=" << np[0].x << " y=" << np[0].y << '\n';
		// Nokta* kotu = new Nokta[3];   // x, y belirsiz; OKUMA.
		delete[] np;
	}
}

// ----------------------------------------------------------------------------
// 3. ELEMAN ERISIMI: NOKTA MI, OK MU?  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Ogrenci* o = new Ogrenci[n];
//
//   o[i]        -> i. elemanin KENDISI (bir Ogrenci nesnesi)    -> o[i].isim
//   o + i       -> i. elemanin ADRESI (bir Ogrenci*)             -> (o + i)->isim
//   *(o + i)    -> o[i] ile ayni sey (o[i] tam olarak budur)     -> (*(o + i)).isim
//   o->isim     -> (*o).isim, yani 0. eleman (o[0].isim)
//
// Kural (tek cumle): "." nesneye, "->" adrese uygulanir.
// [] isaretcinin icinden gectigi icin (o[i] = *(o+i)) sonucu zaten NESNEdir.
// Bu yuzden dizi + [] ile "->" kullanilmaz.
//
//   HATA (g++):   cout << o[0]->isim;
//     error: base operand of '->' has non-pointer type 'Ogrenci'
//   HATA (g++):   Ogrenci* p = o;  cout << p.isim;
//     error: request for member 'isim' in 'p', which is of pointer type
//     'Ogrenci*' (maybe you meant to use '->' ?)
//
// Hangisini kullanmali? o[i].alan okunakli ve dizi mantigini gosterir; cogu
// zaman bu yazilir. (o + i)-> daha cok bir pointer'i elinde dolastirirken
// ("Ogrenci* p = o + 2;" gibi) gerekir.

namespace s3
{
	void demo()
	{
		cout << "\n--- 3. Eleman erisimi ---\n";

		Ogrenci* o = new Ogrenci[3];
		o[0].isim = "Ali";
		o[1].isim = "Veli";
		o[2].isim = "Ayse";

		cout << "o[1].isim          = " << o[1].isim << '\n';
		cout << "(o + 1)->isim      = " << (o + 1)->isim << '\n';
		cout << "(*(o + 1)).isim    = " << (*(o + 1)).isim << '\n';
		cout << "o->isim (0. eleman)= " << o->isim << '\n';

		Ogrenci* p = o + 2;               // p artik 2. elemani gosteriyor
		cout << "p = o + 2 ; p->isim = " << p->isim << '\n';
		p->isim = "Zeynep";               // p uzerinden yazinca dizi degisir
		cout << "o[2].isim sonra     = " << o[2].isim << '\n';

		delete[] o;
	}
}

// ----------------------------------------------------------------------------
// 4. BELLEK RESMI  [ANLA]
// ----------------------------------------------------------------------------
//
//   STACK                         HEAP
//   +-----------+                 +----------+----------+----------+
//   | o  ------>|---------------> | Ogrenci0 | Ogrenci1 | Ogrenci2 |   <- tek blok
//   +-----------+                 +----------+----------+----------+
//   (pointer: 8 bayt, x64)          her biri: no, isim (string), not
//
//   o (pointer degiskeni) stack'tedir ve fonksiyon bitince kendiliginden gider.
//   Gosterdigi blok heap'tedir ve delete[] gelene kadar yasar. Ikisinin omru
//   AYRIDIR (16/001 ve 17/01'deki scope vs lifetime ayrimi).
//
// Ikinci katman: Ogrenci icindeki string'in kendi bellegi.
//   string, harflerini nasil saklar? Kisa metinler (tipik olarak 15 karaktere
//   kadar) string nesnesinin ICINDE durur (small string optimization); uzun
//   metinler icin string ayri bir heap blogu alir. Yani uzun isimli bir
//   Ogrenci dizisinde heap'te IKI katman vardir: Ogrenci blogu + her uzun
//   isim icin ayri blok. delete[] bu ikinci katmani da temizler, cunku her
//   elemanin destructor'unu calistirir ve string destructor'u kendi blogunu
//   geri verir (bolum 5). Elle "isimleri tek tek sil" gibi bir sey yazmazsin.

namespace s4
{
	// isim harfleri Ogrenci nesnesinin bayt araligina mi dusuyor?
	bool isimNesneIcinde(const Ogrenci& s)
	{
		uintptr_t bas   = reinterpret_cast<uintptr_t>(&s);
		uintptr_t son   = bas + sizeof(Ogrenci);
		uintptr_t harfs = reinterpret_cast<uintptr_t>(s.isim.data());
		return harfs >= bas && harfs < son;
	}

	void demo()
	{
		cout << "\n--- 4. Bellek resmi ---\n";

		Ogrenci* o = new Ogrenci[2];
		o[0].isim = "Ali";
		o[1].isim = "Cok uzun bir ogrenci ismi: Mehmet Emin Yildirim Oglu";

		cout << "kisa isim harfleri nesnenin  " << (isimNesneIcinde(o[0]) ? "ICINDE" : "DISINDA (ayri heap blogu)") << '\n';
		cout << "uzun isim harfleri nesnenin  " << (isimNesneIcinde(o[1]) ? "ICINDE" : "DISINDA (ayri heap blogu)") << '\n';

		delete[] o;   // iki ismin ayri blogu da burada geri verilir
	}
}

// ----------------------------------------------------------------------------
// 5. delete[]  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Eslesme kurali:
//   new T      <->  delete p
//   new T[n]   <->  delete[] p        (n = 1 olsa bile!)
//
// Neden ayri? delete[] su isi yapar: blokta kac eleman oldugunu (calisma
// zamani bunu bir yerde tutar) bulur, HER elemanin destructor'unu calistirir,
// sonra blogu geri verir. Duz "delete p" yalniz tek nesne bekler; dizi uzerinde
// kullanilirsa sonuc undefined behavior'dur (yalniz ilk elemanin destructor'u
// calisabilir, blok yanlis adresle geri verilebilir).
//
//   Derleyici bunu hata saymaz, ama g++ yeni surumlerde uyarir:
//     warning: 'void operator delete(void*, std::size_t)' called on pointer
//     returned from a mismatched allocation function [-Wmismatched-new-delete]
//   Her derleyici uyarmaz; bu bir sigorta degil, kuraldir.
//
// Bos pointer: delete[] nullptr gecerli ve hicbir sey yapmaz.
// Cift silme (double delete) ve silinmis dizi uzerinden erisim (dangling):
// 16/003'teki kurallar aynen gecerlidir; silince p = nullptr yapmak alisanlik.

namespace s5
{
	int olusan = 0;
	int yokOlan = 0;

	struct Iz
	{
		Iz()  { ++olusan; }
		~Iz() { ++yokOlan; }
	};

	void demo()
	{
		cout << "\n--- 5. delete[] ---\n";

		Iz* d = new Iz[4];
		cout << "new Iz[4]  sonrasi: olusan=" << olusan << " yokOlan=" << yokOlan << '\n';
		delete[] d;
		cout << "delete[] sonrasi:   olusan=" << olusan << " yokOlan=" << yokOlan << '\n';
		// delete d;   // YANLIS: dizi icin delete. Undefined behavior; calistirma.

		Ogrenci* bos = nullptr;
		delete[] bos;   // guvenli, bir sey yapmaz
		cout << "delete[] nullptr: sorun yok\n";
	}
}

// ----------------------------------------------------------------------------
// 6. FONKSIYONLARA GECIRME  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Heap dizisi fonksiyona IKI parametreyle gider: adres + eleman sayisi.
//
//   void yazdirHepsi(const Ogrenci* dizi, int n);       // sadece okur
//   void notlariArtir(Ogrenci* dizi, int n, double m);  // yazar
//
// Kopyalanan sey pointer'dir (8 bayt); n tane Ogrenci kopyalanmaz. Fonksiyon
// ayni heap blogu uzerinde calisir; bu yuzden notlariArtir cagiran taraftaki
// diziyi degistirir (18/06'daki "size" parametresinin ayni sebebi).
//
// sizeof tuzagi: fonksiyonun icinde sizeof(dizi) pointer'in boyunu verir
// (8), dizinin boyunu degil. n * sizeof(Ogrenci) de gercek bayt sayisidir.
// Boyu geri hesaplamanin yolu yoktur; n'i tasi.
//
// const Ogrenci* : "ben bu elemanlari degistirmeyecegim" sozu. Yazdiran
// fonksiyonlara hep bunu yaz; yanlislikla yazarsan derleyici durdurur.

namespace s6
{
	void yazdirHepsi(const Ogrenci* dizi, int n)
	{
		cout << "  sizeof(dizi) fonksiyonda = " << sizeof(dizi)
		     << " (pointer boyu), n * sizeof(Ogrenci) = " << n * sizeof(Ogrenci) << '\n';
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
		cout << "\n--- 6. Fonksiyonlara gecirme ---\n";

		int n = 2;
		Ogrenci* o = new Ogrenci[n];
		o[0].ogrenciNo = 101; o[0].isim = "Ali Kaya";  o[0].notOrtlama = 77;
		o[1].ogrenciNo = 105; o[1].isim = "Kaan Kara"; o[1].notOrtlama = 85.7;

		yazdirHepsi(o, n);
		notlariArtir(o, n, 5);
		cout << "5 puan eklendikten sonra:\n";
		yazdirHepsi(o, n);

		delete[] o;
	}
}

// ----------------------------------------------------------------------------
// 7. GIRDI: cin >>, ignore, getline  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Mekanizma: klavyeden "101" yazip Enter'a basinca tampona "101\n" gelir.
//   cin >> sayi    sadece "101"i alir; '\n' tamponda KALIR.
//   getline(cin, s)  '\n'a kadar okur; tamponda hemen '\n' bulursa BOS satir okur.
// Yani "sayi oku, sonra getline" siralamasinda araya ignore gerekir.
//   Yalniz ">>" ile ">>" arka arkaya gelirse ignore GEREKMEZ: ">>" bastaki
//   bosluk ve satir sonlarini kendisi atlar. (Derste n'den sonraki ilk
//   ignore bu yuzden aslinda gereksizdir; ogrenciNo'dan sonraki ise sarttir.)
//
// ignore() cesitleri:
//   in.ignore();                                   tek karakter atar
//   in.ignore(numeric_limits<streamsize>::max(), '\n');  satir sonuna kadar atar
// Ikincisi daha saglamdir: "101   \n" gibi sonda bosluk varsa tek karakterlik
// ignore() yalniz bir boslugu atar; getline kalan bosluklari "isim" diye okur
// ve gercek isim bir sonraki satirda kalir.
//
// Burada okuma fonksiyonu istream& alir. cin de bir istream'dir; demoda
// klavye yerine hazir bir metin (istringstream) veriyoruz ki dosya kendi kendine
// calissin. Klavyeden ayni fonksiyona cin gecer.

namespace s7
{
	void tuzakDemo()
	{
		cout << "\n--- 7. Girdi: ignore tuzagi ---\n";

		{
			istringstream in("101\nAli Kaya\n");
			int no; string isim;
			in >> no;
			getline(in, isim);   // '\n' tamponda: bos satir okur
			cout << "ignore YOK        : no=" << no << " isim=[" << isim << "]\n";
		}
		{
			istringstream in("101\nAli Kaya\n");
			int no; string isim;
			in >> no;
			in.ignore();
			getline(in, isim);
			cout << "ignore()          : no=" << no << " isim=[" << isim << "]\n";
		}
		{
			istringstream in("101   \nAli Kaya\n");
			int no; string isim;
			in >> no;
			in.ignore();         // yalniz bir bosluk atildi, kalan bosluklar isim sanilir
			getline(in, isim);
			cout << "ignore() + bosluk : no=" << no << " isim=[" << isim << "]\n";
		}
		{
			istringstream in("101   \nAli Kaya\n");
			int no; string isim;
			in >> no;
			in.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(in, isim);
			cout << "ignore(max,'\\n')   : no=" << no << " isim=[" << isim << "]\n";
		}
	}
}

// Bir ogrenciyi okur; basarili olursa true. Derstekiyle ayni sira: no, isim, not.
bool ogrenciOku(istream& in, Ogrenci& o)
{
	in >> o.ogrenciNo;
	in.ignore(numeric_limits<streamsize>::max(), '\n');   // getline'dan once sart
	getline(in, o.isim);
	in >> o.notOrtlama;
	in.ignore(numeric_limits<streamsize>::max(), '\n');   // sonraki okumaya temiz birak
	return static_cast<bool>(in);                         // hata bayragi kalkmamissa true
}

// ----------------------------------------------------------------------------
// 8. new BASARISIZ OLURSA, n <= 0  [CEKIRDEK: 8.1-8.2 | REFERANS: 8.3]
// ----------------------------------------------------------------------------
//
// 8.1  new nullptr dondurmez, istisna firlatir.
//   Bellek yetmezse new std::bad_alloc firlatir; program yakalamazsa sonlanir.
//   Bu yuzden "Ogrenci* o = new Ogrenci[n]; if (o == nullptr) ..." kontrolu
//   isimsizdir: o hicbir zaman nullptr olmaz (nothrow haric, 8.3). Kontrol
//   edilmesi gereken sey new'den ONCE n'dir.
//
// 8.2  n'i kullanmadan once denetle.
//   n < 0 : new Ogrenci[n] negatif sayiyi cok buyuk bir isaretsiz sayiya
//           cevirir; bu kadar bellek alinamaz, istisna firlar. Standart
//           std::bad_array_new_length ister (bad_alloc'un alt sinifi);
//           g++ burada duz std::bad_alloc firlatti. Her iki durumda
//           "catch (const bad_alloc&)" yakalar; alt sinifa degil buna guven.
//   n = 0 : yasaldir; donen pointer gecerlidir, gosterdigi yerde eleman yoktur.
//           Yine de delete[] ile geri verilmelidir.
//   cin hatasi: "abc" yazilirsa cin >> n basarisiz olur ve n'e 0 yazilir;
//           basarisizligi kontrol etmeden devam etmek kotu bir alisanliktir.
//
// 8.3 [REFERANS] new (std::nothrow) Ogrenci[n]
//   Istisna yerine nullptr dondurur. Ancak new(nothrow) donusu kontrol
//   edilmek ZORUNDADIR. Istisna kullanilmayan kod tabanlarinda gorulur; yeni
//   yazdigin kodda varsayilan new yeterlidir.

namespace s8
{
	int eksiDeger() { return -1; }   // derleyici sabit oldugunu gormesin diye fonksiyon

	void demo()
	{
		cout << "\n--- 8. new basarisiz olursa ---\n";

		// 8.2 n < 0
		try
		{
			int n = eksiDeger();
			Ogrenci* o = new Ogrenci[n];
			delete[] o;
			cout << "negatif n kabul edildi (beklenmiyordu)\n";
		}
		catch (const bad_alloc&)
		{
			cout << "n = -1  -> bad_alloc yakalandi (new istisna firlatti)\n";
		}

		// 8.2 n = 0
		Ogrenci* sifir = new Ogrenci[0];
		cout << "n = 0   -> new basarili, pointer " << (sifir != nullptr ? "nullptr degil" : "nullptr") << '\n';
		delete[] sifir;

		// 8.1 asiri buyuk n
		size_t dev = numeric_limits<size_t>::max() / sizeof(Ogrenci) / 2;
		try
		{
			Ogrenci* o = new Ogrenci[dev];
			delete[] o;
			cout << "dev dizi alindi (beklenmiyordu)\n";
		}
		catch (const bad_alloc&)
		{
			cout << "asiri buyuk n -> bad_alloc yakalandi (o nullptr OLMADI, istisna firladi)\n";
		}

		// 8.3 [REFERANS]
		Ogrenci* q = new (nothrow) Ogrenci[dev];
		cout << "nothrow ile  -> " << (q == nullptr ? "nullptr dondu" : "pointer dondu") << '\n';
		delete[] q;
	}
}

// ----------------------------------------------------------------------------
// 9. SAHIPLIK RISKI VE MODERN KARSILIK  [ANLA]
// ----------------------------------------------------------------------------
//
// new[] ... delete[] arasinda bir seyin ISTISNA firlatmasi ya da erken
// return yazilmasi demektir ki delete[] atlanir: bellek sizar (leak).
//
//   Ogrenci* o = new Ogrenci[n];
//   if (hataVar) return;          // delete[] atlandi -> leak
//   ...
//   delete[] o;
//
// Boyle bir kod hatasini kural ile onlemeye calisirsin ("her cikis yolunda
// delete[] yaz"). Profesyonel yol, silme isini nesneye devretmektir:
// std::vector<Ogrenci> kapsam bitince (istisna ya da return dahil) kendi
// bellegini kendisi geri verir. Boyutunu da kendisi bilir (v.size()).
//
//   vector<Ogrenci> v(n);         // n elemanli, varsayilan degerli; delete yok
//
// Bu "RAII" fikridir (kaynagin omru nesnenin omruna baglanir); constructor /
// destructor ve istisnalar islenince kendi basina bir konu olarak gelecek
// (Checkpoint 5: RAII, unique_ptr). Simdilik yeter: ham new[] / delete[]
// dersin konusudur ve mekanizmayi gosterir; vector uretim kodunda ilk tercihtir.

namespace s9
{
	void demo()
	{
		cout << "\n--- 9. vector karsiligi ---\n";

		int n = 3;
		vector<Ogrenci> v(n);
		v[0].isim = "Ali";
		v[1].isim = "Veli";
		v[2].isim = "Ayse";

		cout << "v.size() = " << v.size() << ", v[1].isim = " << v[1].isim << '\n';
		cout << "(delete yazmadik; v kapsam bitince kendini temizler)\n";
	}
}

// ----------------------------------------------------------------------------
// 10. DERS PROGRAMININ BASTAN KURULMUS HALI  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Dersin programi: kullanici n verir, heap'te n ogrenci olusur, bilgiler
// girilir, yazdirilir, delete[] ile silinir. Burada ayni akis; farklar:
//   - n denetlenir, hatali girdide new hic cagrilmaz,
//   - okuma, yazdirma, ortalama ayri fonksiyonlardir (her biri pointer + n alir),
//   - yazdirmada pointer ile dolasma (for (p = o; p != o + n; ++p)) gosterilir;
//     p++ bir eleman (sizeof(Ogrenci) bayt) ilerler (15/002),
//   - okuma yarida kesilirse yalniz okunan kadari yazdirilir.

namespace s10
{
	void yazdir(const Ogrenci* dizi, int n)
	{
		cout << "\n Ogrenci Bilgileri :\n";
		for (const Ogrenci* p = dizi; p != dizi + n; ++p)
			cout << p->ogrenciNo << " " << p->isim << " " << p->notOrtlama << '\n';
	}

	double ortalama(const Ogrenci* dizi, int n)
	{
		if (n <= 0) return 0.0;
		double toplam = 0;
		for (int i = 0; i < n; ++i)
			toplam += dizi[i].notOrtlama;
		return toplam / n;
	}

	// Klavyeden calistirmak icin: program(cin);
	void program(istream& in)
	{
		int n = 0;
		cout << " Kac ogrenci kaydedilecek :";
		if (!(in >> n) || n <= 0)
		{
			cout << "\n Gecersiz sayi, program bitti.\n";
			return;
		}
		in.ignore(numeric_limits<streamsize>::max(), '\n');

		Ogrenci* ogrenciler = new Ogrenci[n];   // heap'te n elemanli dizi

		int okunan = 0;
		for (; okunan < n; ++okunan)
			if (!ogrenciOku(in, ogrenciler[okunan]))
				break;

		yazdir(ogrenciler, okunan);
		cout << " Ortalama: " << ortalama(ogrenciler, okunan) << '\n';

		delete[] ogrenciler;                    // new[] <-> delete[]
		ogrenciler = nullptr;
	}

	void demo()
	{
		cout << "\n--- 10. Ders programi ---\n";

		// Klavye yerine hazir girdi: 2 ogrenci, tam.
		istringstream tam("2\n101\nAli Kaya\n77\n105\nKaan Kara\n85.7\n");
		program(tam);

		// Girdi yarida kesilirse: 3 denildi, 1 ogrenci verildi.
		cout << "\n[3 ogrenci denildi, yalniz 1 ogrenci girildi]";
		istringstream eksik("3\n101\nAli Kaya\n77\n");
		program(eksik);

		// Gecersiz n.
		istringstream gecersiz("abc\n");
		program(gecersiz);
	}
}

int main()
{
	s2::demo();
	s3::demo();
	s4::demo();
	s5::demo();
	s6::demo();
	s7::tuzakDemo();
	s8::demo();
	s9::demo();
	s10::demo();
}

// COMPILE: g++ -std=c++17 -Wall -Wextra structarray.cpp -o program
