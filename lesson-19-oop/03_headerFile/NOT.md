# 03 - Header ve kaynak dosyalari: class'i dosyalara bolmek

## HARITA

01 class/object'in ne oldugunu, 02 bir object'le nasil yasandigini kurdu.
Bu not ayni `Otomobil`'i uc dosyaya boluyor ve su soruyu cevapliyor: **bu
dosyalar birbirini nasil buluyor?**

Her sey unutulursa akilda kalacak 3 cumle:

1. `#include` dosyanin metnini oldugu yere **kopyalar**. Baska hicbir sey yapmaz.
2. Her `.cpp` **tek basina** derlenir (compile), sonra **linker** parcalari
   birlestirir. Header, bir `.cpp`'nin baska bir `.cpp`'deki sey hakkinda
   bilmesi gerekenleri (kunye) tasir; govde ise tek bir `.cpp`'de durur.
3. Header'da bildirim, `.cpp`'de govde kurali keyfi degildir. Kurali bozmak
   gercek hatalar uretir (bolum 4).

Dosyalar:

```
03_headerFiles/
  Otomobil.h     class'in kunyesi (alanlar + fonksiyon bildirimleri)
  Otomobil.cpp   fonksiyonlarin govdeleri
  main.cpp       class'i KULLANAN kod
```

Derleme ve calistirma (Visual Studio'da Build/F5 ayni seyi yapar):

```
g++ -std=c++17 -Wall -Wextra Otomobil.cpp main.cpp -o oto
./oto
```

---

## 1. NEDEN BOLUYORUZ?

01 ve 02'de her sey tek dosyadaydi. 3 class icin sorun degil. Ama bir oyun
motorunda yuzlerce class var ve her biri onlarca baska dosyadan kullaniliyor.
Tek dosyada:

- Bir satiri degistirdiginde **her sey** bastan derlenir (dakikalar).
- Kullanan biri sadece "bu class ne yapabiliyor" bilmek ister; 500 satirlik
  govdenin arasinda arar.

Bolunce:

- `Otomobil.h` = **ne** yapabildigi. Kullanan sadece bunu okur
  (01'deki abstraction: kutunun icini bilmek zorunda degilsin).
- `Otomobil.cpp` = **nasil** yaptigi. Sadece bu degisirse sadece bu dosya
  yeniden derlenir.

Unity/C# farki: C#'ta her sey tek `.cs` dosyasinda durur ve derleyici tum
projeyi birlikte gorur. C++ dosyalari tek tek derler; bu yuzden "baska
dosyada ne var" bilgisini header ile **elle** tasimak zorundasin.

---

## 2. `#include` GERCEKTE NE YAPIYOR?

`#include` derleyicinin degil, ondan once calisan **preprocessor**'in
komutudur (`#` ile baslayan her satir onundur). Isi metin kopyalamaktir:
`#include "Otomobil.h"` satiri silinir, yerine `Otomobil.h`'nin icerigi
yapistirilir. Derleyici sonucu tek bir buyuk metin olarak gorur.

Deney: preprocessor'in ciktisini gormek icin `g++ -E main.cpp`. Kucuk bir
ornekte (header icerigi + main) cikti tam olarak sudur:

```
class Q { public: void f(); };     <- header'dan kopyalandi
void Q::f() {}                     <- header'dan kopyalandi
int main(){ Q q; q.f(); }          <- main.cpp'nin kendisi
```

Tirnak ve kose parantez farki sadece **nerede arandigi**:

- `#include "Otomobil.h"` -> once projenin kendi klasorunde ara (kendi dosyan)
- `#include <string>`     -> standart kutuphane klasorlerinde ara

### `#pragma once` neden var?

Kopyalama mantigi bir sorun dogurur: ayni header bir `.cpp`'ye iki kez
girerse (dogrudan ya da baska bir header uzerinden) class **iki kez**
tanimlanmis olur. Deney, `#pragma once` olmadan:

```cpp
#include "O.h"
#include "O.h"
```

```
g++ : error: redefinition of 'class O'
MSVC: error C2011: 'O': 'class' type redefinition
```

`#pragma once` preprocessor'a "bu dosyayi bir `.cpp` icin en fazla bir kez
kopyala" der. Eski ve tamamen standart yol **include guard**'dir:

```cpp
#ifndef OTOMOBIL_H
#define OTOMOBIL_H
class Otomobil { ... };
#endif
```

Ilk giriste `OTOMOBIL_H` tanimli degildir, icerik kopyalanir ve isaret
konur; ikinci giriste isaret zaten vardir, icerik atlanir. Ikisi de C++'in
preprocessor ozelligidir, Visual Studio'ya ozgu degildir. `#pragma once`
resmi standartta yoktur ama her buyuk derleyici destekler; modern projelerde
yaygin olan odur.

---

## 3. IKI ASAMA: COMPILE VE LINK

Bu notun en onemli fikri. F5'e bastiginda iki ayri is olur:

```
 Otomobil.cpp --(preprocess + compile)--> Otomobil.obj --+
                                                         +--(link)--> .exe
 main.cpp     --(preprocess + compile)--> main.obj     --+
```

(Visual Studio bu `.obj` dosyalarini `x64/Debug/` icine koyar; g++ `.o` der.)

**Compile asamasinda her `.cpp` digerinden habersizdir.** `main.cpp`
derlenirken derleyici `Otomobil.cpp`'yi hic gormez. Peki `main.cpp`
`oto1.ruhsatBelgesiGoster()` satirini nasil derliyor? Header sayesinde iki
seyi biliyor:

1. `Otomobil` kac byte ve alanlar hangi offset'te -> `Otomobil oto1;` icin
   ne kadar stack ayiracagini ve `oto1.renk`'in nerede oldugunu bilir
   (01 bolum 1).
2. `ruhsatBelgesiGoster()` diye bir fonksiyon **var**, parametresi yok,
   `void` donduruyor -> cagriyi dogru kurabilir.

Govdeyi bilmiyor. O yuzden `main.obj`'ye sunu yazar: "burada
`Otomobil::ruhsatBelgesiGoster()` cagriliyor, **adresini sonra doldur**."

Deney, `.obj` dosyalarindaki isim tablosu (`nm` araci):

```
main.obj     : U Otomobil::ruhsatBelgesiGoster() const    U = undefined: kullaniyorum ama bende yok
Otomobil.obj : T Otomobil::ruhsatBelgesiGoster() const    T = text: govde (makine kodu) bende
```

**Linker** bu iki tabloyu eslestirir: `main.obj`'deki her `U`'yu baska bir
`.obj`'deki `T` ile bulur ve bos birakilan adresi doldurur. Sonuc tek exe.

Bu tablo header/cpp kuralinin **sebebidir**:

- Header'a bildirim konur, cunku onu kullanan **her** `.cpp`'nin derlenmesi
  icin gerekir.
- Govde tek bir `.cpp`'ye konur, cunku linker her fonksiyon icin **tam bir**
  `T` bulmak ister. Sifir da hata, iki de hata (bolum 4).

---

## 4. KURALI BOZUNCA: UC GERCEK HATA

Hepsini deneyerek urettim; mesajlar derleyicinin kendi ciktisi.

### Hata 1: header'i iki kez kopyalamak (pragma once yok)

Bolum 2'deki `redefinition of 'class O'`. **Compile** hatasidir: tek bir
`.cpp`'nin icinde ayni class iki kez var.

### Hata 2: govdeyi hic yazmamak

Header'da `void f();` var, hicbir `.cpp`'de `void O::f() {}` yok, ama
`main` `o.f()` cagiriyor:

```
g++ : undefined reference to `O::f()'
      collect2: error: ld returned 1 exit status
MSVC: error LNK2019: unresolved external symbol ... referenced in function main
```

Dikkat: `main.cpp` **sorunsuz derlendi**. Bildirim yeterliydi. Hata
linker'da cikti (`ld` = linker, MSVC'de `LNK` ile baslayan kodlar): `U` var,
eslesen `T` yok. Hata mesajinda `LNK` gorursen sorun kodunda degil,
**parcalarin birlesmesindedir**: eksik govde, projeye eklenmemis `.cpp`
dosyasi, yanlis yazilmis fonksiyon imzasi.

### Hata 3: govdeyi header'a koymak

```cpp
// Q.h
#pragma once
class Q { public: void f(); };
void Q::f() {}               // govde header'da, class'in DISINDA
```

Bu header iki farkli `.cpp`'ye include edilince:

```
g++ : multiple definition of `Q::f()'; ... a.cpp: first defined here
MSVC: error LNK2005: "public: void __cdecl Q::f(void)" already defined in a.obj
```

Neden `#pragma once` kurtarmadi? Cunku o **tek bir `.cpp`** icin calisir.
`a.cpp` ve `b.cpp` ayri ayri derlenir, ikisi de header'i bir kez kopyalar,
ikisinin `.obj`'sinde de `T Q::f()` olur. Linker iki `T` gorur, hangisini
sececegini bilemez.

**Istisna:** fonksiyon class'in **icinde** yazilirsa
(`class R { public: void f() {} };`) derleyici onu otomatik `inline` sayar:
"birden fazla `.obj`'de olabilir, hepsi ayni, birini sec." Bu header iki
`.cpp`'ye girdiginde hata vermez (denendi). 01 ve 02'deki class'lar bu
yuzden sorunsuzdu. Kisa getter'lar icin bu kullanilir; uzun govdeler
`.cpp`'ye gider (bolum 1'deki derleme suresi sebebi).

---

## 5. `::` VE `.` FARKI

Ikisi de "icindeki" anlamina gelir ama farkli seylerin icine bakar:

| | sol tarafi | anlami | ornek |
|---|---|---|---|
| `::` | bir **isim alani** (class, namespace) | "bu isim oraya ait" | `Otomobil::ruhsatBelgesiGoster`, `std::cout` |
| `.` | bir **object** | "bu object'in uyesi" | `oto1.renk` |
| `->` | bir object **pointer**'i | `(*p).` ile ayni | `p->renk` |

`Otomobil.cpp`'deki `void Otomobil::ruhsatBelgesiGoster()` satirinda `::`
zorunludur. Yazilmasa derleyici `ruhsatBelgesiGoster` adli **bagimsiz** bir
fonksiyon tanimlandigini sanar. Sonuc: `Otomobil`'in fonksiyonu hala
govdesiz kalir (Hata 2), govdenin icindeki `model` de "tanimsiz isim" hatasi
verir, cunku bagimsiz bir fonksiyonun `this`'i yoktur.

### Govdenin icinde `Otomobil::model` yazmak

Yazdigin kodda:

```cpp
std::cout << "Model :" << Otomobil::model << std::endl;
```

Calisir, ama gereksizdir. `Otomobil::` yazdigin an derleyici zaten
`Otomobil`'in icindesin der; `model` yazdiginda once class'in uyelerine
bakar ve bunu `this->model` olarak okur (01 bolum 5: gizli `this`).
`Otomobil::model` da ayni yere, yani `this->model`'e gider. Duz `model`
yazmak hem kisa hem standart yazimdir. `Otomobil::model` gordugunde "bu bir
static uye mi?" diye dusunulur; o konu ileride gelecek.

---

## 6. SENIN KODUNDAKI DIGER INCE NOKTALAR

Kod dogru calisiyordu. Dosyalardaki duzenlemeler sunlar ve sebepleri:

1. **Header'da `<iostream>` gereksiz.** Header'da `cout` kullanilmiyor;
   sadece `std::string` icin `<string>` lazim. Header'daki her include, o
   header'i kullanan **her** `.cpp`'ye kopyalanir (bolum 2). `<iostream>`
   binlerce satirdir; gereksiz yere her dosyanin derlenmesini yavaslatir.
   Kural: bir include'u, onu gercekten kullanan dosyaya koy. `cout`
   `Otomobil.cpp`'de kullaniliyor, include da orada.

2. **Header'a asla `using namespace std;` konmaz.** Kodunda bunu `main.cpp`'ye
   koymussun, bu kabul edilebilir. Header'a konursa, o header'i include
   eden her dosyaya bu satir da kopyalanir ve onlar istemeden `std`'nin tum
   isimlerini almis olur (isim cakismasi riski).

3. **`int beygirGucu;` baslatilmamisti.** 02 bolum 1'deki tuzak: bir object
   olusturup beygirGucu'nu atamayi unutursan ruhsat cop deger basar.
   `int beygirGucu = 0;` yapildi.

4. **`ruhsatBelgesiGoster()` -> `ruhsatBelgesiGoster() const`.** Fonksiyon
   object'i sadece okuyor. `const` bunu soz olarak verir ve derleyici
   kontrol eder. Pratik sonucu: `const Otomobil&` ile gelen bir object
   (02 bolum 4-5) sadece `const` fonksiyonlari cagirabilir. `const`
   olmasaydi `main.cpp`'deki `for (const Otomobil& o : garaj)` dongusu
   derlenmezdi:

   ```
   g++: error: passing 'const O' as 'this' argument discards qualifiers
   ```

   Mekanizma: `const` fonksiyonda gizli `this`'in tipi
   `const Otomobil*` olur. `const` olmayan fonksiyon `Otomobil*` ister;
   const bir object'in adresi oraya verilemez.

5. **`endl` yerine `"\n"`.** `endl` satir sonu + tampon bosaltma (flush)
   yapar; 02'nin sonunda gecti.

6. **Uc ayri cagri yerine `vector` + range-for.** 02 bolum 5. Asil konu
   degil, ama 100 araba olunca ne yapilacaginin cevabi bu.

---

## 7. OZETLE ZINCIR

```
#include       -> metni kopyala (preprocessor)
#pragma once   -> ayni .cpp'ye bir kez kopyala
compile        -> her .cpp tek basina .obj olur; bilmedigi fonksiyonlara U koyar
link           -> her U icin tek bir T bulur; yoksa LNK2019, ikiyse LNK2005
header         -> bildirim (herkes gorsun diye)
.cpp           -> govde (linker tek bir tane bulsun diye)
```

Bu bolum (19) burada bitiyor. Siradaki bolumun (20) ilk konusu constructor:
02'nin acik biraktigi "object olustugu anda alanlarin degerini kim
belirliyor?" sorusunun cevabi.

