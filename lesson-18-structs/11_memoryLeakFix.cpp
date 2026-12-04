// ============================================================================
// POINTER YENIDEN ATANIRKEN LEAK VE DOUBLE DELETE NASIL ONLENIR
// ============================================================================
//
// 0. HARITA
//
//   1. [ANLA]      Sorunun koku: "pogrenci2 = pogrenci1;" iki seyi birden bozar
//   2. [CEKIRDEK]  Cozum 1: pTemp ile eski adresi sakla, sonra sil
//   3. [CEKIRDEK]  Cozum 2: yeniden atamadan ONCE eski blogu sil
//   4. [CEKIRDEK]  Silinen pointer'a nullptr ata (dangling'i kapat)
//   5. [CEKIRDEK]  Asil ihtiyac nesne kopyasiysa: *pogrenci2 = *pogrenci1
//   6. [ANLA]      Hepsinin arkasindaki tek kural: her new icin TAM BIR delete
//   7. [CEKIRDEK]  Iz surme alistirmalari (cevaplar calistirilarak dogrulanir)
//
//   OKUMA ROTASI
//   - 1. gecis: [CEKIRDEK] (2, 3, 4, 5, 7). Kod yazmak icin bu kadari yeter.
//   - 2. gecis: [ANLA] (1, 6). Bir kere oku, mekanizmayi oturt.
//   - Unutursan sunu tut:
//       a) Bir pointer'a yeni adres yazmadan once: eski blogu ya sil ya da
//          adresini baska bir pointer'da tut.
//       b) Iki pointer ayni blogu gosteriyorsa, delete'i YALNIZ BIRI yapar.
//       c) delete'ten sonra pointer'a nullptr yaz.
//
//   Onceki baglantilar:
//     Sinav 10 quiz analizi: sorunun kendisi (adres kopyasi, leak, double delete)
//     16/003  leak, double delete, dangling genel kurallari
//
// ============================================================================

#include <iostream>
#include <string>
using namespace std;

struct Ogrenci {
	int ogrenciNo;
	string isim;
};

void bilgileriYazdir(Ogrenci* ogr) {
	cout << "Ogrenci No: " << ogr->ogrenciNo << ", Isim: " << ogr->isim << endl;
}

// ----------------------------------------------------------------------------
// Sayac: her new / delete'i sayar. Programin sonunda "canli" sifir degilse
// leak vardir. (Bu yardimci sadece gozlem icindir, cozumlerin parcasi degil.)
// ----------------------------------------------------------------------------
namespace sayac
{
	int olusan = 0;
	int silinen = 0;

	Ogrenci* yeni()          { ++olusan;  return new Ogrenci; }
	void     sil(Ogrenci* p) { if (p != nullptr) ++silinen; delete p; }
	void     rapor(const char* ad)
	{
		cout << "  [" << ad << "] olusan=" << olusan << " silinen=" << silinen
		     << " canli(leak)=" << (olusan - silinen) << '\n';
		olusan = silinen = 0;
	}
}

// ----------------------------------------------------------------------------
// 1. SORUNUN KOKU  [ANLA]
// ----------------------------------------------------------------------------
//
//   STACK                    HEAP
//   pogrenci1 [A] ---------> A: Ogrenci
//   pogrenci2 [B] ---------> B: Ogrenci
//
// "pogrenci2 = pogrenci1;" pogrenci2'nin icindeki B adresinin USTUNE A yazar:
//
//   pogrenci1 [A] ---------> A: Ogrenci
//   pogrenci2 [A] ----/      B: Ogrenci   <- kimse gostermiyor
//
// Bu tek satir iki ayri hataya kapi acar:
//   LEAK          : B'nin adresi hicbir degiskende kalmadi. delete'e verecek
//                   adres yok; B program bitene kadar dolu kalir. Allocator
//                   B'nin artik kullanilmadigini bilemez, cunku "kullaniliyor
//                   mu?" bilgisi tutmaz; sadece "delete geldi mi?" bilir.
//   DOUBLE DELETE : iki pointer ayni A'yi gosteriyor. Ikisi de delete edilirse
//                   A iki kez geri verilir (mekanizma: Sinav 10 notu, bolum 5).
//
// Yani asil sorun "pogrenci2 = pogrenci1;" satirinin kendisi degil; pointer
// bir adresi KAYBETMEDEN once ne yapilacaginin dusunulmemesi.
// Iki cozum de ayni soruya farkli cevap verir: "B'nin adresi kaybolmadan once
// B'yi ne yapacagiz?"

// ----------------------------------------------------------------------------
// 2. COZUM 1: pTemp ILE ESKI ADRESI SAKLA  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
//   Ogrenci* pTemp = pogrenci2;   // B'nin adresini yedekle
//   pogrenci2 = pogrenci1;        // artik pogrenci2 A'yi gosterir
//   ...
//   delete pogrenci1;             // A: bir kez
//   delete pTemp;                 // B: yedekten
//
// Durum:
//   satir                     | pogrenci1 | pogrenci2 | pTemp | A    | B
//   --------------------------+-----------+-----------+-------+------+------
//   iki new                   | A         | B         | -     | canli| canli
//   pTemp = pogrenci2         | A         | B         | B     | canli| canli
//   pogrenci2 = pogrenci1     | A         | A         | B     | canli| canli  <- B kaybolmadi
//   delete pogrenci1          | A (bayat) | A (bayat) | B     | YOK  | canli
//   delete pTemp              |           |           | B(bayat)| YOK| YOK
//
// Dikkat edilecek iki nokta:
//   - "delete pogrenci2;" YAZILMAZ. pogrenci2 A'yi gosteriyor ve A zaten
//     pogrenci1 uzerinden silindi. Sondaki delete'ler "hangi BLOK" sorusuna
//     gore secilir, "hangi DEGISKEN" sorusuna gore degil: A icin bir, B icin
//     bir delete.
//   - pTemp, B'nin "sahibi" olur. Sahip = o blogu delete etmekle gorevli
//     pointer. Bir blogun tam olarak bir sahibi olmali.
//
// Ne zaman: B'ye daha sonra hala ihtiyac varsa (okumak, geri donmek).

namespace s2
{
	void demo()
	{
		cout << "\n--- 2. Cozum 1: pTemp ---\n";

		Ogrenci* pogrenci1 = sayac::yeni();
		Ogrenci* pogrenci2 = sayac::yeni();

		pogrenci1->ogrenciNo = 101;
		pogrenci1->isim = "Ahmet";
		Ogrenci* pTemp = pogrenci2;
		pogrenci2 = pogrenci1;

		pogrenci2->ogrenciNo = 102;
		pogrenci2->isim = "Mehmet";

		bilgileriYazdir(pogrenci1);
		bilgileriYazdir(pogrenci2);

		sayac::sil(pogrenci1);
		sayac::sil(pTemp);
		sayac::rapor("pTemp");
	}
}

// ----------------------------------------------------------------------------
// 3. COZUM 2: YENIDEN ATAMADAN ONCE ESKI BLOGU SIL  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
//   delete pogrenci2;             // B'yi simdi geri ver
//   pogrenci2 = pogrenci1;        // sonra yeni adresi yaz
//   ...
//   delete pogrenci1;             // A: bir kez; pogrenci2 icin delete YOK
//
// Durum:
//   satir                     | pogrenci1 | pogrenci2  | A     | B
//   --------------------------+-----------+------------+-------+------
//   iki new                   | A         | B          | canli | canli
//   delete pogrenci2          | A         | B (bayat)  | canli | YOK
//   pogrenci2 = pogrenci1     | A         | A          | canli | YOK   <- bayat adres ezildi
//   delete pogrenci1          | A (bayat) | A (bayat)  | YOK   | YOK
//
// Sira onemli: once delete, sonra atama. Ters sirada yazarsan
// ("pogrenci2 = pogrenci1; delete pogrenci2;") B'yi degil A'yi silersin:
// hem B leak olur hem de A'yi sonra kullanmak use-after-free olur.
//
// "delete pogrenci2;" ile "pogrenci2 = pogrenci1;" arasinda pogrenci2 bayat
// (dangling) bir adres tutar. Bu aralikta pogrenci2 kullanilmamali.
// Hemen ardindan gelen atama bu bayat adresi ezer, tehlike biter.
//
// Ne zaman: B'ye artik ihtiyac yoksa. Fazladan degisken gerektirmez; B'nin
// bellegi programin sonunu beklemeden geri verilir.

namespace s3
{
	void demo()
	{
		cout << "\n--- 3. Cozum 2: once delete ---\n";

		Ogrenci* pogrenci1 = sayac::yeni();
		Ogrenci* pogrenci2 = sayac::yeni();

		pogrenci1->ogrenciNo = 101;
		pogrenci1->isim = "Ahmet";
		sayac::sil(pogrenci2);
		pogrenci2 = pogrenci1;

		pogrenci2->ogrenciNo = 102;
		pogrenci2->isim = "Mehmet";

		bilgileriYazdir(pogrenci1);
		bilgileriYazdir(pogrenci2);

		sayac::sil(pogrenci1);
		sayac::rapor("once delete");
	}

	// Karsilastirma: hic onlem yoksa (quiz kodu, sondaki ikinci delete olmadan)
	void onlemsiz()
	{
		cout << "\n--- 3b. Onlem yok (sadece leak kismi gosteriliyor) ---\n";

		Ogrenci* pogrenci1 = sayac::yeni();
		Ogrenci* pogrenci2 = sayac::yeni();
		pogrenci2 = pogrenci1;       // B'nin adresi kayboldu
		sayac::sil(pogrenci1);
		// sayac::sil(pogrenci2);    // A'yi ikinci kez silerdi: double delete
		(void)pogrenci2;
		sayac::rapor("onlemsiz");    // canli = 1 -> B leak
		// Not: sayac B'yi "canli" sayiyor; gercekte B program bitene kadar
		// heap'te kaliyor. Bu demo B'yi bilerek sizdiriyor.
	}
}

// ----------------------------------------------------------------------------
// 4. SILINEN POINTER'A nullptr YAZ  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// delete, pointer'in icindeki adresi DEGISTIRMEZ; sadece blogu geri verir.
// Pointer bayat adresi tutmaya devam eder (dangling). Bunu kapatmanin yolu:
//
//   delete pogrenci1;
//   pogrenci1 = nullptr;
//
// Neden ise yarar:
//   - "delete nullptr" standarda gore hicbir sey yapmaz. Yanlislikla ikinci kez
//     delete edilirse program bozulmaz.
//   - "if (p != nullptr)" kontrolu artik gercekten "canli mi?" sorusunu cevaplar.
//   - nullptr uzerinden okumaya calisinca hata hemen, ayni yerde ortaya cikar;
//     bayat adresten okumak ise bazen "calisiyor gibi" gorunup hatayi gizler.
//
// SINIRI: nullptr yalniz o DEGISKENI duzeltir. Ayni blogu gosteren baska bir
// pointer varsa (pogrenci2 = pogrenci1 sonrasi), o hala bayattir:
//
//   delete pogrenci1;  pogrenci1 = nullptr;
//   // pogrenci2 hala A'nin eski adresini tutuyor -> dangling
//
// Bu yuzden asil cozum nullptr degil, bolum 2-3'teki "bir blogun tek sahibi"
// kurali. nullptr ek bir emniyet kemeri.

namespace s4
{
	void demo()
	{
		cout << "\n--- 4. delete sonrasi nullptr ---\n";

		Ogrenci* p = sayac::yeni();
		p->ogrenciNo = 7;
		sayac::sil(p);
		p = nullptr;

		sayac::sil(p);   // ikinci kez: nullptr oldugu icin zararsiz
		cout << "  p == nullptr ? " << (p == nullptr ? "evet" : "hayir") << '\n';
		sayac::rapor("nullptr");
	}
}

// ----------------------------------------------------------------------------
// 5. ASIL IHTIYAC NESNE KOPYASIYSA  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Bolum 2-3, "pogrenci2 artik A'yi gostersin" niyetini guvenli hale getirir.
// Ama niyet "pogrenci2, pogrenci1'in DEGERLERINI alsin, ikisi ayri kalsin"
// ise pointer'i hic degistirme, NESNEYI kopyala:
//
//   *pogrenci2 = *pogrenci1;   // A'nin icerigi B'ye kopyalanir
//
// Her pointer kendi blogunu tutmaya devam eder: leak yok, double delete yok,
// iki delete de gecerli. Sinav 9'daki "Ogrenci b = a;" ile ayni mekanizma.
//
//   Niyet                                  | Dogru yazim
//   ---------------------------------------+---------------------------------
//   ikinci pointer ayni nesneyi gostersin  | pTemp ya da once delete + p2 = p1
//   iki ayri nesne, ayni degerler          | *p2 = *p1

namespace s5
{
	void demo()
	{
		cout << "\n--- 5. Nesne kopyasi ---\n";

		Ogrenci* pogrenci1 = sayac::yeni();
		Ogrenci* pogrenci2 = sayac::yeni();

		pogrenci1->ogrenciNo = 101;
		pogrenci1->isim = "Ahmet";
		*pogrenci2 = *pogrenci1;

		pogrenci2->ogrenciNo = 102;
		pogrenci2->isim = "Mehmet";

		bilgileriYazdir(pogrenci1);
		bilgileriYazdir(pogrenci2);

		sayac::sil(pogrenci1);
		sayac::sil(pogrenci2);
		sayac::rapor("nesne kopyasi");
	}
}

// ----------------------------------------------------------------------------
// 6. TEK KURAL: HER new ICIN TAM BIR delete  [ANLA]
// ----------------------------------------------------------------------------
//
//   delete sayisi < new sayisi  -> leak
//   delete sayisi > new sayisi  -> double delete (ayni blok iki kez)
//   delete, yanlis bloga        -> use-after-free / leak birlikte
//
// Sayim DEGISKENLER uzerinden degil, BLOKLAR uzerinden yapilir. Kodu okurken
// sor: "kac new var, her blogu hangi pointer delete ediyor, o pointer delete
// aninda hala o blogu mu gosteriyor?"
//
// Bu hesabi elle tutmak buyuk programda zorlasir. C++'in cevabi, silme isini
// pointer'in kendisine devretmektir: blogun sahibi kapsam bitince kendini
// siler (RAII, std::unique_ptr). Constructor / destructor ve istisnalar
// islenince gelecek (Checkpoint 5). Simdiki elle yontem, o araclarin neyi
// otomatik yaptigini anlamak icin gerekli.

// ----------------------------------------------------------------------------
// 7. IZ SURME ALISTIRMALARI  [CEKIRDEK]
// ----------------------------------------------------------------------------
//
// Her biri icin: kac new, kac delete, leak var mi, double delete var mi?
// Once kagitta coz, sonra programin ciktisiyla karsilastir.
//
// A)  Ogrenci* x = new Ogrenci;
//     Ogrenci* y = new Ogrenci;
//     y = x;
//     delete x;
//   CEVAP A: 2 new, 1 delete -> y'nin eski blogu leak. Double delete yok
//            (y icin delete yazilmamis).
//
// B)  Ogrenci* x = new Ogrenci;
//     Ogrenci* y = new Ogrenci;
//     delete y;
//     y = x;
//     delete x;
//   CEVAP B: 2 new, 2 delete, hepsi farkli blok -> temiz.
//
// C)  Ogrenci* x = new Ogrenci;
//     Ogrenci* y = new Ogrenci;
//     y = x;
//     delete y;
//   CEVAP C: 2 new, 1 delete; silinen blok x'in blogu (y onu gosteriyordu).
//            y'nin eski blogu leak; x artik dangling.
//
// D)  Ogrenci* x = new Ogrenci;
//     Ogrenci* t = x;
//     x = new Ogrenci;
//     delete t;
//     delete x;
//   CEVAP D: 2 new, 2 delete, farkli bloklar -> temiz. t ilk blogun sahibi oldu.

namespace s7
{
	void demo()
	{
		cout << "\n--- 7. Iz surme cevaplari ---\n";

		{ // A
			Ogrenci* x = sayac::yeni();
			Ogrenci* y = sayac::yeni();
			y = x;
			sayac::sil(x);
			(void)y;
			sayac::rapor("A");
		}
		{ // B
			Ogrenci* x = sayac::yeni();
			Ogrenci* y = sayac::yeni();
			sayac::sil(y);
			y = x;
			sayac::sil(x);
			(void)y;
			sayac::rapor("B");
		}
		{ // C
			Ogrenci* x = sayac::yeni();
			Ogrenci* y = sayac::yeni();
			y = x;
			sayac::sil(y);
			(void)x;
			sayac::rapor("C");
		}
		{ // D
			Ogrenci* x = sayac::yeni();
			Ogrenci* t = x;
			x = sayac::yeni();
			sayac::sil(t);
			sayac::sil(x);
			sayac::rapor("D");
		}
	}
}

int main()
{
	s2::demo();
	s3::demo();
	s3::onlemsiz();
	s4::demo();
	s5::demo();
	s7::demo();
}

// COMPILE: g++ -std=c++17 -Wall -Wextra leakfix.cpp -o program
// Not: 3b ve alistirma A, C bilerek leak birakir (gozlem icin). Calisan bir
// leak denetleyici (or. AddressSanitizer) bunlari raporlar; bu beklenendir.
