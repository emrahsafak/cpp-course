#include<iostream>
using namespace std;

struct Ogrenci
{
	int ogrenciNo = 0;
	string isim;
	double notOrtlama = 0;

};

// Tek bir ogrenci icin durum yazdirma.

void ogrenciDrumumYazdir(Ogrenci &ogr)
{
	if (ogr.notOrtlama < 50)
	{
		cout << ogr.isim << " sinifta kaldi \n";
	}
	else
	{
		cout << ogr.isim << " sinifi gecti, tebrikler!\n";
	}
}

void tumOgrencilerDurumYazdir(Ogrenci student[], int size)
{
	cout << "\n* * Ogrenci Durumlari * *\n";
	for (int i = 0; i < size; ++i)
	{
		cout << student[i].ogrenciNo << " "
			<< student[i].isim << " "
			<< student[i].notOrtlama << " ";

		ogrenciDrumumYazdir(student[i]);

	}
}


int main()
{
	Ogrenci ogrenciler[3]
	{
		 { 202426054,"Emrah Safak", 87.31 },
		 { 242344566,"Melih Demirel", 63.3 },
		 { 244278482,"Tarik Kocak", 21.1 }
	};

	tumOgrencilerDurumYazdir(ogrenciler, 3);

	return 0;


}

// ============================================================================
// KODUN ACIKLAMASI
// ============================================================================
//
// ONCE BUYUK RESIM: BU PROGRAMDA UC KATMAN VAR
//   main (veri burada yasar)
//     -> tumOgrencilerDurumYazdir   : DIZIYI alir, her elemani gezer
//          -> ogrenciDrumumYazdir   : TEK elemani alir, karar verir, yazar
//   Ayni tek-ogrenci fonksiyonu hem tek bir ogrenci icin hem dizinin her
//   elemani icin kullanilir; mantik tek yerde yazilir (kod tekrari yok).
//   Bir fonksiyonun icinden baska fonksiyon cagirmak, kodu kucuk ve
//   test edilebilir parcalara bolmenin temel yoludur.
//
//   Iki farkli "kopyalanmaz" mekanizmasi bir arada gorunuyor, karistirma:
//     Ogrenci &ogr        : REFERANS. ogr, cagiran tarafin nesnesinin
//                           ikinci adidir.
//     Ogrenci student[]   : DIZI PARAMETRESI. Derleyici bunu Ogrenci*
//                           (ilk elemanin adresi) olarak yorumlar. Dizi
//                           hicbir zaman kopyalanarak gonderilemez.
//   Ikisinde de orijinal veriye ulasilir; ikincisinde ek olarak dizinin
//   BOYUTU kaybolur, bu yuzden boyut ayri bir parametre ile tasinir.
//
// SATIR: #include<iostream>
//   Preprocessor, derlemeden once iostream baslik dosyasini buraya yapistirir.
//   cout buradan gelir. (string tipi de bu baslik uzerinden gelir.)
//
// SATIR: using namespace std;
//   std isim alanindaki isimleri std:: yazmadan kullandirir (cout, string).
//   Buyuk projelerde ve header dosyalarinda isim cakismasi riski yuzunden
//   kacinilir.
//
// SATIR: struct Ogrenci
//   "Ogrenci" adinda yeni bir TIP tanimlanir. Kalip oldugu icin bellek
//   ayirmaz. Asagidaki iki fonksiyon bu tipi parametre olarak kullandigi
//   icin tanim onlardan ONCE yazilmak zorundadir (bkz. kod sirasi kurali).
//   Suslu parantezler uye listesini cevreler.
//
// SATIR: int ogrenciNo = 0;
//   Birinci uye. "= 0" varsayilan uye degeridir: nesne olusturulurken
//   deger verilmezse 0 olur, cop (belirsiz) deger tasimaz.
//
// SATIR: string isim;
//   Ikinci uye, std::string. Bos baslar.
//
// SATIR: double notOrtlama = 0;
//   Ucuncu uye, varsayilan 0. Uye adi struct'in kullanildigi her yerde
//   ayni yazilmak zorundadir (derleyici adlari harfi harfine karsilastirir).
//
// SATIR: };
//   Tanimin sonu. ';' zorunlu: C mirasi geregi '}' ile ';' arasina
//   degisken adi yazilabildigi icin derleyici tanimin bittigini ';' ile
//   anlar. Bu uye listesinde varsayilan degerler oldugu halde, asagida
//   suslu parantezle ilk deger verilebilir; bu, C++14 ve sonrasinda gecerlidir.
//
// SATIR: // Tek bir ogrenci icin durum yazdirma.
//   Yorum satiri, derleyici gormez; alttaki fonksiyonun ne yaptigini soyler.
//
// SATIR: void ogrenciDrumumYazdir(Ogrenci &ogr)
//   Tek ogrencinin durumunu ekrana yazar. void: deger dondurmez.
//   Ogrenci &ogr: REFERANS parametre; cagirirken verilen nesne
//   kopyalanmaz, ogr o nesnenin ikinci adi olur. Bu fonksiyon, asagidaki
//   tumOgrencilerDurumYazdir fonksiyonunun ICINDEN cagrildigi icin onun
//   ustunde tanimlanmalidir: derleyici dosyayi yukaridan asagi okur ve
//   bir fonksiyonu cagrildigi yerden once gormus olmalidir.
//   Suslu parantezler fonksiyon govdesini cevreler.
//
// SATIR: if (ogr.notOrtlama < 50)
//   Nokta operatoru ile referans uzerinden orijinal nesnenin notunu
//   okur. 50'den kucukse if blogu calisir; esit veya buyukse else'e gecilir.
//
// SATIR: cout << ogr.isim << " sinifta kaldi \n";
//   Isim ve mesaj yazilir. "\n" satir sonudur; "kaldi" ile "\n" arasindaki
//   bosluk da yazdirilir.
//
// SATIR: else
//   if kosulu yanlissa (not >= 50) calisacak blok. Onceki '}' if blogunu
//   kapatir, bu satirdaki suslu parantezler else blogunu cevreler.
//
// SATIR: cout << ogr.isim << " sinifi gecti, tebrikler!\n";
//   Gecen ogrencinin adi ve mesaji.
//
// SATIR: void tumOgrencilerDurumYazdir(Ogrenci student[], int size)
//   Butun dizinin durumunu yazar. Parametreler:
//   Ogrenci student[]: DIZI parametresi. Koseli parantezin ici bos, cunku
//   derleyici bunu Ogrenci* (ilk elemanin adresi) olarak yorumlar. Dizi
//   kopyalanmaz; fonksiyon, main'deki dizinin KENDI elemanlari ustunde
//   calisir. Parametre adinin (student) main'deki dizi adiyla (ogrenciler)
//   ayni olmasi gerekmez; ayni nesneye bakan iki farkli isimdir.
//   Dizi bilgisi tasimadigi icin fonksiyon icinde sizeof(student) dizinin
//   bayt sayisini degil bir adresin boyutunu verir; eleman sayisini bilmek
//   icin ikinci parametre olan int size gonderilir.
//   int size: eleman sayisi. Dongu siniri olarak kullanilir; boylece
//   fonksiyon her uzunluktaki dizi icin dogru calisir. Gercek dizi
//   uzunlugundan buyuk bir size gonderilirse dizinin disina okunur
//   (undefined behavior): size'in dogrulugu cagiranin sorumlulugundadir.
//
// SATIR: cout << "\n* * Ogrenci Durumlari * *\n";
//   Baslik yazar. Basta "\n" bir bos satir birakir, sonda "\n" basligi
//   listeden ayirir.
//
// SATIR: for (int i = 0; i < size; ++i)
//   i 0'dan size-1'e kadar degerler alir (dizi indeksleri 0'dan baslar;
//   size 3 ise 0, 1, 2). Sinir sabit 3 degil size'dir; sabit yazilsaydi
//   fonksiyon yalnizca 3 elemanli diziler icin dogru olurdu. ++i ile
//   i++ burada ayni sonucu verir: int icin fark yoktur. Suslu parantezler
//   dongu govdesini cevreler.
//
// SATIR: cout << student[i].ogrenciNo << " "
//   Tek bir cout deyiminin ilk parcasi. student[i], i. ogrencidir,
//   '.ogrenciNo' ile numarasina erisilir. Satir ';' ile bitmedigi icin
//   deyim asagida devam eder.
//
// SATIR: << student[i].isim << " "
//   Ayni deyimin devami: isim ve bir bosluk.
//
// SATIR: << student[i].notOrtlama << " ";
//   Ayni deyimin sonu: not ortalamasi ve bir bosluk. ';' deyimi bitirir.
//   Hepsi ayni satirda yazilir, cunku endl veya "\n" yoktur.
//
// SATIR: ogrenciDrumumYazdir(student[i]);
//   Tek-ogrenci fonksiyonunu cagirir. student[i] dizinin i. elemanidir
//   ve parametre referans oldugu icin kopya cikmaz: ogr, dizinin o
//   elemanidir. Fonksiyon durum mesajini ayni satirin devaminda yazar.
//   Bir fonksiyonun icinden baska fonksiyon cagrilmis olur. Bu yuzden
//   cikti satiri su sekilde olusur: "numara isim not " + durum mesaji.
//
// SATIR: int main()
//   Programin giris noktasi; isletim sistemi calistirmaya buradan baslar.
//   Suslu parantezler main'in govdesini cevreler.
//
// SATIR: Ogrenci ogrenciler[3]
//   Ogrenci tipinde 3 elemanli dizi: 3 nesne bellekte art arda tek blok
//   halinde ayrilir. Bu satirdan sonra '=' yoktur; asagidaki suslu parantez
//   dogrudan ilk degerleri verir (C++11 ve sonrasinda gecerli).
//
// SATIR: { 202426054,"Emrah Safak", 87.31 },
//   Dizinin ilk elemani. Ic suslu parantez BIR struct'in ilk degerleridir:
//   degerler uyelerin tanim sirasina gore eslesir (numara, isim, not).
//   Dis suslu parantez dizinin kendisidir; her ic parantez bir elemandir.
//   Virgul elemanlari ayirir.
//
// SATIR: { 242344566,"Melih Demirel", 63.3 },
//   Ikinci eleman, ogrenciler[1].
//
// SATIR: { 244278482,"Tarik Kocak", 21.1 }
//   Ucuncu eleman, ogrenciler[2]. Sonda virgul yoktur. Ardindan gelen
//   '};' dizi ilk deger listesini ve deyimi bitirir.
//
// SATIR: tumOgrencilerDurumYazdir(ogrenciler, 3);
//   Fonksiyonu cagirir. ogrenciler (koseli parantezsiz) ifadesi, dizinin
//   ilk elemaninin adresine donusur (dizi->isaretci donusumu); dizi
//   kopyalanmaz. 3, eleman sayisidir. Ekran ciktisi:
//   (bos satir)
//   * * Ogrenci Durumlari * *
//   202426054 Emrah Safak 87.31 Emrah Safak sinifi gecti, tebrikler!
//   242344566 Melih Demirel 63.3 Melih Demirel sinifi gecti, tebrikler!
//   244278482 Tarik Kocak 21.1 Tarik Kocak sinifta kaldi
//
// SATIR: return 0;
//   main'den isletim sistemine 0 (basarili) doner. Altindaki bos
//   satirlar ve son '}' main'i kapatir; ogrenciler dizisi burada omrunu
//   tamamlar.
//
// KOD SIRASI KURALI (derleyici yukaridan asagi okur):
//   1) struct Ogrenci en uste: iki fonksiyon da onu parametre olarak kullanir.
//   2) ogrenciDrumumYazdir, tumOgrencilerDurumYazdir'in ustune: onu cagirir.
//   3) tumOgrencilerDurumYazdir, main'in ustune: main onu cagirir.
//   Bir tanimi kullanildigi yerden sonraya yazarsan derleyici onu henuz
//   gormemis olur ve "tanimli degil" hatasi verir (bu hatalar asagida,
//   gercek derleyici mesajlariyla gosterilmistir):
//     ogrenciDrumumYazdir, tumOgrencilerDurumYazdir'dan sonraya tasinirsa:
//     HATA (g++): 'ogrenciDrumumYazdir' was not declared in this scope
//     struct Ogrenci, fonksiyonlardan sonraya tasinirsa:
//     HATA (g++): 'Ogrenci' was not declared in this scope
//
// COMPILE: g++ -std=c++17 -Wall -Wextra parameter.cpp -o program
