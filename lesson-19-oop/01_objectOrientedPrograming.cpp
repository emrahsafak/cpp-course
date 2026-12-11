// HARITA
// OOP (Object Oriented Programming) bolumunun ilk notu. Uc soruya cevap:
//   - OOP hangi problemi cozmek icin var?
//   - class ve object tam olarak nedir, bellekte ve derleyicide neye denk gelir?
//   - bir object'in fonksiyonu "kendi verisini" nasil bulur?
//
// Her sey unutulursa akilda kalacak 3 cumle:
//   1. class bir TIP'tir (int gibi). Sadece derleme zamaninda yasar,
//      calisma aninda bellekte yer kaplamaz.
//   2. object o tipten bir DEGISKENDIR: kendi adresi, kendi veri kopyasi.
//   3. OOP'nin ilk kazanci: veri ile ona dokunma kurallari ayni yerde durur
//      ve kurallara uymayan kod DERLENMEZ.
//
// Onkosul: struct (bolum 18), pointer, adres ve -> (bolum 15).
//
// BUYUK RESIM: OOP'nin 4 ayagi. Bu not sadece ilkini kuruyor; digerleri
// sonraki notlarda bunun ustune biner.
//   1. Encapsulation : veri + kurallari tek kutuda, disariya sadece kapi.  <- BU NOT
//   2. Abstraction   : kullanan, kutunun icini bilmek zorunda kalmaz.
//   3. Inheritance   : yeni class, var olan bir class'in ustune kurulur.
//   4. Polymorphism  : ayni cagri, object'in gercek tipine gore farkli is yapar.

#include <iostream>
#include <string>

// ============================================================================
// 0. OOP NEDEN VAR: STRUCT ILE YASANAN PROBLEM
// ============================================================================
// Bolum 18'deki gibi bir banka hesabi struct'i dusun. Kural: bakiye asla
// negatif olamaz. Bu kurala "invariant" denir: object'in her an dogru olmasi
// gereken durum.
//
// struct ile kurali sadece bir fonksiyona (paraCek) yazabilirsin. Ama alan
// public oldugu icin programin HERHANGI bir satiri fonksiyonu atlayip
// bakiye'ye dogrudan yazabilir. Kural bir "rica"dir, derleyici korumaz.
// 10 satirlik programda sorun degil; 50.000 satirda bakiye'nin neden -300
// oldugunu bulmak icin bakiye'ye yazan HER satiri aramak zorundasin.

namespace demo0 {

struct Hesap {
    double bakiye = 0;
};

bool paraCek(Hesap& h, double miktar) {   // kural burada
    if (miktar > h.bakiye) return false;
    h.bakiye -= miktar;
    return true;
}

void calistir() {
    std::cout << "--- demo0: struct ile kural korunamiyor ---\n";
    Hesap h;
    h.bakiye = 100;
    std::cout << "kuralla 500 cek: " << std::boolalpha << paraCek(h, 500)
              << ", bakiye=" << h.bakiye << "\n";
    h.bakiye -= 500;   // kurali atlayan satir: derleyici hicbir sey demez
    std::cout << "kurali atlayinca bakiye=" << h.bakiye << "\n";
}

} // namespace demo0

// OOP'nin cevabi: veriyi kilitle (private), ona dokunan TEK yol kurali
// iceren fonksiyon olsun. O zaman bakiye'nin yanlis olmasinin tek olasi
// sebebi o fonksiyondur; arama alani 50.000 satirdan 5 satira iner.
// Bu notun geri kalani bunun nasil calistigini adim adim kuruyor.

// ============================================================================
// 1. CLASS = PLAN, OBJECT = PLANDAN URETILEN SEY
// ============================================================================
// Bir araba fabrikasi dusun: tek bir cizim (class), ondan uretilen kirmizi,
// mavi, yesil arabalar (object'ler). Cizim surulmez; araba surulur. Bir
// cizimden 4 de 100 de araba cikar.
//
// Benzetmenin sakladigi kritik detay: C++'ta cizim derleme bitince ORTADAN
// KALKAR.
// - Derleme zamani (compile time): derleyici class tanimini okur ve ogrenir:
//   "bir Otomobil kac byte, hangi alan hangi offset'te, hangi fonksiyonlar
//   var, kim neye erisebilir". Bu bilgi makine koduna gomulur.
// - Calisma zamani (run time): exe'de "Otomobil" diye bir sey yoktur. Sadece
//   "su adresten itibaren 32 byte ayir, 8. byte'a yaz" gibi komutlar vardir.
//
// C# farki: Unity'de typeof(Car) ile calisma aninda class'i sorgulayabilirsin
// (reflection), cunku .NET class bilgisini exe'de tasir. C++ tasimaz.

// ============================================================================
// 2. CLASS ZATEN BILDIGIN BIR SEY: STRUCT
// ============================================================================
// Bolum 18'de struct yazdin. C++'ta struct ile class ARASINDA TEK FARK var:
// varsayilan erisim.
//   struct -> uyeler varsayilan olarak public (disaridan erisilebilir)
//   class  -> uyeler varsayilan olarak private (sadece class'in kendi
//             fonksiyonlari erisebilir)
// Bunun disinda ikisi derleyici icin ayni seydir. Yani OOP'ye "yeni bir
// mekanizma" ile girmiyorsun; struct'a iki yetenek ekliyorsun:
//   a) veriye kimin dokunabilecegini kontrol etmek (bolum 4)
//   b) veriyle calisan fonksiyonlari verinin yanina koymak (bolum 5)

namespace demo2 {

struct KartS {   // struct: alan varsayilan public
    int deger;
};

class KartC {    // class: alan varsayilan private
    int deger;   // disaridan erisilemez
public:
    void ayarla(int d) { deger = d; }
    int  oku() const   { return deger; }
};

void calistir() {
    std::cout << "--- demo2: struct vs class ---\n";

    KartS s;
    s.deger = 5;            // OK: public
    std::cout << "struct deger: " << s.deger << "\n";

    KartC c;
    // c.deger = 5;
    // MSVC: error C2248: 'demo2::KartC::deger': cannot access private
    //       member declared in class 'demo2::KartC'
    // g++ : error: 'int demo2::KartC::deger' is private within this context
    c.ayarla(5);            // tek yol: class'in izin verdigi kapi
    std::cout << "class deger : " << c.oku() << "\n";
}

} // namespace demo2

// ============================================================================
// 3. CLASS BELLEK KAPLAMAZ, HER OBJECT KENDI KOPYASINI TASIR
// ============================================================================
// "4 araba urettim" bellekte tam olarak su demek:
//
//   Otomobil a, b;   satirindan sonra stack (yaklasik):
//
//   adres        icerik
//   +----------+----------------------+
//   | &a       | renk = "kirmizi"     |  <- a'nin kendi bellegi
//   |          | km   = 0             |
//   +----------+----------------------+
//   | &b       | renk = "mavi"        |  <- b'nin kendi bellegi
//   |          | km   = 0             |
//   +----------+----------------------+
//
//   "Otomobil" class'i bu tabloda YOK. Sadece a ve b var.
//
// Sonuc: a'nin rengini degistirmek b'yi etkilemez, cunku farkli adreslerde
// duran farkli byte'lar. Asagidaki demo bunu adreslerle kanitlar.

namespace demo3 {

class Otomobil {
public:
    std::string renk;
    int km = 0;     // default member initializer: her object 0 ile baslar
};

void calistir() {
    std::cout << "--- demo3: her object ayri bellek ---\n";

    Otomobil a;
    Otomobil b;
    a.renk = "kirmizi";
    b.renk = "mavi";
    a.km = 1500;    // sadece a'nin km alanina yazar

    std::cout << "a: " << a.renk << ", km=" << a.km << "\n";
    std::cout << "b: " << b.renk << ", km=" << b.km << "\n";

    // Adresler farkli mi? (degerlerin kendisi her calistirmada degisir,
    // o yuzden sadece karsilastirma sonucunu basiyoruz)
    std::cout << "&a != &b : " << std::boolalpha << (&a != &b) << "\n";

    // Bir object'in kac byte oldugu = alanlarinin toplami (+ hizalama).
    // sizeof(std::string) derleyiciye gore degisir (MSVC x64 Debug: 40,
    // g++: 32), o yuzden sabit sayi yazmak yerine iliskiyi test ediyoruz.
    std::cout << "sizeof(Otomobil) >= sizeof(string)+sizeof(int) : "
              << (sizeof(Otomobil) >= sizeof(std::string) + sizeof(int))
              << "\n";
}

} // namespace demo3

// TAKILABILECEGIN YER: "Fonksiyonlar da her object'e kopyalaniyor mu?"
// Hayir. Bir sonraki bolum bunu gosteriyor.

// ============================================================================
// 4. "TASARIMA SADIK KALMAK": DERLEYICI NEYE IZIN VERIR?
// ============================================================================
// Plan neye izin veriyorsa object onu yapabilir, gerisini yapamaz.
// Arabada: renk degisebilir (ama kurala gore), teker sayisi 4 ve sabit.
// Bu, demo0'daki problemin cozumudur.
//
// C++'ta bunun uc araci var:
//   - public  : herkes okuyup yazabilir         (izin VAR)
//   - private : sadece class'in fonksiyonlari   (izin KAPIDAN gecerek)
//   - const   : bir kez verilir, bir daha degismez (izin YOK)
//
// Neden renk'i public birakmiyoruz da private + boyaYap() yapiyoruz?
// Cunku kapi (fonksiyon) kural koyabilir. Public alan herkese "ne istersen
// yaz" der: a.renk = ""; da gecerli olur. Kapi ise bos rengi reddedebilir.
// Bu fikrin adi encapsulation: veri ile ona dokunma kurallari ayni yerde.

namespace demo4 {

class Otomobil {
private:
    std::string renk = "beyaz";   // degisebilir, ama sadece kapidan
public:
    const int tekerSayisi = 4;    // tasarimda sabit: hic degismez

    bool boyaYap(const std::string& yeniRenk) {
        if (yeniRenk.empty()) return false;   // kural: bos renk yok
        renk = yeniRenk;
        return true;
    }
    std::string rengiNe() const { return renk; }
};

void calistir() {
    std::cout << "--- demo4: izin verilen / verilmeyen degisiklik ---\n";

    Otomobil araba;
    std::cout << "fabrika cikisi: " << araba.rengiNe()
              << ", teker=" << araba.tekerSayisi << "\n";

    araba.boyaYap("yesil");               // izin var
    std::cout << "boyandi: " << araba.rengiNe() << "\n";

    bool sonuc = araba.boyaYap("");       // kapi kurali reddeder
    std::cout << "bos renk kabul edildi mi: " << std::boolalpha << sonuc
              << ", renk hala: " << araba.rengiNe() << "\n";

    // araba.renk = "mor";
    // g++ : error: 'std::string demo4::Otomobil::renk' is private within
    //       this context
    // MSVC: error C2248 (ayni anlam: private)

    // araba.tekerSayisi = 3;
    // g++ : error: assignment of read-only member
    //       'demo4::Otomobil::tekerSayisi'
}

} // namespace demo4

// Not: bu kurallar SADECE derleme zamaninda kontrol edilir (bolum 1).
// Calisma aninda private byte'lar diger byte'lardan farkli degildir;
// koruma, hatali kodun hic exe'ye donusmemesiyle saglanir.
// Yan etki: const bir uye alan, object'e baska bir object atamayi
// (a = b;) engeller, cunku atama tekerSayisi'ni da yazmak zorundadir.
// Gercek kodda sabitler genelde baska yolla (static constexpr) tutulur;
// burada fikri gostermek icin const yeterli.

// ============================================================================
// 5. FONKSIYONLAR NEREDE YASAR: GIZLI this POINTER'I
// ============================================================================
// Bolum 3'te gordun: her object kendi VERI kopyasini tasir. Fonksiyonlar
// ise kopyalanmaz: boyaYap()'in makine kodu exe'de TEK kez bulunur.
//
// Peki tek bir fonksiyon "hangi arabayi boyayacagini" nasil biliyor?
// Derleyici her uye fonksiyona gizli bir parametre ekler: cagiran
// object'in adresi. Adi `this`, tipi Otomobil*.
//
//   yazdigin:            a.boyaYap("yesil");
//   derleyicinin gordugu: Otomobil_boyaYap(&a, "yesil");
//
//   fonksiyonun icinde:   renk = yeniRenk;
//   gercekte:             this->renk = yeniRenk;   // (*this).renk
//
// Bu tam olarak bolum 15'te yaptigin seydir: bir struct'i fonksiyona
// pointer ile verip `->` ile alanina yazmak. Tek fark, pointer'i senin
// yerine derleyici geciriyor. (zamYap(Kitap*) ile a.zamYap() arasindaki
// fark sadece yazim farkidir.)

namespace demo5 {

class Otomobil {
public:
    std::string renk;
    // this = bu fonksiyonu cagiran object'in adresi; geri donduruyoruz ki
    // main tarafinda gercek adresle karsilastirabilelim
    const Otomobil* kimim() const {
        std::cout << "  ben " << renk << ", this == ";
        return this;
    }
};

class BosSinif {};   // hic alani yok

void calistir() {
    std::cout << "--- demo5: tek fonksiyon, farkli this ---\n";

    Otomobil a{"kirmizi"};
    Otomobil b{"mavi"};

    std::cout << std::boolalpha;
    bool ta = (a.kimim() == &a); std::cout << "&a : " << ta << "\n";
    bool tb = (b.kimim() == &b); std::cout << "&b : " << tb << "\n";

    // Kanit 1: fonksiyonlar object boyutuna eklenmez.
    // Otomobil'in boyutu sadece string kadar; kimim() yer kaplamiyor.
    std::cout << "sizeof(Otomobil) == sizeof(string): "
              << (sizeof(Otomobil) == sizeof(std::string)) << "\n";

    // Kanit 2: alani olmayan bir class'in object'i bile 1 byte'tir.
    // Neden 0 degil? Iki farkli object'in farkli adresi olmak ZORUNDA
    // (bolum 3: "object = kendi adresi olan sey"). 0 byte olsaydi
    // BosSinif x, y; ayni adrese duserdi.
    std::cout << "sizeof(BosSinif): " << sizeof(BosSinif) << "\n";
}

} // namespace demo5

// ============================================================================
// 6. OZETLE ZINCIR
// ============================================================================
// class yaz       -> derleyici boyutu, alanlarin yerini, izinleri ogrenir
// object olustur  -> o boyutta bellek ayrilir, alanlar baslangic degerini alir
// a.fonk() cagir  -> tek kopya fonksiyon, gizli this = &a ile calisir
// izinsiz erisim  -> derleme hatasi, exe hic olusmaz
//
// demo0'a donus: Hesap'i class yapip bakiye'yi private'a alirsan,
// h.bakiye -= 500; satiri artik derlenmez. Kural rica olmaktan cikar.
//
// Siradaki not icin acik soru: object olusturuldugu ANDA alanlar
// hangi degerle basliyor ve bunu kim belirliyor? (cevap: constructor)

int main() {
    demo0::calistir();
    demo2::calistir();
    demo3::calistir();
    demo4::calistir();
    demo5::calistir();
    return 0;
}

// CIKTI (g++ -std=c++17 -Wall -Wextra):
// --- demo0: struct ile kural korunamiyor ---
// kuralla 500 cek: false, bakiye=100
// kurali atlayinca bakiye=-400
// --- demo2: struct vs class ---
// struct deger: 5
// class deger : 5
// --- demo3: her object ayri bellek ---
// a: kirmizi, km=1500
// b: mavi, km=0
// &a != &b : true
// sizeof(Otomobil) >= sizeof(string)+sizeof(int) : true
// --- demo4: izin verilen / verilmeyen degisiklik ---
// fabrika cikisi: beyaz, teker=4
// boyandi: yesil
// bos renk kabul edildi mi: false, renk hala: yesil
// --- demo5: tek fonksiyon, farkli this ---
//   ben kirmizi, this == &a : true
//   ben mavi, this == &b : true
// sizeof(Otomobil) == sizeof(string): true
// sizeof(BosSinif): 1
