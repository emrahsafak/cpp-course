// HARITA
// 01'de object'i dogru kurmayi gorduk (constructor). Bu not, kurulduktan
// sonra ona KIMIN dokunabilecegini belirleyen kurali acar: public / private.
//   1. public / private ne yapar? Kontrolu KIM, NE ZAMAN yapar?
//   2. Kurala uymayan satir: C2248.
//   3. Erisim class'a gore verilir, object'e gore degil.
//   4. private'in asil kazanci: deger sadece setter'dan gecer, kural orada.
//   5. Kisa: parametre adi serbest, shadowing ve this->.
//   6. Tuzak: baslatilmamis public uye.
//
// Her sey unutulursa akilda kalacak 3 cumle:
//   1. public/private tamamen DERLEME ZAMANI kuralidir: .exe'de iz birakmaz,
//      bellek duzeni ve hiz ayni kalir.
//   2. private bir uyeye class DISINDAN adiyla dokunan satir derlenmez
//      (C2248). class'in kendi fonksiyonlari dokunabilir.
//   3. Kazanc gizlilik degil: uyeye yazan her yol class'in kendi
//      fonksiyonlarindan gecer, kural (invariant) orada korunur.
//
// Onkosul: 19/01 (invariant, this), 20/01 (constructor, initializer list).

#include <iostream>
#include <string>

// ============================================================================
// 1. public / private: DERLEYICININ ISIM KONTROLU
// ============================================================================
// class icindeki "public:" ve "private:" etiketleri (access specifier),
// kendisinden sonra gelen uyelerin ADININ nerede kullanilabilecegini soyler:
//   public : her yerde (main, baska fonksiyonlar, baska class'lar).
//   private: sadece bu class'in kendi uye fonksiyonlarinda.
//
// Kontrol derleyicinin isim cozme (name lookup) adiminda yapilir. Kod
// derlendikten sonra private alan, public alanla AYNI sekilde bellekte
// durur; calisma aninda "kilit" yoktur. Bu yuzden sizeof degismez.
//
// class ile struct arasindaki TEK fark varsayilan erisimdir:
//   class  { int a; };  // a private
//   struct { int a; };  // a public

namespace demo1 {

class HepsiPublic  { public:  int a = 0; int b = 0; };
class HepsiPrivate { private: int a = 0; int b = 0;
                     public:  int toplam() const { return a + b; } };

void calistir() {
    std::cout << "--- demo1: erisim bellegi degistirmez ---\n";
    std::cout << "  sizeof(HepsiPublic)=" << sizeof(HepsiPublic)
              << " sizeof(HepsiPrivate)=" << sizeof(HepsiPrivate) << "\n";
}

} // namespace demo1

// ============================================================================
// 2. KURALA UYMAYAN SATIR: C2248
// ============================================================================
//   class Otomobil {
//   private:
//       std::string model;
//   };
//   Otomobil oto;
//   oto.model = "BMW";
//
// MSVC:
//   error C2248: 'Otomobil::model': cannot access private member declared
//   in class 'Otomobil'
// (g++: 'std::string Otomobil::model' is private within this context)
//
// Hata DERLEME aninda gelir; .obj bile olusmaz. Okumak da yasak:
// std::cout << oto.model; ayni hatayi verir. Dis dunya bu alana ancak
// class'in public fonksiyonlari (getter/setter) uzerinden ulasir.

// ============================================================================
// 3. ERISIM CLASS'A GORE, OBJECT'E GORE DEGIL
// ============================================================================
// "private = bu object'in kendisi disinda kimse" DEGILDIR. Kural ismin
// hangi class'in kodunda yazildigina bakar. Otomobil'in uye fonksiyonu,
// BASKA bir Otomobil object'inin private alanina da dokunabilir.

namespace demo3 {

class Otomobil {
private:
    int beygir;
public:
    Otomobil(int b) : beygir(b) {}
    bool dahaGuclu(const Otomobil& diger) const {
        return beygir > diger.beygir;   // diger'in private'i: izinli
    }
};

void calistir() {
    std::cout << "--- demo3: ayni class, baska object ---\n";
    Otomobil a(200), b(150);
    std::cout << std::boolalpha << "  a, b'den guclu mu: " << a.dahaGuclu(b) << "\n";
}

} // namespace demo3

// ============================================================================
// 4. ASIL KAZANC: KURAL SETTER'DA, KIMSE ATLAYAMAZ
// ============================================================================
// beygir public olsaydi programin herhangi bir satiri oto.beygir = -50;
// yazabilirdi. private yapinca yazmanin tek yolu setBeygir kalir; kural
// oraya bir kez yazilir ve hicbir satir onu atlayamaz. Hatali deger
// gorulurse aranacak yer tek bir fonksiyondur.
//
// Constructor da bir yazma yoludur: kurali orada da uygulamak gerekir,
// yoksa object daha dogarken kurali bozabilir.
//
// Getter'in sonundaki const: bu fonksiyon object'i DEGISTIRMEZ sozu.
// const Otomobil& ile gelen bir object'te sadece const fonksiyonlar
// cagrilabilir; demo3'teki dahaGuclu da bu yuzden const.

namespace demo4 {

class Otomobil {
private:
    std::string model;
    int beygir = 0;
public:
    Otomobil(std::string m, int b) : model(m) { setBeygir(b); }

    void setBeygir(int b) {
        if (b < 0) { std::cout << "  reddedildi: " << b << "\n"; return; }
        beygir = b;
    }
    int getBeygir() const { return beygir; }
    const std::string& getModel() const { return model; }
};

void calistir() {
    std::cout << "--- demo4: kural tek yerde ---\n";
    Otomobil oto("BMW", -10);          // constructor da kuraldan gecer
    oto.setBeygir(200);
    oto.setBeygir(-50);
    std::cout << "  " << oto.getModel() << " " << oto.getBeygir() << "\n";
    // oto.beygir = -50;               // C2248: kural atlanamaz
}

} // namespace demo4

// ============================================================================
// 5. KISA: PARAMETRE ADI, SHADOWING, this->
// ============================================================================
// Parametre adi serbesttir; derleyici fonksiyonu adi + parametre TIPLERI
// ile tanir. .h'deki bildirimde parametre adi yok sayilir (hic
// yazilmayabilir), .cpp'deki tanimdaki ad gecerlidir.
//
// Parametre uyeyle ayni adi tasirsa onu GOLGELER (shadowing): isim en ic
// kapsamdan aranir, ilk bulunan parametredir.
//   void setModel(std::string model) { model = model; }       // uye degismez
//   void setModel(std::string model) { this->model = model; } // dogru
// MSVC /W4: warning C4458: declaration of 'model' hides class member.
// Initializer list'te bu sorun yoktur: model(model) icinde parantez
// DISINDAKI ad her zaman uyedir.

// ============================================================================
// 6. TUZAK: BASLATILMAMIS PUBLIC UYE
// ============================================================================
// Bir constructor yazmak, her uyenin baslatildigi anlamina gelmez.
// Constructor'in initializer list'inde olmayan ve default member
// initializer'i olmayan int uye, 19/02'deki gibi COP deger tasir. Uyenin
// public olmasi bunu degistirmez; sadece disaridan cop degeri okumayi
// kolaylastirir (okumak undefined behavior; MSVC Debug: -858993460).
// Cozum: her temel tipli uyeye tanim yerinde deger ver.
//   int modelYili;       // cop
//   int modelYili = 0;   // her constructor'da 0 ile baslar

int main() {
    demo1::calistir();
    demo3::calistir();
    demo4::calistir();
    return 0;
}

// CIKTI:
// --- demo1: erisim bellegi degistirmez ---
//   sizeof(HepsiPublic)=8 sizeof(HepsiPrivate)=8
// --- demo3: ayni class, baska object ---
//   a, b'den guclu mu: true
// --- demo4: kural tek yerde ---
//   reddedildi: -10
//   reddedildi: -50
//   BMW 200
