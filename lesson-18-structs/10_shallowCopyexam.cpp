// ============================================================================
// QUIZ ANALIZI (Sinav 10): POINTER ATAMASI "=" ADRESI KOPYALAR, NESNEYI DEGIL
// ============================================================================
//
// 0. HARITA
//
//   1. SORU     : quiz kodu (dosyada calistirilabilir halde, ama main cagirmaz)
//   2. DURUM    : satir satir stack / heap tablosu
//   3. SIKLAR   : her sik neden dogru ya da yanlis
//   4. DENEYLER : (a) soru kodunun guvenli hali: adres kopyasini gosterir
//                 (b) tek satir degisikligi: nesneyi kopyalayan hali
//   5. ARKA PLAN: new / delete'in icinde ne doner, ikinci delete NEDEN coker
//
//   Bu dosya SADECE quiz analizidir. Arkasindaki konu (shallow copy / deep
//   copy) ayri bir konu notunda islenecek.
//
//   Onceki derslerle baglanti:
//     16/003  double delete, memory leak
//     18/07   struct pointer, . ve ->
//     Sinav 9 notu (kopya vs paylasim): orada tip Ogrenci idi, burada Ogrenci*.
//
//   Unutursan sunu tut:
//     Ogrenci b = a;      Ogrenci nesnesini kopyalar.
//     Ogrenci* q = p;     sadece ADRESI kopyalar; nesne hala tek.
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
// 1. SORU
// ----------------------------------------------------------------------------
//
// Asagidaki kodun ciktisi nedir? (Siklar bolum 3'te.)
// Kod, sorudakiyle ayni; tek farklar: main yerine soruKodu() adini tasiyor
// (calistirirsan cokeceginden main cagirmiyor) ve yorumlar ASCII.

void soruKodu() {
	// Dinamik bellekten iki ogrenci olusturuluyor
	Ogrenci* pogrenci1 = new Ogrenci;
	Ogrenci* pogrenci2 = new Ogrenci;

	// Deger atamalari
	pogrenci1->ogrenciNo = 101;
	pogrenci1->isim = "Ahmet";

	pogrenci2 = pogrenci1;

	pogrenci2->ogrenciNo = 102;
	pogrenci2->isim = "Mehmet";

	bilgileriYazdir(pogrenci1);
	bilgileriYazdir(pogrenci2);

	// Bellek temizleme
	delete pogrenci1;
	delete pogrenci2;
}

// ----------------------------------------------------------------------------
// 2. DURUM TABLOSU
// ----------------------------------------------------------------------------
//
// Once resim. pogrenci1 ve pogrenci2 STACK'te duran POINTER degiskenleridir.
// Ogrenci nesneleri HEAP'te, new ile olusur. delete, stack'teki pointer
// degiskenini degil, onun GOSTERDIGI heap kutusunu geri verir.
//
//   satir                              | STACK                | HEAP
//   -----------------------------------+----------------------+--------------
//   pogrenci1 = new Ogrenci;           | pogrenci1 = [A]      | A: Ogrenci
//   pogrenci2 = new Ogrenci;           | pogrenci2 = [B]      | B: Ogrenci
//   pogrenci1->... = 101, "Ahmet"      |                      | A = 101,"Ahmet"
//   pogrenci2 = pogrenci1;             | pogrenci2 = [A]      | B'ye giden adres
//                                      |                      | KAYBOLDU (leak)
//   pogrenci2->... = 102, "Mehmet"     |                      | A = 102,"Mehmet"
//   bilgileriYazdir(pogrenci1);        |                      | yazar: 102 Mehmet
//   bilgileriYazdir(pogrenci2);        |                      | yazar: 102 Mehmet
//   delete pogrenci1;                  |                      | A geri verildi
//   delete pogrenci2;                  | pogrenci2 hala [A]   | A TEKRAR silinmek
//                                      |                      | isteniyor: double
//                                      |                      | delete (UB)
//
// "pogrenci2 = pogrenci1;" satirinda ne kopyalandi? pogrenci1'in ICINDEKI
// DEGER, yani A adresi. Ogrenci nesnesi (101, Ahmet) kopyalanmadi.
// Bu satirin tipi Ogrenci* = Ogrenci*. Sinav 9'daki "Ogrenci b = a;" satirinin
// tipi Ogrenci = Ogrenci idi; ikisi ayni "=" isaretini kullanir ama farkli
// seyi kopyalar. Kural: once TIPE bak.
//
// Iki ayri problem var, ikisi de ayni satirdan dogar:
//   1) leak  : B'yi gosteren hicbir sey kalmadi, program bitene kadar geri
//              verilemez. Sessizdir; ekranda hicbir sey gorunmez.
//   2) double delete: ayni A kutusu iki kez delete edilir. Undefined behavior:
//              C++ standardi ne olacagini soylemez. Pratikte genelde
//              cokme (crash) ya da heap hatasi olur; bazen sessiz gecebilir.
//              Sorunun cevabi bu yuzden "calisma zamani hatasi".

// ----------------------------------------------------------------------------
// 3. SIKLAR
// ----------------------------------------------------------------------------
//
// SIK 1: "Hata vermez; 101 Ahmet / 102 Mehmet yazar."
//   YANLIS. Bu cevabi secen kisi "pogrenci2 = pogrenci1;" satirini nesne
//   kopyasi sanmistir (Sinav 9'daki model). Burada kopyalanan sey adrestir;
//   2. nesne yok, tek nesne var. Birinci satir Ahmet degil Mehmet yazar.
//
// SIK 2: "Hata vermez; 102 Mehmet / 102 Mehmet yazar."
//   YANLIS (yarisi dogru). Ekrana gercekten iki satir 102 Mehmet yazilir
//   (pogrenci1 ve pogrenci2 ayni A kutusunu gosteriyor). Ama program hata
//   vermeden BITMEZ: sondaki ikinci delete sorun cikarir. Sik, sadece
//   yazilan iki satirin dogru oldugunu soyluyor, "hata vermez" kismi yanlis.
//
// SIK 3: "Derleme hatasi verir."
//   YANLIS. Derleyici her satiri kabul eder: tipler uyumlu (Ogrenci* =
//   Ogrenci*), -> gecerli, new / delete gecerli. Double delete derleme
//   zamaninda yakalanmaz; derleyici pointer'in hangi kutuyu gosterdigini
//   program calismadan bilemez.
//
// SIK 4: "Calisma zamani hatasi (runtime error) olur."
//   DOGRU. Ikinci delete, zaten geri verilmis A kutusunu tekrar siler
//   (double delete, 16/003). Gercek calistirmada (g++) cikti:
//
//     Ogrenci No: 102, Isim: Mehmet
//     Ogrenci No: 102, Isim: Mehmet
//     (program Segmentation fault ile biter; ikinci delete'te cokme)
//
//   Visual Studio'da (Debug) double delete tipik olarak cokme ya da heap
//   hatasi penceresi verir; kesin mesaji kendi makinende gor.
//   Ayrica: B kutusu hic silinmedi (leak). Cokme olmasa bile program
//   yanlistir.
//
// Tuzak ozeti: bu soruyu cozerken akla gelen ilk model "nesne kopyalandi,
// iki ogrenci var" olur. Dogru ilk adim her "=" satirinda solun TIPINE
// bakmak: Ogrenci mi, Ogrenci* mi?

// ----------------------------------------------------------------------------
// 4. DENEYLER
// ----------------------------------------------------------------------------
//
//   pogrenci2 = pogrenci1;     adres kopyasi  -> 1 nesne, 2 pointer -> sonda double delete
//   *pogrenci2 = *pogrenci1;   nesne kopyasi  -> 2 nesne            -> 101 Ahmet / 102 Mehmet
//
// Yildiz ("*") pointer'in onune gelince "gosterdigi nesne" demektir (18/07);
// iki tarafa da yildiz koyunca iki NESNE arasinda kopya olur.

namespace s4
{
	// (a) Soru kodunun guvenli hali: ayni adim, ama double delete yok.
	//     B'nin adresi "kayip" adinda bir yedekte tutulur ki leak olmasin.
	void adresKopyasi()
	{
		cout << "\n--- 4a. Adres kopyasi (soru kodu, guvenli hali) ---\n";

		Ogrenci* pogrenci1 = new Ogrenci;
		Ogrenci* pogrenci2 = new Ogrenci;
		Ogrenci* kayip = pogrenci2;   // B'nin adresini yedekle

		cout << "atamadan once : pogrenci1 == pogrenci2 ? " << (pogrenci1 == pogrenci2 ? "evet" : "hayir") << '\n';

		pogrenci1->ogrenciNo = 101;
		pogrenci1->isim = "Ahmet";

		pogrenci2 = pogrenci1;        // adres kopyalandi

		cout << "atamadan sonra: pogrenci1 == pogrenci2 ? " << (pogrenci1 == pogrenci2 ? "evet" : "hayir") << '\n';

		pogrenci2->ogrenciNo = 102;
		pogrenci2->isim = "Mehmet";

		bilgileriYazdir(pogrenci1);
		bilgileriYazdir(pogrenci2);

		delete pogrenci1;             // A: bir kez
		delete kayip;                 // B: yedekten
		// delete pogrenci2;          // A'yi ikinci kez silerdi: double delete
	}

	// (b) Tek satir degisikligi: "pogrenci2 = pogrenci1;" yerine
	//     "*pogrenci2 = *pogrenci1;". Simdi iki NESNE kopyalanir.
	//     Bu haliyle sik 1 dogru olur ve iki delete de gecerlidir.
	void nesneKopyasi()
	{
		cout << "\n--- 4b. Nesne kopyasi (*pogrenci2 = *pogrenci1) ---\n";

		Ogrenci* pogrenci1 = new Ogrenci;
		Ogrenci* pogrenci2 = new Ogrenci;

		pogrenci1->ogrenciNo = 101;
		pogrenci1->isim = "Ahmet";

		*pogrenci2 = *pogrenci1;      // A'nin ICERIGI B'ye kopyalandi

		cout << "pogrenci1 == pogrenci2 ? " << (pogrenci1 == pogrenci2 ? "evet" : "hayir") << '\n';

		pogrenci2->ogrenciNo = 102;
		pogrenci2->isim = "Mehmet";

		bilgileriYazdir(pogrenci1);
		bilgileriYazdir(pogrenci2);

		delete pogrenci1;
		delete pogrenci2;
	}
}

// ----------------------------------------------------------------------------
// 5. ARKA PLAN: new / delete'IN ICINDE NE DONER, IKINCI delete NEDEN COKER
// ----------------------------------------------------------------------------
//
// (Olcumler g++ / glibc 2.39 uzerinde yapildi. Mekanizma her derleyicide
// benzerdir, ayrintilar degisir; Visual Studio Debug'in kendi koruma
// desenleri icin 16/003'e bak.)
//
// "new Ogrenci" iki is yapar:
//   1) operator new, bellek yoneticisinden (allocator) sizeof(Ogrenci)
//      buyuklugunde bir blok ister. Allocator ya kendi serbest listesinden
//      hazir bir blok verir ya da heap'i buyutur.
//   2) Blok geldikten sonra constructor calisir (string kendini kurar).
//   Sana blogun adresi doner.
//
// "delete p" ayni iki isi TERS SIRADA yapar:
//   1) Destructor calisir: string, kendi ayri heap bellegi varsa onu geri verir.
//   2) operator delete blogu allocator'a geri verir. Allocator blogu SILMEZ ve
//      sifirlamaz; "bos" diye kendi serbest listesine ekler. Bunu yaparken
//      kendi kayit bilgisini (listede sonraki blok + "bu blok serbest"
//      isareti) blogun ICINE, ilk baytlarina yazar.
//   p degismez: hala ayni adresi tutar ama blok artik senin degildir.
//
// Ogrenci'nin bellekteki yerlesimi (g++, x64): sizeof(Ogrenci) = 40 bayt
//
//   bayt  0- 3 : ogrenciNo (int)
//   bayt  4- 7 : dolgu (padding, string 8'in katinda baslamak zorunda)
//   bayt  8-15 : string'in harf pointer'i (harfler nerede?)
//   bayt 16-23 : string'in uzunlugu
//   bayt 24-39 : string'in ic tamponu: kisa isimler ("Mehmet") burada durur,
//                o durumda harf pointer'i bu tamponu gosterir
//
// OLCUM (delete oncesi ve sonrasi ayni blogun 40 bayti karsilastirildi):
//   bayt  0- 7 : DEGISTI  -> allocator buraya "listedeki sonraki serbest blok"
//                            adresini yazdi
//   bayt  8-15 : DEGISTI  -> allocator buraya "bu blok serbest" isaretini yazdi;
//                            bu, string'in harf pointer'inin tam yeri
//   bayt 16-39 : ayni
//   Silinmeden once harf pointer'i nesnenin kendi tamponunu (bayt 24)
//   gosteriyordu; silindikten sonra baska bir yeri gosteriyor.
//   (Serbest bellegi okumak undefined behavior'dur; bu olcum yalniz deney icin
//   yapildi, bu dosyanin kodunda yoktur.)
//
// Ikinci delete'in sonucu, struct'in icinde NE OLDUGUNA gore degisir:
//
//   struct Duz { int n; };     // string yok, destructor'un yapacagi is yok
//     Duz* a = new Duz;  delete a;  delete a;
//     Ikinci delete dogrudan allocator'a gider. Allocator, bayt 8-15'teki
//     "serbest" isaretini gorur ve durdurur:
//       free(): double free detected in tcache 2   (program abort olur)
//
//   struct Ogrenci { int ogrenciNo; string isim; };   // quiz'deki
//     Ikinci delete ONCE destructor'u calistirir, allocator'a hic sira gelmez.
//     String destructor'u kendi harf pointer'ina (bayt 8-15) bakar:
//       "kendi tamponumu mu gosteriyor?"  ->  hayir (allocator ezdi)
//       "o zaman harfler heap'te, geri vereyim"  ->  ezilmis adresi siler
//     Bu adres gercek bir heap blogu degildir; cokme olur:
//       Segmentation fault
//
// Sonuc: ayni hata ("iki kez delete") struct'in icerigine ve allocator'in o
// anki durumuna gore bazen net hata mesaji, bazen segfault, bazen sessiz gecis
// uretir. C++ standardinin "undefined behavior" demesinin sebebi budur: ne
// olacagini kod degil, o anda bellekte ne yazdigi belirler.
//
// Quiz'e bagla:
//   - "pogrenci2 = pogrenci1;" satirinda B'nin adresi kayboldu. B icin delete
//     hic cagrilmayacak; allocator B'nin artik kullanilmadigini bilemez: leak.
//   - "delete pogrenci1;" A'yi serbest listeye koyar ve bayt 0-15'i ezer.
//     "delete pogrenci2;" ayni A icin destructor'u calistirir: yukaridaki
//     string mekanizmasi ile cokme.

int main()
{
	s4::adresKopyasi();
	s4::nesneKopyasi();

	// Soru kodunu calistirmak icin (calisma zamani hatasi verir):
	// soruKodu();
	(void)&soruKodu;   // fonksiyon derleniyor, calistirilmiyor
}

// COMPILE: g++ -std=c++17 -Wall -Wextra quizpointer.cpp -o program
