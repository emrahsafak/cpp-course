# 03 - Header ve kaynak dosyalari: bir class'i dosyalara bolmek

## HARITA

01 class/object'in ne oldugunu, 02 bir object'le nasil yasandigini kurdu.
Bu not ayni `Otomobil`'i uc dosyaya boluyor ve su soruyu cevapliyor: **ayri
dosyalar nasil tek bir program oluyor?**

Her sey unutulursa akilda kalacak 3 cumle:

1. `#include` dosyanin metnini oldugu yere **kopyalar**, baska hicbir sey yapmaz.
2. Her `.cpp` **tek basina** `.obj`'ye derlenir; **linker** `.obj`'leri tek
   exe'de birlestirir. Header, bir `.cpp`'nin baska yerdeki fonksiyonu
   cagirabilmesi icin gereken bildirimi tasir; govde tek bir `.cpp`'de durur.
3. "Dosyalar birbirini gormez" kurali sadece build icindir. Calisirken exe tek
   programdir, `main()`'den baslar.

```
03_headerFile/
  Otomobil.h     class'in bildirimi (alanlar + fonksiyon imzalari)
  Otomobil.cpp   fonksiyonlarin govdeleri
  main.cpp       class'i KULLANAN kod
```

```
g++ -std=c++17 -Wall -Wextra Otomobil.cpp main.cpp -o oto
./oto
```

Cikti (Visual Studio'da F5 ayni sonucu verir):

```
Model       : BMW
Renk        : Mavi
Beygir Gucu : 280

Model       : AUDI
...
```

---

## 1. NEDEN BOLUNUR?

Tek dosyada 3 class sorun degil. Bir oyun motorunda ise yuzlerce class var ve
her biri onlarca dosyadan kullaniliyor. Tek dosyada bir satir degisince her
sey bastan derlenir, ve class'i kullanmak isteyen 500 satirlik govdenin
arasinda "bu class ne yapabiliyor" diye arar.

Bolunce:

- `Otomobil.h` = class'in **ne** yapabildigi. Kullanan sadece bunu okur
  (01'deki abstraction).
- `Otomobil.cpp` = **nasil** yaptigi. Sadece bu degisirse sadece bu dosya
  yeniden derlenir; header'a dokunulmadikca onu kullanan dosyalar etkilenmez.

C# farki: C# derleyicisi tum projeyi birlikte gorur, bu yuzden her sey tek
`.cs`'de durabilir. C++ dosyalari **tek tek** derler (bolum 3); "baska
dosyada ne var" bilgisini header ile elle tasimak gerekir. Bolmenin kurallari
bu tek tek derlemeden cikar.

---

## 2. `#include`: METIN KOPYALAMA

`#` ile baslayan satirlar derleyicinin degil, ondan once calisan
**preprocessor**'in komutudur. `#include "q.h"` satiri silinir, yerine `q.h`'nin
icerigi yapistirilir. Derleyici sonucu tek bir metin olarak gorur.

Deney, preprocessor ciktisini gormek (`-E`; `-P` satir isaretlerini gizler):

```cpp
// q.h
class Q { public: void f(); };

// pe.cpp
#include "q.h"
void Q::f() {}
int main() { Q q; q.f(); }
```

```
g++ -E -P pe.cpp
class Q { public: void f(); };     <- q.h'den kopyalandi
void Q::f() {}
int main() { Q q; q.f(); }
```

Visual Studio karsiligi: Proje ozellikleri > C/C++ > Preprocessor >
"Preprocess to a File".

Tirnak ve kose parantez sadece **nerede arandigini** belirler:

- `#include "Otomobil.h"` -> once projenin kendi klasorunde (kendi dosyan)
- `#include <string>`     -> standart kutuphane klasorlerinde

### `#pragma once`

Kopyalama bir sorun dogurur: ayni header bir `.cpp`'ye iki kez girerse
(dogrudan ya da baska bir header uzerinden) class iki kez tanimlanmis olur.

```cpp
// O.h  (pragma once YOK)
class O { public: int x = 0; };

// d.cpp
#include "O.h"
#include "O.h"
```

```
g++ : error: redefinition of 'class O'
MSVC: error C2011: 'O': 'class' type redefinition
```

`#pragma once` preprocessor'a "bu dosyayi bir `.cpp` icin en fazla bir kez
kopyala" der. Standartta tanimli esdegeri **include guard**'dir:

```cpp
#ifndef OTOMOBIL_H
#define OTOMOBIL_H
class Otomobil { ... };
#endif
```

Ilk giriste `OTOMOBIL_H` tanimli degildir, icerik kopyalanir ve isaret konur;
ikinci giriste isaret vardir, icerik atlanir. `#pragma once` resmi standartta
yoktur ama tum buyuk derleyiciler destekler ve modern projelerde yaygin olan
odur. Ikisinin de etkisi **tek bir `.cpp`** ile sinirlidir; bunun neden
onemli oldugu bolum 5'te cikiyor.

---

## 3. BUILD: PREPROCESS, COMPILE, LINK

Visual Studio'da Build (g++'ta tek komut) uc asamadir:

```
Otomobil.h --(#include ile kopyalanir)--+
                                        v
Otomobil.cpp --preprocess+compile--> Otomobil.obj --+
main.cpp     --preprocess+compile--> main.obj     --+--link--> oto.exe
```

### Compile: her `.cpp` tek basina

Derleyici bir `.cpp`'yi (preprocess edilmis haliyle) okurken diger `.cpp`'leri
**hic gormez**. Bu yuzden siranin onemi yoktur: `main.cpp`'nin bir onceligi
yok, hangi dosya once derlenirse derlensin ayni sonuc cikar.

Peki `main.cpp`, govdesini gormedigi `o.ruhsatBelgesiGoster()` satirini nasil
derliyor? Header'dan iki sey biliyor:

1. `Otomobil` kac byte ve alanlar hangi offset'te -> `Otomobil oto1;` icin
   stack'te ne kadar yer ayiracagini bilir (01 bolum 1).
2. `ruhsatBelgesiGoster` diye bir fonksiyon var, parametresi yok, `void`
   donduruyor, `const` -> cagriyi dogru kurabilir ve yanlis kullanimi
   reddedebilir.

Govdeyi bilmesi gerekmez. Cagrinin oldugu yere bir isaret birakir: "burada
`Otomobil::ruhsatBelgesiGoster()` cagriliyor, adresini sonra doldur."

Bu asamanin ciktisi **object file**'dir (MSVC `.obj`, g++ `.o`): o `.cpp`'nin
makine kodu ve doldurulmamis isaretleri. Tek basina calismaz. **Sadece `.cpp`
dosyalari `.obj` olur.** Header kendi basina derlenmez; icerigi bir `.cpp`'ye
kopyalanir ve o `.cpp`'nin `.obj`'sinin parcasi olur. 3 `.cpp` ve 5 `.h`
olan projeden 3 `.obj` cikar.

Deney, asamalari tek tek calistirmak (`-c` = sadece compile, link yok):

```
g++ -std=c++17 -Wall -Wextra -c Otomobil.cpp main.cpp
ls *.o                     ->  Otomobil.o  main.o       (Otomobil.h icin yok)
```

`.o` dosyalarinin isim tablosu (`nm`):

```
nm -C main.o      ->  U Otomobil::ruhsatBelgesiGoster() const
nm -C Otomobil.o  ->  T Otomobil::ruhsatBelgesiGoster() const
                      U std::cout
```

`U` (undefined): "kullaniyorum ama bende yok". `T` (text): "makine kodu
bende". Isaret dedigimiz sey `U`'dur.

### Link: parcalari birlestirmek

**Linker** derleyiciden ayri bir programdir (MSVC'de `link.exe`, g++'ta
`ld`). Build'de derleyici bitince otomatik calisir. Derleyici tek dosyaya
bakar, linker hepsine birden; "baska dosyada gercekten var mi" sorusunu bu
yuzden o cevaplar. Isleri:

1. Her `U`'yu baska bir `.obj`'deki `T` ile eslestirir ve bos adresi doldurur.
2. Her isim icin **tam bir** `T` ister. Sifir da hata, iki de hata (bolum 5).
3. Tum `.obj`'lerin kodunu ve verisini tek exe formatinda paketler,
   baslangic noktasini isaretler.
4. **Kutuphaneleri baglar.** `Otomobil.o`'daki `U std::cout`'un `T`'si senin
   dosyalarinda yok; standart kutuphanede:

   ```
   nm -DC libstdc++.so.6     ->  B std::cout     (B: veri, kutuphanede)
   g++ -v ... (link satiri)  ->  ... -lstdc++ ...
   ```

   g++ standart kutuphaneyi linke kendiliginden ekler; Visual Studio ayni
   isi hazir `.lib` dosyalariyla yapar. Linker icin senin `.obj`'lerin ile
   kutuphanenin derlenmis kodu arasinda fark yoktur, hepsi `T`/`U` tablosudur.

```
g++ main.o Otomobil.o -o oto       -> sadece link, exe olusur
```

Bir `.cpp`'yi Visual Studio projesine **eklemek** bu yuzden onemlidir:
projede olmayan `.cpp` diskte dursa da derlenmez, `.obj`'si olusmaz ve
linker eslesen `T`'yi bulamaz (bolum 5, Hata 2).

---

## 4. CALISMA ZAMANI: TEK PROGRAM

Build bittiginde ortada `.cpp` yoktur, tek bir exe vardir. Isletim sistemi
onu yukler ve `main()`'den baslar. `main` `o.ruhsatBelgesiGoster()`'e
geldiginde program, linker'in doldurdugu adrese, yani `Otomobil.cpp`'den
gelen makine koduna atlar, isi bitince geri doner. Exe'de "bu kod hangi
dosyadan geldi" bilgisi yoktur; tek dosyali bir programdaki iki fonksiyon
cagrisindan farksizdir.

`.cpp` dosyalari calistirilan seyler degil, kodu tasiyan kutulardir. Calisan
tek akis `main()`'den baslar ve gerektikce hangi dosyadan gelmis olursa olsun
fonksiyonlari cagirir.

---

## 5. HATA HANGI ASAMADA CIKAR?

| Asama | Neye bakar | Ornek | MSVC kodu |
|---|---|---|---|
| Compile | tek `.cpp` + kopyalanan header'lar: dil kurallari | eksik `;`, bildirilmemis isim, yanlis tip/parametre, iki kez tanimlanan class | `C2xxx` |
| Link | tum `.obj`'ler: her `U` icin tek `T` var mi | govde yok, `.cpp` projede yok, ayni govde iki yerde | `LNK2xxx` |
| Calisma | programin mantigi | sifira bolme, `nullptr` dereference, dizi siniri disi, `delete` edilmis pointer | kod yok: crash ya da yanlis sonuc |

Compile hatasi olan dosya `.obj` uretmez; link hatasinda exe olusmaz. Ikisini
gecen kod **gecerli C++**'tir, **dogru** oldugu anlamina gelmez: derleyici
yazilani kontrol eder, ne istendigini bilemez. Ucuncu satiri test ve debugger
yakalar (15 ve 16'daki undefined behavior ornekleri).

Header/`.cpp` ayriminin kurallari bozulunca cikan uc hata, asamalarina gore:

### Hata 1 (compile): header iki kez kopyalandi

Bolum 2'deki `redefinition of 'class O'`. Tek bir `.cpp`'nin icinde ayni
class iki kez var; `#pragma once` bunu onler.

### Hata 2 (link): govde hic yok

```cpp
// P.h
#pragma once
class P { public: void f(); };

// m3.cpp
#include "P.h"
int main() { P p; p.f(); }
```

```
g++ -c m3.cpp                -> sorunsuz derlenir
g++ m3.o
  ld: m3.o: in function `main':
      undefined reference to `P::f()'
  collect2: error: ld returned 1 exit status
MSVC: error LNK2019: unresolved external symbol ... referenced in function main
```

Compile icin bildirim yeterliydi. `U P::f()` var, eslesen `T` yok. Ayni hata
`main.o`'yu `Otomobil.o` olmadan linklerken de cikar:

```
g++ main.o -o oto
  undefined reference to `Otomobil::ruhsatBelgesiGoster() const'
```

Hata mesajinda `LNK` (g++'ta `ld`) gorursen sorun kodun yaziminda degil,
parcalarin birlesmesindedir: eksik govde, projeye eklenmemis `.cpp`, ya da
bildirimle govde arasinda farkli imza.

### Hata 3 (link): govde header'da

```cpp
// R.h
#pragma once
class R { public: void f(); };
void R::f() {}                 // govde header'da, class'in DISINDA
```

`a.cpp` ve `b.cpp` ikisi de `R.h`'yi include edince:

```
b.cpp: multiple definition of `R::f()'; a.cpp: first defined here
MSVC: error LNK2005: "public: void __cdecl R::f(void)" already defined in a.obj
```

`#pragma once` burada kurtarmaz, cunku etkisi tek `.cpp` ile sinirli
(bolum 2). `a.cpp` ve `b.cpp` ayri derlenir, ikisi de header'i bir kez
kopyalar, ikisinin `.obj`'sinde de `T R::f()` olur. Linker iki `T` gorur.

Istisna: govde class'in **icinde** yazilirsa (`class S { public: void f() {} };`)
fonksiyon otomatik `inline` olur. `inline`, linker'a "bu tanim birden fazla
`.obj`'de olabilir, hepsi ayni, birini sec" der. Ayni deney `S` ile hatasiz
linklenir. 01 ve 02'deki class'lar bu yuzden sorunsuzdu. Kisa getter'lar icin
uygundur; uzun govdeler `.cpp`'ye gider (bolum 1'deki derleme suresi sebebi).

Kural boylece kendiliginden cikiyor:

- **Header'a bildirim**, cunku onu kullanan her `.cpp`'nin derlenmesi icin
  gerekir.
- **Govde tek bir `.cpp`'ye**, cunku linker her fonksiyon icin tam bir `T`
  ister.

---

## 6. `::` VE `.`

Ikisi de "icindeki" anlamina gelir ama farkli seylerin icine bakar:

| | sol tarafi | anlami | ornek |
|---|---|---|---|
| `::` | bir isim alani (class, namespace) | "bu isim oraya ait" | `Otomobil::ruhsatBelgesiGoster`, `std::cout` |
| `.` | bir object | "bu object'in uyesi" | `oto1.renk` |
| `->` | bir object pointer'i | `(*p).` ile ayni | `p->renk` |

`Otomobil.cpp`'deki `void Otomobil::ruhsatBelgesiGoster() const` satirinda
`Otomobil::` zorunludur. Yazilmazsa derleyici bagimsiz bir fonksiyon
tanimlandigini sanar. Bagimsiz fonksiyonun `this`'i yoktur, govdedeki alan
isimleri bulunamaz:

```
error: 'model' was not declared in this scope
error: 'renk' was not declared in this scope
error: 'beygirGucu' was not declared in this scope
```

Ayrica class'in kendi `ruhsatBelgesiGoster`'i govdesiz kalir ve link Hata 2'yi
verir.

Govdenin icinde `Otomobil::model` yazmak calisir ama gereksizdir:
`Otomobil::` ile baslayan tanimin icinde duz `model`, derleyici tarafindan
`this->model` olarak okunur (01 bolum 5). `Otomobil::model` ayni yere gider.
Okuyan biri `Otomobil::model` gordugunde "static uye mi?" diye dusunur; o konu
ileride gelecek.

---

## 7. BU KODDAKI DUZENLEMELER

1. **Header'da `<iostream>` yok, `<string>` var.** Header'daki her include,
   onu kullanan her `.cpp`'ye kopyalanir (bolum 2). `<iostream>` binlerce
   satirdir ve header'da kullanilmiyor. Include, onu kullanan dosyaya konur:
   `cout` `Otomobil.cpp`'de, include'u da orada.

2. **Header'da `using namespace std;` yok.** Konsaydi o header'i include eden
   her dosyaya da kopyalanir, hepsi istemeden `std`'nin tum isimlerini alirdi
   (isim cakismasi riski). Header'da `std::string` acik yazilir.

3. **`int beygirGucu = 0;`** `int` kendini baslatmaz (02 bolum 1); atanmasi
   unutulan bir object cop deger basardi.

4. **`ruhsatBelgesiGoster() const`.** Fonksiyon object'i sadece okuyor.
   `const` uye fonksiyonda gizli `this`'in tipi `const Otomobil*` olur.
   `main`'deki `for (const Otomobil& o : garaj)` (02 bolum 4-5) const object
   uzerinden cagirir; `const` olmayan fonksiyon `Otomobil*` ister ve const
   object'in adresi oraya verilemez. `const` kaldirilinca:

   ```
   error: passing 'const Otomobil' as 'this' argument discards qualifiers
   ```

   Bu bir **compile** hatasidir: header'daki imza derleyiciye yeterliydi.

5. **`endl` yerine `"\n"`.** `endl` her seferinde tamponu da bosaltir
   (flush); 02'nin sonunda gecti.

6. **Uc ayri cagri yerine `vector` + range-for** (02 bolum 5).

---

## 8. OZETLE ZINCIR

```
#include       -> metni kopyala (preprocessor)
#pragma once   -> ayni .cpp'ye bir kez kopyala
compile        -> her .cpp tek basina, sirasiz .obj olur; bilmedigi fonksiyona U koyar
                  header asla .obj olmaz
link           -> ayri program; her U icin tek bir T bulur (kutuphaneler dahil)
                  T yoksa LNK2019, iki T varsa LNK2005
calisma        -> tek exe, main() baslar, fonksiyonlar dosyasina bakilmadan cagrilir
header         -> bildirim (herkes derleyebilsin diye)
.cpp           -> govde (linker tek bir tane bulsun diye)
```

Bu bolum (19) burada bitiyor. Siradaki bolumun (20) ilk konusu constructor:
02'nin acik biraktigi "object olustugu anda alanlarin degerini kim
belirliyor?" sorusunun cevabi.
