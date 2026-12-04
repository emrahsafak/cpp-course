// ============================================================================
// STRUCT KOPYALAMA: "=" KOPYALAR, PAYLASMAK ICIN & YA DA * GEREKIR
// ============================================================================
//
// 0. HARITA VE OKUMA ROTASI
//
//   1. [ANLA]      Kavram ciftleri: kopya vs paylasim, deger vs referans vs pointer
//   2. [CEKIRDEK]  Quiz programi, satir satir durum tablosu
//   3. [CEKIRDEK]  "Ogrenci b = a;" gercekte ne yapar? (alan alan kopya)
//   4. [CEKIRDEK]  Paylasim: referans ve pointer ile ayni program
//   5. [CEKIRDEK]  Fonksiyon parametresi: deger / referans / const referans
//   6. [CEKIRDEK]  Iz surme alistirmalari (cevaplari calistirarak dogrulanir)
//   7. [REFERANS]  Derleyicinin bu konuda verdigi hatalar
//
//   OKUMA ROTASI
//   - 1. gecis: [CEKIRDEK] zinciri (2, 3, 4, 5, 6). Kod yazmak ve quiz
//     cozmek icin bu kadari yeter.
//   - 2. gecis: [ANLA] (1). Bir kere oku, ezberleme.
//   - Ezberlenmez: [REFERANS] (7).
//   - Unutursan sunu tut:
//       a) Duz "=" HER ZAMAN yeni bir nesne uretip alanlari kopyalar.
//       b) Paylasim sadece & (referans) ya da * (pointer) yazinca olur.
//       c) Fonksiyona "Ogrenci ogr" yazarsan fonksiyon KOPYA ile calisir.
//   - Takilirsan: okumayi birak, durum tablosunu kagita ciz, her satirdan
//     sonra a ve b'nin icini yaz.
//
//   Onceki derslerle baglanti:
//     18/05  fonksiyonda deger / referans (Ogrenci &ogr)
//     18/07  struct pointer (. ve ->), const Ogrenci*
//     15/001 retarget vs write-through, value vs pointer vs reference
//   Sonraki konu: struct icinde pointer varsa "=" kopyasi ne olur (deep copy /
//   shallow copy). Bu dosyada struct'in icinde pointer YOKTUR; mekanizmayi
//   once temiz haliyle oturtuyoruz.
//
// ============================================================================

#include <iostream>
#include <string>
using namespace std;

struct Ogrenci
{
	int ogrenciNo;
	string isim;
};

// ----------------------------------------------------------------------------
// 1. KAVRAM CIFTLERI  [ANLA]
// ----------------------------------------------------------------------------
//
// Cift 1: KOPYA vs PAYLASIM
//   Kopya    : iki AYRI nesne var; birini degistirmek digerini etkilemez.
//   Paylasim : tek nesne, iki ISIM (ya da bir isim + bir adres); biri uzerinden
//              yapilan degisiklik digerinden de gorunur.
//
// Cift 2: DEGER vs REFERANS vs POINTER  (hepsi ayni struct icin)
//   Ogrenci  b = a;    deger     -> yeni nesne, kopya
//   Ogrenci& r = a;    referans  -> a'nin ikinci adi (yeni nesne YOK)
//   Ogrenci* p = &a;   pointer   -> a'nin ADRESINI tutan ayri bir degisken
//
// C# paraleli (sadece bu konuda): C#'ta "class" referans tipidir, "b = a" iki
// degiskeni ayni nesneye baglar (paylasim). C#'ta "struct" deger tipidir,
// "b = a" kopyalar. C++'ta struct da class da DEGER tipidir: duz "=" ikisinde de
// kopyalar. Paylasim istiyorsan C#'taki gibi tipin kendisi karar vermez;
// SEN yazarsin: & ya da *. Bu fark, C#'tan gelen birinin en cok yanildigi yerdir.

// ----------------------------------------------------------------------------
// 2. QUIZ PROGRAMI  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Soru: asagidaki kodun ciktisi nedir? (Cevap: 101 Ahmet / 102 Mehmet)
//
// Her satirdan sonra durum:
//
//   satir                                   | ogrenci1        | ogrenci2
//   ----------------------------------------+-----------------+----------------
//   Ogrenci ogrenci1 = {101, "Ahmet"};      | 101, "Ahmet"    | (yok)
//   Ogrenci ogrenci2 = ogrenci1;            | 101, "Ahmet"    | 101, "Ahmet"   <- KOPYA
//   ogrenci2.ogrenciNo = 102;               | 101, "Ahmet"    | 102, "Ahmet"
//   ogrenci2.isim = "Mehmet";               | 101, "Ahmet"    | 102, "Mehmet"
//   bilgileriYazdir(ogrenci1);              | (kopya okunur)  | yazar: 101 Ahmet
//   bilgileriYazdir(ogrenci2);              | (kopya okunur)  | yazar: 102 Mehmet
//
// Ikinci satirdan sonra iki nesne AYRIDIR. Bundan sonraki hicbir atama
// ogrenci1'i etkilemez. "Hepsi Mehmet olur" cevabi, ikinci satirin paylasim
// yaptigini varsayar; yaptigi sey kopyadir.

namespace s2
{
	void bilgileriYazdir(Ogrenci ogr)   // deger: parametre bir KOPYA
	{
		cout << "Ogrenci No: " << ogr.ogrenciNo << ", Isim: " << ogr.isim << endl;
	}

	void demo()
	{
		cout << "\n--- 2. Quiz programi ---\n";

		Ogrenci ogrenci1 = {101, "Ahmet"};
		Ogrenci ogrenci2 = ogrenci1;

		ogrenci2.ogrenciNo = 102;
		ogrenci2.isim = "Mehmet";

		bilgileriYazdir(ogrenci1);
		bilgileriYazdir(ogrenci2);
	}
}

// ----------------------------------------------------------------------------
// 3. "Ogrenci b = a;" GERCEKTE NE YAPAR?  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Derleyici struct icin kendiliginden bir kopya yontemi (copy constructor)
// uretir. Bu yontem struct'in HER ALANINI, o alanin KENDI kopyalama kuraliyla
// kopyalar:
//   int alan    -> degeri kopyalanir,
//   string alan -> string'in kendi kopya kurali calisir: kendine ait YENI bir
//                  harf bellegi alir ve harfleri oraya kopyalar. Iki string
//                  ayni harf bloguna bakmaz.
//
// Ispat 1 (adresler): a ve b'nin ve iki string'in harf bellekleri farklidir.
// Ispat 2 (sayac): kendi kopya kuralini yazdigimiz bir alan tipi sayac tutar;
//   struct kopyalaninca bu alanin kopya kurali calisir, yani kopya
//   gercekten "alan alan" yapilir.
//
// Not: "Ogrenci b = a;" (olusturma, copy constructor) ile "b = a;" (var olan
// nesneye atama, copy assignment) farkli mekanizmalardir; bu struct icin sonuc
// ayni olur: b, a'nin bagimsiz bir kopyasi.

namespace s3
{
	int kopyaSayaci = 0;

	struct Iz
	{
		int deger = 0;
		Iz() = default;
		Iz(const Iz& o) : deger(o.deger) { ++kopyaSayaci; }   // kopya olusunca say
		Iz& operator=(const Iz& o) { deger = o.deger; ++kopyaSayaci; return *this; }
	};

	struct Kutu
	{
		int no = 0;
		Iz iz;
	};

	void demo()
	{
		cout << "\n--- 3. Alan alan kopya ---\n";

		Ogrenci a = {101, "Ahmet"};
		Ogrenci b = a;            // olusturma: kopya
		cout << "&a != &b                         : " << (&a != &b ? "evet" : "hayir") << '\n';
		cout << "a.isim.data() != b.isim.data()   : " << (a.isim.data() != b.isim.data() ? "evet" : "hayir") << '\n';

		Ogrenci c = {1, "Zeynep"};
		c = a;                    // atama: var olan c'nin icerigi a'dan kopyalanir
		c.isim = "Mehmet";
		cout << "atamadan sonra a.isim = " << a.isim << ", c.isim = " << c.isim << '\n';

		Kutu k1;
		Kutu k2 = k1;             // Iz'in kopya kurali calismali
		cout << "Kutu kopyalaninca Iz kopya sayaci = " << kopyaSayaci
		     << " (k2.no = " << k2.no << ")\n";
	}
}

// ----------------------------------------------------------------------------
// 4. PAYLASIM: REFERANS VE POINTER  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Quiz'in ikinci satirini degistirirsek "hepsi Mehmet" cevabi dogru olur:
//
//   Ogrenci& ogrenci2 = ogrenci1;     // referans: ikinci ad, YENI NESNE YOK
//   Ogrenci* ogrenci2 = &ogrenci1;    // pointer : adres; yazarken ogrenci2->...
//
// Referans: tanimlarken bir nesneye baglanir, sonra baska nesneye baglanamaz.
//   "r = x;" r'yi yeniden baglamaz, r'nin gosterdigi NESNEYE x'i kopyalar.
// Pointer: adres tutan ayri bir degiskendir (x64'te 8 bayt); yeniden
//   yonlendirilebilir (p = &baska), nullptr olabilir. (18/07, 15/001)
//
// Tablo (a, ikinci adi/adresi ile degisiklik yapildiginda):
//
//   yazim             | nesne sayisi | "x.ogrenciNo = 102" a'yi etkiler mi?
//   ------------------+--------------+--------------------------------------
//   Ogrenci b = a;    | 2            | HAYIR
//   Ogrenci& r = a;   | 1            | EVET  (r.ogrenciNo = 102)
//   Ogrenci* p = &a;  | 1            | EVET  (p->ogrenciNo = 102)

namespace s4
{
	void demo()
	{
		cout << "\n--- 4. Paylasim ---\n";

		Ogrenci a = {101, "Ahmet"};

		Ogrenci& r = a;
		r.ogrenciNo = 102;
		r.isim = "Mehmet";
		cout << "referans: a = " << a.ogrenciNo << " " << a.isim
		     << " | &r == &a : " << (&r == &a ? "evet" : "hayir") << '\n';

		Ogrenci d = {101, "Ahmet"};
		Ogrenci* p = &d;
		p->ogrenciNo = 102;
		p->isim = "Mehmet";
		cout << "pointer : d = " << d.ogrenciNo << " " << d.isim << '\n';

		// Referansa "=" yazmak yeniden baglamaz, gosterdigi nesneye kopyalar:
		Ogrenci x = {7, "Veli"};
		Ogrenci y = {8, "Ayse"};
		Ogrenci& ry = y;
		ry = x;      // y'nin icerigi x'inkiyle degisir; ry hala y'yi gosterir
		cout << "ry = x sonrasi: y = " << y.ogrenciNo << " " << y.isim
		     << " | &ry == &y : " << (&ry == &y ? "evet" : "hayir") << '\n';
	}
}

// ----------------------------------------------------------------------------
// 5. FONKSIYON PARAMETRESI  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
//   void f(Ogrenci ogr)        deger: cagiran nesnenin KOPYASI ile calisir.
//                              Icerde yapilan degisiklik disariya yansimaz.
//   void f(Ogrenci& ogr)       referans: cagiranin nesnesinin kendisi.
//                              Degisiklik disariya yansir.
//   void f(const Ogrenci& ogr) kopya YOK + degistirme YASAK: sadece okuyan
//                              fonksiyonlar icin standart yazim.
//
// Neden const referans? Deger ile gonderince her cagrida struct kopyalanir
// (string'in harfleri dahil). Kucuk struct'ta fark gormezsin, buyuk veride
// maliyet olur. Quiz'deki bilgileriYazdir(Ogrenci ogr) sadece okuyor: profesyonel
// yazimi bilgileriYazdir(const Ogrenci& ogr) olurdu. Cikti ayni, kopya yok.
//
// Ispat: Kutu struct'inin kopyalanmasini sayan Iz alani ile gorulur.

namespace s5
{
	int kopya = 0;

	struct Iz
	{
		Iz() = default;
		Iz(const Iz&) { ++kopya; }
		Iz& operator=(const Iz&) { ++kopya; return *this; }
	};

	struct Kutu
	{
		int no = 0;
		Iz iz;
	};

	void degerle(Kutu k)        { k.no = 99; cout << "  fonksiyonun icinde k.no = " << k.no << '\n'; }
	void referansla(Kutu& k)    { k.no = 99; }
	void constReferansla(const Kutu& k) { cout << "  okunan no = " << k.no << '\n'; }

	void demo()
	{
		cout << "\n--- 5. Fonksiyon parametresi ---\n";

		Kutu k;

		kopya = 0; degerle(k);
		cout << "degerle      : k.no = " << k.no << ", kopya sayisi = " << kopya << '\n';

		kopya = 0; referansla(k);
		cout << "referansla   : k.no = " << k.no << ", kopya sayisi = " << kopya << '\n';

		kopya = 0; constReferansla(k);
		cout << "constReferans: kopya sayisi = " << kopya << '\n';
	}
}

// ----------------------------------------------------------------------------
// 6. IZ SURME ALISTIRMALARI  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Once KAGITTA her satirdan sonra degiskenlerin icini yaz (state degistiren
// satirlari atlama), sonra cikti ile karsilastir. Cevaplar kodun altindadir;
// program bunlari calistirip dogrulatir.
//
// ALISTIRMA A:
//   Ogrenci a = {1, "Ali"};
//   Ogrenci b = a;
//   Ogrenci& c = b;
//   c.ogrenciNo = 5;
//   b.isim = "Veli";
//   cout << a.ogrenciNo << a.isim << " " << b.ogrenciNo << b.isim;
//   CEVAP A: 1Ali 5Veli      (a ayri nesne; c, b'nin ikinci adi)
//
// ALISTIRMA B:
//   void deneme(Ogrenci o) { o.ogrenciNo = 50; }
//   Ogrenci a = {1, "Ali"};
//   deneme(a);
//   cout << a.ogrenciNo;
//   CEVAP B: 1               (fonksiyon kopya ile calisti)
//
// ALISTIRMA C:
//   Ogrenci a = {1, "Ali"};
//   Ogrenci* p = &a;
//   Ogrenci b = *p;
//   p->ogrenciNo = 9;
//   cout << a.ogrenciNo << " " << b.ogrenciNo;
//   CEVAP C: 9 1             (*p nesnenin kendisi; "b = *p" bu nesnenin KOPYASI;
//                             p->ogrenciNo = 9 ise a'yi degistirir)
//
// ALISTIRMA D (tuzak):
//   Ogrenci a = {1, "Ali"};
//   Ogrenci b = {2, "Veli"};
//   Ogrenci* p = &a;
//   p = &b;
//   p->isim = "Can";
//   cout << a.isim << " " << b.isim;
//   CEVAP D: Ali Can         (p = &b yeniden yonlendirir, a'ya bir sey yazmaz;
//                             sonraki yazis b'ye gider)

namespace s6
{
	void deneme(Ogrenci o) { o.ogrenciNo = 50; }

	void demo()
	{
		cout << "\n--- 6. Iz surme cevaplari ---\n";

		{
			Ogrenci a = {1, "Ali"};
			Ogrenci b = a;
			Ogrenci& c = b;
			c.ogrenciNo = 5;
			b.isim = "Veli";
			cout << "A: " << a.ogrenciNo << a.isim << " " << b.ogrenciNo << b.isim << '\n';
		}
		{
			Ogrenci a = {1, "Ali"};
			deneme(a);
			cout << "B: " << a.ogrenciNo << '\n';
		}
		{
			Ogrenci a = {1, "Ali"};
			Ogrenci* p = &a;
			Ogrenci b = *p;
			p->ogrenciNo = 9;
			cout << "C: " << a.ogrenciNo << " " << b.ogrenciNo << '\n';
		}
		{
			Ogrenci a = {1, "Ali"};
			Ogrenci b = {2, "Veli"};
			Ogrenci* p = &a;
			p = &b;
			p->isim = "Can";
			cout << "D: " << a.isim << " " << b.isim << '\n';
		}
	}
}

// ----------------------------------------------------------------------------
// 7. DERLEYICININ HATALARI  [REFERANS]
// ----------------------------------------------------------------------------
//
// !! Ezberlemelik degil: derleyici bunlari gosterince buraya bak.
//
//   Fazla ilk deger:        Ogrenci b = {101, "Ahmet", 5};
//     HATA (g++): error: too many initializers for 'Ogrenci'
//
//   const nesneyi degistirme:  const Ogrenci c = a;  c.ogrenciNo = 1;
//     HATA (g++): error: assignment of member 'Ogrenci::ogrenciNo' in
//     read-only object
//   (const Ogrenci& parametresine yazmaya calismak da ayni turden bir hatadir;
//   bu yuzden yazdiran fonksiyonlarda const koymak yanlislikla yazmayi engeller.)
//
// Not: Quiz kodunda #include <string> yoktu; string kullanan her dosyaya
// yazilmalidir. <iostream> bazen string'i beraberinde getirir ama bunun
// garantisi yoktur; bu dosyada acikca yazildi.

int main()
{
	s2::demo();
	s3::demo();
	s4::demo();
	s5::demo();
	s6::demo();
}

// COMPILE: g++ -std=c++17 -Wall -Wextra valuecopy.cpp -o program
