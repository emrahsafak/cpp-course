#include <iostream>
using namespace std;

// =====================================================================
// 0. HARITA
// =====================================================================
// Bu dosya: bellek modeli + pointer'in temelleri. Diziler 02'de,
// new/delete 03'te, stack/heap 06'da.
//
// Bolumler:
//   1. Bellek: bayt, adres, sizeof                       [CEKIRDEK]
//   2. Bellek hic bos degildir: cop deger ve 0xCC        [ANLA]
//   3. Sanal adres, ASLR, pointer hatasi neyi bozar?     [ANLA]
//   4. Isimler yer kaplamaz; compile time vs run time    [ANLA]
//   5. Terminoloji: tur mu, degisken mi, * mi?           [CEKIRDEK]
//   6. & ve *: baglam kurali, p ile *p                   [CEKIRDEK]
//   7. Pointer'in turu neden var? Boyut ve okuma         [CEKIRDEK]
//   8. Oku cevirmek (p = &x) vs hedefe yazmak (*p = 20)  [CEKIRDEK]
//   9. Baslatma, nullptr, int* a, b tuzagi               [CEKIRDEK]
//  10. Fonksiyona gondermek: value, pointer, reference   [CEKIRDEK]
//  11. lvalue / rvalue: neden derlenmez?                 [ANLA]
//  12. const ve pointer: const int* vs int* const        [CEKIRDEK]
//  13. Iz surme alistirmalari (yaptigin hatalardan)      [CEKIRDEK]
//  14. Tur boyutlari tablosu                             [REFERANS]
//
// Okuma rotasi:
//   1. gecis (kod yazmaya yeter): 1 -> 5 -> 6 -> 7 -> 8 -> 9 -> 10 -> 12 -> 13
//   2. gecis (nedenini anlamak):  2 -> 3 -> 4 -> 11
//   Asla ezberlenmez: 14
//
// Her seyi unutursan bu uc cumle kalsin:
//   - p adres, *p o adresteki deger. "p nedir?" sorusunda once TURE bak:
//     sonu * ile bitiyorsa cevap bir adrestir.
//   - p = ... oku cevirir; *p = ... hedefe yazar.
//   - Fonksiyona her zaman KOPYA gider; pointer'da kopyalanan sey adrestir.
//
// Takildiginda: okumayi birak, 5 satir yaz, &x / p / *p bas, ciktiya bak.
//
// Ders notu -> bu dosya:
//   lesson-15-pointers/01_pointers.cpp         -> 5, 6, 8
//   lesson-15-pointers/02_pointersExample.cpp  -> 10
//   lesson-15-pointers/04_pointersExam.cpp     -> 13
//   lesson-14-.../callbyvalude&referance.cpp   -> 10, 11
//   lesson-12-const&static/01_const.cpp        -> 12
//
// Notta iki tur kutu var:
//   TAKILDIGIN YER : kafandaki yanlis model, kelimesi kelimesine.
//   OTURTAN        : onu duzelten aciklama.

// =====================================================================
// 1. BELLEK: BAYT, ADRES, SIZEOF  [CEKIRDEK]
// =====================================================================
// Bellek, uzun bir BAYT rafidir. Her baytin kendi numarasi (adresi)
// vardir; yan yana iki baytin adresi 1 farklidir. Dort baytlik hazir
// gruplar yoktur.
//
// Bir degisken, TURUNUN belirledigi kadar ARDISIK bayt kaplar:
//   char 1, int 4, double 8.
// Degiskenin adresi = ILK baytinin adresi.
//
//   int x = 30;   x 1000'de baslasin:
//   adres  1000 1001 1002 1003
//          [------- x -------]     x'in adresi 1000, 4 bayt
//
// RAM = otopark benzetmesi: adres = park yeri numarasi, deger = arac.
//
// TAKILDIGIN YER: "5 int 20 bayt olmali, senin tablon 1016'da bitiyor?"
// OTURTAN       : tablolarda yazan BASLANGIC adresleridir. arr[4] 1016'da
//                 BASLAR, 1016-1019'u kaplar; dizi 1000-1019 = 20 bayt.
//
// Sadece dizi elemanlarinin yan yana olmasi garantidir. Ayri ayri
// tanimlanan degiskenlerin arasina derleyici bosluk koyabilir, sirasini
// degistirebilir.
// Boslugun sebebi ALIGNMENT (hizalama): bir int'in adresi 4'un, bir
// double'in adresi 8'in kati olmak zorundadir (x64). CPU hizali bir kutuyu
// tek erisimde okur. char'dan sonra int gelirse aradaki 3 bayt bos kalir.
// (Struct'larda sizeof'un beklenenden buyuk cikmasinin sebebi de bu.)
//
// TUZAK: adres yazdirmak. cout << &x adres basar, ama cout << &c (c bir
// char) BASMAZ: cout char* gorunce onu bir yazi (C-string) sanar ve '\0'
// bulana kadar bellegi okur -> cop karakterler, UB. Pointer'in turu,
// cout'un o adresi nasil YORUMLAYACAGINI da belirler (bkz. 7).
// Cozum: adresi turu olmayan bir adrese cevir: static_cast<const void*>(&c).
//
// sizeof(T): bir T kac bayt kaplar? Tahmin etme, olc (bkz. 14).

namespace bellek {
    void demo()
    {
        cout << "--- 1. Bellek ---" << endl;
        int x = 30;
        char c = 'A';
        double d = 1.5;
        cout << "  sizeof(int) = " << sizeof(x)
             << ", sizeof(char) = " << sizeof(c)
             << ", sizeof(double) = " << sizeof(d) << endl;
        cout << "  x'in adresi: " << &x << endl;
        // cout << &c;   UB: char* bir yazi sanilir
        cout << "  c'nin adresi: " << static_cast<const void*>(&c) << endl;

        int arr[3] = { 1, 2, 3 };
        for (int i = 0; i < 3; i++)
        {
            cout << "  arr[" << i << "] baslangic adresi: " << &arr[i] << endl;
        }
        // adresler 4'er artar: her int 4 bayt
        cout << endl;
    }
}

// =====================================================================
// 2. BELLEK HIC BOS DEGILDIR: COP DEGER VE 0xCC  [ANLA]
// =====================================================================
// Her bit her an 0 ya da 1'dir. "Bos" bayt yoktur; her baytta HER ZAMAN
// bir deger vardir.
//
// TAKILDIGIN YER: "Kimsenin kullanmadigi bir adreste ne var?"
// OTURTAN: dort katmanli zincir.
//   1. Donanim: DRAM hucresi = transistor + kondansator. Acilista yuk
//      durumu belirsizdir; anlamsiz bitler. Elektrik gidince silinir
//      (volatile).
//   2. Isletim sistemi: Windows programa bellegi 4 KB'lik SAYFALAR halinde
//      verir ve once SIFIRLAR. Guvenlik: bir program digerinin artigini
//      okuyamasin.
//   3. Program ici: C++ bir kutuyu birakirken SILMEZ (hiz icin). Bir
//      fonksiyonun stack yeri eski degerini tutar; ayni yeri kullanan
//      sonraki fonksiyon onu gorur. Bu = COP DEGER (garbage value).
//   4. VS Debug, baslatilmamis stack'i bilerek 0xCC ile boyar.
//      int olarak okununca 0xCCCCCCCC = -858993460. Bir uyari boyasi;
//      hata kodu degil. Release'de yok.
//
// DENEY (video 76): int x tek bir degiskenken *(p + 1) okudun.
//   VS ciktisi: -858993460  -> x'in yanindaki 4 bayt kimsenin degil,
//   Debug boyasi okundu. Ayni satir g++ ile rastgele sayilar basti:
//   sonuc ortama bagli = undefined behavior.
//     int x = 30;
//     int* p = &x;
//     // cout << *(p + 1);   UB: x'in disi, sahibi olmayan bayt'lar

// =====================================================================
// 3. SANAL ADRES, ASLR, POINTER HATASI NEYI BOZAR?  [ANLA]
// =====================================================================
// - Ekranda gordugun adresler (000000A1B2CFF6E4) SANAL adreslerdir.
//   Isletim sistemi onlari fiziksel RAM'e esler. Her program kendi
//   adres alanini gorur.
// - ASLR: x'in adresi her calistirmada degisir (guvenlik). Ama AYNI
//   calistirma icinde iliskiler sabittir: p == &x, p + 1 == 4 bayt sonra.
// - Pointer hatasi sadece SENIN calisan programini cokertir ya da sessizce
//   bozar. Visual Studio'yu, .cpp dosyani ya da bilgisayari bozamaz
//   (istisna: isletim sistemi surucusu / gomulu sistem). Yeniden baslat =
//   temiz bellek.
// - Cokmeyen program dogru calisiyor demek DEGILDIR.

// =====================================================================
// 4. ISIMLER YER KAPLAMAZ; COMPILE TIME VS RUN TIME  [ANLA]
// =====================================================================
// Calisma aninda isim yoktur. Derleyici isimleri konumlara cevirir;
// bellekte sadece ICERIKLER yer kaplar.
//   int arr[3]  -> 12 bayt, "arr" icin ayrica kutu YOK.
//   int* p      -> p gercek bir 8 baytlik kutudur (icinde adres var).
//
// Compile time (derleme ani) sabitler: isimler, turler, boyutlar
// (sizeof), GORECELI yerlesim ("fonksiyonun stack alaninin 20 bayt
// icinde"), tur kontrolleri.
// Run time (calisma ani) belirler: MUTLAK adresler (isletim sistemi +
// ASLR), kutulardaki degerler, dolayisiyla pointer'in tuttugu adres.
// "Derleyici haritayi cizer; isletim sistemi haritayi bellekte nereye
//  serecegine karar verir."

// =====================================================================
// 5. TERMINOLOJI: TUR MU, DEGISKEN MI, * MI?  [CEKIRDEK]
// =====================================================================
// TAKILDIGIN YER (sirayla sordugun sorular):
//   - "ptr diye tanimladik, pointer o mu?"
//   - "Pointer bir degiskense nasil ayni zamanda tur oluyor?"
//   - "int* = ptr mi yani?"
// OTURTAN: "pointer" bir KATEGORI kelimesidir, "sayi" gibi.
//
//   kategori   tur              degisken
//   sayi       int, double      x = 5
//   pointer    int*, double*    p = &x
//
//   int    -> tam sayi turu
//   int*   -> int'in adresini tutan tur      <- pointer TURU
//   p      -> o turden bir degiskenin ADI    <- pointer DEGISKENI
//
// - p siradan bir kutudur: icinde bir adres var, kendi adresi de var (&p).
// - ptr, p, adres, emrah... isim hicbir sey ifade etmez. Pointer'ligi
//   yaratan, tanimdaki * ile olusan TUR.
// - "p bir pointer" = "p'nin turu int*".
// - T degisken -> T* pointer: double d; -> double* pd = &d;

// =====================================================================
// 6. & VE *: BAGLAM KURALI, p ILE *p  [CEKIRDEK]
// =====================================================================
// Ayni sembol, iki farkli yerde iki farkli anlam:
//
//   nerede                 *                       &
//   TIP tanimi (int* p)    "p bir pointer"         "r bir reference" (int& r)
//   IFADE (*p, &x)         "adresteki degere git"  "adresini al"
//
// & ile * ters oklardir:
//   &x : deger -> adres   (x'in adresi)
//   *p : adres -> deger   (p'deki adresteki deger)
//
//   int x = 30;
//   int* p = &x;
//   p   == &x   (bir ADRES)
//   *p  == x    (bir DEGER, 30)
//   &p          (p'nin KENDI kutusunun adresi; x ile ilgisi yok)
//
// TAKILDIGIN YER: "biz niye ptr'de * kullaniyoruz, & ayni sey demekse
//                 & ptr demek mi?"
// OTURTAN: & adres URETIR, int* onu SAKLAR, *p onu KULLANIR. Ucu farkli
//          isler, birbirinin yerine gecmez.
//
// Okuma hilesi: int *p; satirini "*p bir int'tir" diye oku. Tanim,
// kullanimi taklit eder.

namespace baglam {
    void demo()
    {
        cout << "--- 6. & ve * ---" << endl;
        int x = 30;
        int* p = &x;
        cout << "  x  = " << x << endl;
        cout << "  &x = " << &x << endl;
        cout << "  p  = " << p << "   (ayni adres)" << endl;
        cout << "  *p = " << *p << "   (ayni deger)" << endl;
        cout << "  &p = " << &p << "   (p'nin kendi kutusu, baska adres)" << endl;
        cout << endl;
    }
}

// =====================================================================
// 7. POINTER'IN TURU NEDEN VAR? BOYUT VE OKUMA  [CEKIRDEK]
// =====================================================================
// Iki ayri kutu, iki ayri boyut kurali:
//   p   : adres tutar. x64'te her adres 8 bayt. int*, double*, char*:
//         hepsi 8. (Adres, gittigi yer kulube de saray da olsa ayni
//         formatta yazilir.)
//   *p  : gosterilen kutu. Boyutu TURUNE gore: int 4, double 8.
//
// TAKILDIGIN YER: "Pointer'lar turden bagimsiz 8 bayt; tabloda neden
//                 int'li olan 4?"
// OTURTAN: tabloda ptr1 (8) ve *ptr1 (4) iki ayri satirdi. 4 olan
//          pointer degil, gosterdigi int.
//
// Pointer'in turu o halde ne ise yarar? Boyut icin degil:
//   *p    -> kac bayt okunacak, nasil yorumlanacak (int* 4, double* 8)
//   p + 1 -> kac bayt ilerlenecek (02'de)
//
// sizeof(*ptr1) neden guvenli? sizeof operandini CALISTIRMAZ. Sonuc
// derleme aninda sadece TURDEN hesaplanir (bkz. 4): *ptr1'in turu int ->
// 4. Bu yuzden ptr1 nullptr olsa bile sizeof(*ptr1) UB degildir; *ptr1'i
// gercekten okumak ise UB olurdu.
//
// Neden double* p = &intDegisken; derlenmez?
//   double d = 13;      DEGER donusumu: bitler yeni formata yeniden yazilir.
//   double* p = &i;     AYNI bayt'lari baska tur gibi OKUMAK olurdu.
//   Benzetme: mV'u V'a cevirmek (donusum) vs mV verisinin uzerine "V"
//   etiketi yapistirmak (yanlis yorum).
//   // int i = 1; double* d = &i;
//   // HATA (g++): cannot convert 'int*' to 'double*' in initialization

namespace boyut {
    void demo()
    {
        cout << "--- 7. Boyutlar ---" << endl;
        int* ptr1 = nullptr;
        double* ptr2 = nullptr;
        int i = 20;
        double d = 7.8;
        ptr1 = &i;
        ptr2 = &d;
        cout << "  sizeof(ptr1) = " << sizeof(ptr1) << ", sizeof(*ptr1) = " << sizeof(*ptr1) << endl;
        cout << "  sizeof(ptr2) = " << sizeof(ptr2) << ", sizeof(*ptr2) = " << sizeof(*ptr2) << endl;
        int* bos = nullptr;
        cout << "  bos nullptr, sizeof(*bos) = " << sizeof(*bos) << " (hic okunmadi)" << endl;
        // x64: 8 4 / 8 8. *ptr2'nin 8 olmasi tesaduf: double da 8 bayt.
        cout << endl;
    }
}

// =====================================================================
// 8. OKU CEVIRMEK VS HEDEFE YAZMAK  [CEKIRDEK]
// =====================================================================
//   p = &y;    pointer'in KENDISI degisir: artik y'yi gosterir.
//   *p = 31;   HEDEF degisir: y'nin kutusuna 31 yazilir.
// Eski hedef, kendisine yazilani korur.
//
// Ders notu 01_pointers.cpp'nin akisi:
//   ptr = &y;  *ptr = 31;  -> y = 31
//   ptr = &x;  *ptr = 62;  -> x = 62, y hala 31
//
// Her *p = ... satirinda sor: "KIMIN kutusu degisti?"

namespace okhedef {
    void demo()
    {
        cout << "--- 8. Ok cevirme vs hedefe yazma ---" << endl;
        int x = 4;
        int y = 12;
        int* ptr = &y;
        *ptr = 31;            // y degisti
        ptr = &x;             // ok cevrildi
        *ptr = 62;            // x degisti
        cout << "  x = " << x << ", y = " << y << endl;   // 62, 31
        cout << endl;
    }
}

// =====================================================================
// 9. BASLATMA, NULLPTR, int* a, b TUZAGI  [CEKIRDEK]
// =====================================================================
// - int* p;  icinde cop bir adres var. Atanmadan *p kullanmak = UB.
//   Tanimlarken bagla: int* p = &x;  hedef yoksa: int* p = nullptr;
// - nullptr'i dereference etmek de UB'dir. Pratikte genelde coker (isletim
//   sistemi 0 civarindaki sayfayi hic map etmez, erisim donanimda yakalanir)
//   ama garanti yok: optimizer "*p yapildiysa p null olamaz" diye sonraki
//   if (p == nullptr) kontrolunu silebilir.
//   nullptr'in asil avantaji COKMESI degil, KONTROL EDILEBILMESI:
//   if (p != nullptr) *p = 5;  -> cop adres boyle yakalanamaz.
// - NULL eski C makrosu (0). Modern C++: nullptr (tur guvenli).
// - TUZAK: int* a, b;  sadece a pointer, b siradan int.
//   * degiskene yapisir, ture degil. Kural: satir basina tek pointer.
// - p = 17;  derlenmez: 17 bir int, adres degil.
//   // int x = 1; int* p = &x; p = 17;
//   // HATA (g++): invalid conversion from 'int' to 'int*'
//   Dogrusu *p = 17;  (p gecerli bir yeri gosteriyorsa).
//   int* kutusu sadece adres kabul eder: &x, dizi adi, new, nullptr.
//
// TAKILDIGIN YER: ptr++ satirina "tanimlama" dedin.
// OTURTAN: TANIMLAMA degiskeni yaratir (int* ptr = arr;). ATAMA var
//          olana yeni deger yazar (ptr++, p = &x).

namespace baslatma {
    void demo()
    {
        cout << "--- 9. int* a, b tuzagi ---" << endl;
        int* a, b;   // a: int*, b: int
        a = nullptr;
        b = 0;
        cout << "  sizeof(a) = " << sizeof(a) << ", sizeof(b) = " << sizeof(b) << endl;   // 8 4
        if (a != nullptr)
        {
            *a = 5;   // nullptr ise buraya hic girilmez
        }
        cout << "  a nullptr, kontrol sayesinde dokunulmadi; b = " << b << endl;
        cout << endl;
    }
}

// =====================================================================
// 10. FONKSIYONA GONDERMEK: VALUE, POINTER, REFERENCE  [CEKIRDEK]
// =====================================================================
// Her cagri, argumani parametreye KOPYALAR. Gizli satir:
//   f(x)  ->  int x_ = x;
//
// TAKILDIGIN YER: "x ile x_ farkli, x_ neden 30'la basliyor?" ve
//                 "hem x_'yi hem *p'yi 30'la mi baslatiyorum?"
// OTURTAN: gizli satir. x_ parantezin icindekiyle baslar (f(5) -> 5).
//          Pointer versiyonunda p 30'la DEGIL, x'in ADRESIYLE baslar;
//          *p deyince o adrese gidip 30'u okursun.
//
//   value    void f(int x_)   kopyanin kendisi. Disari sadece return ile.
//   pointer  void f(int* p)   adresin kopyasi. *p orijinale ulasir.
//   reference void f(int& r)  orijinalin ikinci adi; * gerekmez.
//
// "Pointer da value ile gecer; kopyalanan sey bir ADRES." Ev adresini
// kagida yazip vermek: kagit kopya, ama goturdugu ev ayni ev.
//
// Modern kural: degistirmek icin int& kullan. Pointer'i, "hicbir sey"
// (nullptr) gonderilebilecekse ya da baska bir yeri gostermesi
// gerekecekse sec.
// Performans: tek bir int icin fark yok. Kazanc buyuk veride (buyuk
// dizi/struct), cunku sadece 8 baytlik adres kopyalanir.

namespace gonderim {
    int degerle(int x_) { x_ = 32; return x_; }
    void pointerla(int* p) { *p = 36; }
    void referansla(int& r) { r = 40; }

    void demo()
    {
        cout << "--- 10. Value / pointer / reference ---" << endl;
        int x = 30;
        int sonuc = degerle(x);
        cout << "  degerle   : x = " << x << " (degismedi), donen = " << sonuc << endl;
        pointerla(&x);
        cout << "  pointerla : x = " << x << endl;
        referansla(x);
        cout << "  referansla: x = " << x << endl;
        cout << endl;
    }
}

// =====================================================================
// 11. LVALUE / RVALUE: NEDEN DERLENMEZ?  [ANLA]
// =====================================================================
// lvalue: adresi olan, kalici bir kutu (x, arr[1], *p).
// rvalue: kutusu olmayan gecici deger (4, x + 1).
//
//   // int& o = 4;
//   // HATA (g++): cannot bind non-const lvalue reference of type 'int&'
//   //             to an rvalue of type 'int'
//   Reference var olan bir kutunun ikinci adidir; 4'un kutusu yok.
//
//   const int& o = 4;   derlenir: gecici bir kutu acilir, o salt okunur.
//
//   // int* p = &4;
//   // HATA (g++): lvalue required as unary '&' operand
//   Kutusu olmayanin adresi de alinamaz. Ayni sebep.

// =====================================================================
// 12. CONST VE POINTER  [CEKIRDEK]
// =====================================================================
// Pointer'da iki sey sabitlenebilir: HEDEF ya da OK. Kural: const,
// SOLUNDAKINE yapisir (solunda bir sey yoksa sagindakine).
//
//   yazim                  *p = ...   p = ...   okunusu
//   int* p                 serbest    serbest   normal
//   const int* p           YASAK      serbest   "const int'i gosteren pointer"
//   int* const p           serbest    YASAK     "sabit pointer"
//   const int* const p     YASAK      YASAK     ikisi de sabit
//
// Sagdan sola oku: int* const p -> "p, sabit bir, int pointer'i".
//
//   // const int* p = &x; *p = 5;
//   // HATA (g++): assignment of read-only location '* p'
//   // int* const q = &x; q = &y;
//   // HATA (g++): assignment of read-only variable 'q'
//
// En cok nerede? Fonksiyon parametresinde:
//   void yazdir(const int* dizi, int n);
// "Bu fonksiyon dizini OKUR ama DEGISTIRMEZ" sozu. Reference'ta karsiligi
// const int&. Kural: degistirmeyeceksen const koy.
// const int* p, x'i sabit yapmaz; sadece "p uzerinden yazma" yasaklanir.

namespace sabit {
    void yazdir(const int* dizi, int n)
    {
        cout << "  ";
        for (int i = 0; i < n; i++)
        {
            cout << dizi[i] << " ";
        }
        cout << endl;
    }

    void demo()
    {
        cout << "--- 12. const ve pointer ---" << endl;
        int x = 1;
        int y = 2;
        const int* hedefiSabit = &x;
        hedefiSabit = &y;                 // ok cevrilebilir
        int* const okuSabit = &x;
        *okuSabit = 10;                   // hedefe yazilabilir
        cout << "  *hedefiSabit = " << *hedefiSabit << ", x = " << x << endl;
        int arr[3] = { 7, 8, 9 };
        yazdir(arr, 3);
        cout << endl;
    }
}

// =====================================================================
// 13. IZ SURME ALISTIRMALARI  [CEKIRDEK]
// =====================================================================
// Senin tekrarlayan hata deseni: kodu ilk degerlerden okuyup DURUMU
// DEGISTIREN satirlari atlamak, ya da adres sorulurken deger soylemek.
//
// 13.1 (senin hatan: *k = 50'yi atladin)
//   int a = 5;  int* k = &a;  *k = 50;  cout << a;
//   Cevap: 50. *k = 50, a'nin kutusuna yazdi.
//
// 13.2 (video 77 sinavi, senin hatan: "z = 15")
//   int x = 7;  int* p = &x;  int y = *p + 8;
//   int* z = &y;  int w = *z + 5;  cout << w;
//   y = 15, w = 20 (dogru bildin). z = 15 YANLIS: z'nin turu int*,
//   yani z bir ADRES (y'nin adresi). *z = 15.
//   Kural: "z nedir?" -> once z'nin turune bak.
//
// 13.3 (oku cevirme)
//   int a = 1;  int b = 2;  int* p = &a;
//   *p = 10;  p = &b;  *p = 20;  p = &a;
//   cout << *p << " " << a << " " << b;
//   Cevap: 10 10 20.

namespace iz {
    void demo()
    {
        cout << "--- 13. Iz surme cevaplari ---" << endl;
        int a = 5;
        int* k = &a;
        *k = 50;
        cout << "  13.1: " << a << endl;

        int x = 7;
        int* p = &x;
        int y = *p + 8;
        int* z = &y;
        int w = *z + 5;
        cout << "  13.2: w = " << w << ", *z = " << *z << ", z = " << z << " (adres)" << endl;

        int a2 = 1;
        int b2 = 2;
        int* q = &a2;
        *q = 10;
        q = &b2;
        *q = 20;
        q = &a2;
        cout << "  13.3: " << *q << " " << a2 << " " << b2 << endl;
        cout << endl;
    }
}

// =====================================================================
// 14. TUR BOYUTLARI TABLOSU  [REFERANS]
// =====================================================================
// !! Ezberlenmez. Ne ise yarar: "bu kutu kac bayt?" sorusunda acilir.
// Akilda kalacak tek kural: her pointer 8 bayt (x64); gerisini sizeof
// ile olc.
//
//   tur          bayt (x64)
//   char         1
//   bool         1
//   short        2
//   int          4
//   float        4
//   long         4 (Windows) / 8 (Linux)   <- standart sabitlemiyor
//   long long    8
//   double       8
//   T* (her tur) 8

int main()
{
    bellek::demo();
    baglam::demo();
    boyut::demo();
    okhedef::demo();
    baslatma::demo();
    gonderim::demo();
    sabit::demo();
    iz::demo();
    return 0;
}

// COMPILE: g++ -std=c++17 -Wall -Wextra "001_detailedMemory&Pointers.cpp" -o program
