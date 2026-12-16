# 03 - Header ve kaynak dosyalari: bir class'i dosyalara bolmek

## HARITA

01 class/object'in ne oldugunu, 02 bir object'le nasil yasandigini kurdu.
Bu not ayni `Otomobil`'i uc dosyaya boluyor ve su soruyu cevapliyor: **ayri
dosyalar nasil tek bir program oluyor?**

Her sey unutulursa akilda kalacak 3 cumle:

1. `#include` dosyanin metnini oldugu yere **kopyalar**, baska hicbir sey yapmaz.
2. Her `.cpp` **tek basina** `.obj`'ye derlenir; **linker** `.obj`'leri tek
   `.exe`'de birlestirir. Header, bir `.cpp`'nin baska yerdeki fonksiyonu
   cagirabilmesi icin gereken bildirimi tasir; govde tek bir `.cpp`'de durur.
3. "Dosyalar birbirini gormez" kurali sadece build icindir. Calisirken `.exe`
   tek programdir, `main()`'den baslar.

```
03_headerFile/
  Otomobil.h     class'in bildirimi (alanlar + fonksiyon imzalari)
  Otomobil.cpp   fonksiyonlarin govdeleri
  main.cpp       class'i KULLANAN kod
```

Visual Studio'da F5 (ya da Build) her seyi yapar. Asamalari tek tek gormek
icin Baslat menusunden **"Developer Command Prompt for VS"** acilir, proje
klasorune gidilir; notta gecen `cl` (derleyici), `link` (linker) ve `dumpbin`
(`.obj` inceleme) komutlari orada calisir. F5'in arka planda yaptigi da
budur.

```
cl /EHsc /std:c++17 /W4 Otomobil.cpp main.cpp /Fe:oto.exe
oto.exe
```

Cikti:

```
Model       : BMW
Renk        : Mavi
Beygir Gucu : 280

Model       : AUDI
...
```

> Diger derleyiciler: Linux/Mac'te ayni is `g++` ya da `clang++` ile yapilir.
> Isimler farklidir: `.obj` yerine `.o`, `.exe` yerine uzantisiz dosya,
> `link.exe` yerine `ld`. Mekanizma aynidir.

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

Deney, preprocessor ciktisini gormek:

```cpp
// q.h
class Q { public: void f(); };

// pe.cpp
#include "q.h"
void Q::f() {}
int main() { Q q; q.f(); }
```

```
cl /P /EP pe.cpp          -> pe.i dosyasi olusur (/EP satir isaretlerini gizler)
```

`pe.i`'nin icerigi:

```
class Q { public: void f(); };     <- q.h'den kopyalandi
void Q::f() {}
int main() { Q q; q.f(); }
```

Visual Studio'da ayni ayar: Proje ozellikleri > C/C++ > Preprocessor >
"Preprocess to a File" = Yes. Build edince `.i` dosyalari proje klasorunun
icindeki `x64\Debug\` altinda olusur. Bu ayar acikken `.obj` uretilmez, bu
yuzden build su hatayla biter (deneyden sonra ayar kapatilir):

```
LINK : fatal error LNK1104: cannot open file 'x64\Debug\main.obj'
```

> g++/clang: `g++ -E -P pe.cpp` ayni metni ekrana basar.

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
O.h(1): error C2011: 'O': 'class' type redefinition
O.h(1): note: see declaration of 'O'
```

`#pragma once` preprocessor'a "bu dosyayi bir `.cpp` icin en fazla bir kez
kopyala" der. Visual Studio yeni header olustururken bu satiri kendisi
ekler. Standartta tanimli esdegeri **include guard**'dir:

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

Build uc asamadir:

```
Otomobil.h --(#include ile kopyalanir)--+
                                        v
Otomobil.cpp --preprocess+compile--> Otomobil.obj --+
main.cpp     --preprocess+compile--> main.obj     --+--link--> oto.exe
```

Visual Studio'da iki ayri `x64\Debug\` vardir. `.obj`'ler **proje**
klasorundekine (`.vcxproj`'un yani), `.exe` **solution** klasorundekine
(`.slnx`'in yani) yazilir:

```
Oto\Oto.slnx
Oto\x64\Debug\Oto.exe
Oto\Oto\Oto.vcxproj
Oto\Oto\x64\Debug\main.obj  Otomobil.obj
```

Proje olusturulurken "Place solution and project in the same directory"
secildiyse ikisi ayni klasordur.

### Preprocess: derlemeden once metin isleme

Preprocessor sadece `#include` degildir. Her `.cpp`'yi derleyiciden once
bastan sona **metin olarak** isler. C++ bilmez: tip, boyut, fonksiyon, class
diye bir sey tanimaz; sadece satirlari ve kelimeleri gorur. Yaptiklari:

- `#include "x.h"`      -> satiri siler, `x.h`'nin metnini yerine yapistirir
- `#define N 10`        -> metindeki her `N` kelimesini `10` ile degistirir
- `#ifdef` / `#ifndef` / `#else` / `#endif` -> sarta gore aradaki satirlari
  birakir ya da tamamen siler (include guard budur)
- `#pragma once`        -> bu dosyayi bir `.cpp`'ye en fazla bir kez yapistirir
- yorumlar (`//`, `/* */`) -> silinir

Sonuc `#` satiri ve yorum icermeyen tek bir metindir: bolum 2'deki `.i`
dosyasi. Derleyicinin okudugu sey `.cpp`'nin kendisi degil bu metindir. Bir
`.cpp` ve icine yapistirilan tum header'lar birlikte bu metne
**translation unit** denir; asagida "her `.cpp` tek basina" denince
kastedilen budur.

### Compile: her `.cpp` tek basina

Derleyici (`cl.exe`) bir `.cpp`'yi (preprocess edilmis haliyle) okurken diger
`.cpp`'leri **hic gormez**. Bu yuzden siranin onemi yoktur: `main.cpp`'nin bir
onceligi yok, hangi dosya once derlenirse derlensin ayni sonuc cikar.

Peki `main.cpp`, govdesini gormedigi `o.ruhsatBelgesiGoster()` satirini nasil
derliyor? Header'dan iki sey biliyor:

1. `Otomobil` kac byte ve alanlar hangi offset'te -> `Otomobil oto1;` icin
   stack'te ne kadar yer ayiracagini bilir (01 bolum 1).
2. `ruhsatBelgesiGoster` diye bir fonksiyon var, parametresi yok, `void`
   donduruyor, `const` -> cagriyi dogru kurabilir ve yanlis kullanimi
   reddedebilir.

Govdeyi bilmesi gerekmez. Cagrinin oldugu yere bir isaret birakir: "burada
`Otomobil::ruhsatBelgesiGoster()` cagriliyor, adresini sonra doldur."

Bu asamanin ciktisi **object file**'dir (`.obj`): o `.cpp`'nin makine kodu ve
doldurulmamis isaretleri. Tek basina calismaz. **Sadece `.cpp` dosyalari
`.obj` olur.** Header kendi basina derlenmez; icerigi bir `.cpp`'ye
kopyalanir ve o `.cpp`'nin `.obj`'sinin parcasi olur. 3 `.cpp` ve 5 `.h`
olan projeden 3 `.obj` cikar.

Deney, asamalari tek tek calistirmak (`/c` = sadece compile, link yok):

```
cl /c /EHsc /std:c++17 /W4 Otomobil.cpp main.cpp
dir *.obj                  ->  Otomobil.obj  main.obj    (Otomobil.h icin yok)
```

`.obj` dosyalarinin isim tablosu (`dumpbin /SYMBOLS`, ilgili satirlar):

```
dumpbin /SYMBOLS main.obj
  UNDEF  ... External | ?ruhsatBelgesiGoster@Otomobil@@QEBAXXZ
                        (public: void __cdecl Otomobil::ruhsatBelgesiGoster(void)const )

dumpbin /SYMBOLS Otomobil.obj
  SECTx  ... External | ?ruhsatBelgesiGoster@Otomobil@@QEBAXXZ  (...)
  UNDEF  ... External | ?cout@std@@3V?$basic_ostream@...         (std::cout)
```

`UNDEF`: "kullaniyorum ama bende yok". `SECTx` (bir bolum numarasi): "makine
kodu bende". Isaret dedigimiz sey `UNDEF` satiridir. Bastaki `?ruhsat...@@QEBAXXZ`
derleyicinin isme parametre ve `const` bilgisini ekleyerek urettigi ic
isimdir (**name mangling**); parantez icindeki okunur karsiligidir.

> g++/clang: `g++ -c` ayni isi yapar, `.o` uretir. Tabloyu `nm -C` gosterir:
> `U` = UNDEF, `T` = govde bende. Bu ornek gercekten derlenip calistirildi:
> `main.o`'da `U Otomobil::ruhsatBelgesiGoster() const`, `Otomobil.o`'da
> `T Otomobil::ruhsatBelgesiGoster() const` ve `U std::cout` cikiyor.

### Link: parcalari birlestirmek

**Linker** derleyiciden ayri bir programdir: `link.exe`. Build'de derleyici
bitince Visual Studio onu otomatik calistirir. Derleyici tek dosyaya bakar,
linker hepsine birden; "baska dosyada gercekten var mi" sorusunu bu yuzden o
cevaplar. Isleri:

1. Her `UNDEF`'i baska bir `.obj`'deki govdeyle eslestirir ve bos adresi
   doldurur.
2. Her isim icin **tam bir** govde ister. Sifir da hata, iki de hata (bolum 5).
3. Tum `.obj`'lerin kodunu ve verisini tek `.exe` formatinda paketler,
   baslangic noktasini isaretler.
4. **Kutuphaneleri baglar.** `Otomobil.obj`'deki `UNDEF std::cout`'un govdesi
   senin dosyalarinda yok; Visual Studio ile gelen standart kutuphanede.
   Derleyici hangi kutuphanenin gerektigini `.obj`'nin icine yazar, linker
   oradan okur (`dumpbin /DIRECTIVES Otomobil.obj` ciktisinda
   `/DEFAULTLIB:...`). Hangisi oldugu derleme ayarina baglidir:

   | Nasil derlendi | Ayar | `.lib` | Kod nerede |
   |---|---|---|---|
   | VS, Debug | `/MDd` | `msvcprtd.lib` | calisirken `MSVCP140D.dll` |
   | VS, Release | `/MD` | `msvcprt.lib` | calisirken `MSVCP140.dll` |
   | elle `cl` (ayarsiz) | `/MT` | `libcpmt.lib` | `.exe`'nin icine kopyalanir |

   Linker icin senin `.obj`'lerin ile kutuphanenin derlenmis kodu arasinda
   fark yoktur, hepsi ayni isim tablosudur.

```
link main.obj Otomobil.obj /OUT:oto.exe     -> sadece link, .exe olusur
```

Bir `.cpp`'yi Visual Studio projesine **eklemek** bu yuzden onemlidir:
Solution Explorer'da olmayan (ya da "Exclude From Project" yapilmis) `.cpp`
diskte dursa da derlenmez, `.obj`'si olusmaz ve linker eslesen govdeyi
bulamaz (bolum 5, Hata 2).

---

## 4. CALISMA ZAMANI: TEK PROGRAM

Build bittiginde ortada `.cpp` yoktur, tek bir `.exe` vardir. Windows onu
yukler ve `main()`'den baslar. `main` `o.ruhsatBelgesiGoster()`'e geldiginde
program, linker'in doldurdugu adrese, yani `Otomobil.cpp`'den gelen makine
koduna atlar, isi bitince geri doner. `.exe`'de "bu kod hangi dosyadan geldi"
bilgisi yoktur; tek dosyali bir programdaki iki fonksiyon cagrisindan
farksizdir.

`.cpp` dosyalari calistirilan seyler degil, kodu tasiyan kutulardir. Calisan
tek akis `main()`'den baslar ve gerektikce hangi dosyadan gelmis olursa olsun
fonksiyonlari cagirir.

---

## 5. HATA HANGI ASAMADA CIKAR?

Visual Studio'nun Error List penceresinde hata kodunun ilk harfi asamayi
soyler:

| Asama | Neye bakar | Ornek | Kod |
|---|---|---|---|
| Compile | tek `.cpp` + kopyalanan header'lar: dil kurallari | eksik `;`, bildirilmemis isim, yanlis tip/parametre, iki kez tanimlanan class | `C2xxx` |
| Link | tum `.obj`'ler: her `UNDEF` icin tek govde var mi | govde yok, `.cpp` projede yok, ayni govde iki yerde | `LNKxxxx` |
| Calisma | programin mantigi | sifira bolme, `nullptr` dereference, dizi siniri disi, `delete` edilmis pointer | kod yok: crash ya da yanlis sonuc |

Compile hatasi olan dosya `.obj` uretmez; link hatasinda `.exe` olusmaz.
Ikisini gecen kod **gecerli C++**'tir, **dogru** oldugu anlamina gelmez:
derleyici yazilani kontrol eder, ne istendigini bilemez. Ucuncu satiri test
ve debugger yakalar (15 ve 16'daki undefined behavior ornekleri).

Header/`.cpp` ayriminin kurallari bozulunca cikan uc hata, asamalarina gore:

### Hata 1 (compile): header iki kez kopyalandi

Bolum 2'deki `C2011 'O': 'class' type redefinition`. Tek bir `.cpp`'nin
icinde ayni class iki kez var; `#pragma once` bunu onler.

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
cl /c m3.cpp       -> sorunsuz derlenir, m3.obj olusur
link m3.obj
  m3.obj : error LNK2019: unresolved external symbol "public: void __cdecl P::f(void)"
           (?f@P@@QEAAXXZ) referenced in function main
  m3.exe : fatal error LNK1120: 1 unresolved externals
```

Compile icin bildirim yeterliydi. `UNDEF P::f` var, eslesen govde yok. Ayni
hata `Otomobil.cpp` projeden cikarilinca da gelir, bu kez
`Otomobil::ruhsatBelgesiGoster` icin.

> g++: `undefined reference to 'P::f()'` ve `ld returned 1 exit status`.

Hata Error List'te `LNK` ile basliyorsa sorun kodun yaziminda degil,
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
b.obj : error LNK2005: "public: void __cdecl R::f(void)" (?f@R@@QEAAXXZ) already defined in a.obj
a.exe : fatal error LNK1169: one or more multiply defined symbols found
```

> g++: `multiple definition of 'R::f()'; a.cpp: first defined here`.

`#pragma once` burada kurtarmaz, cunku etkisi tek `.cpp` ile sinirli
(bolum 2). `a.cpp` ve `b.cpp` ayri derlenir, ikisi de header'i bir kez
kopyalar, ikisinin `.obj`'sinde de `R::f`'in govdesi olur. Linker iki govde
gorur.

Istisna: govde class'in **icinde** yazilirsa (`class S { public: void f() {} };`)
fonksiyon otomatik `inline` olur. `inline`, linker'a "bu tanim birden fazla
`.obj`'de olabilir, hepsi ayni, birini sec" der. Ayni deney `S` ile hatasiz
linklenir. 01 ve 02'deki class'lar bu yuzden sorunsuzdu. Kisa getter'lar icin
uygundur; uzun govdeler `.cpp`'ye gider (bolum 1'deki derleme suresi sebebi).

Kural boylece kendiliginden cikiyor:

- **Header'a bildirim**, cunku onu kullanan her `.cpp`'nin derlenmesi icin
  gerekir.
- **Govde tek bir `.cpp`'ye**, cunku linker her fonksiyon icin tam bir govde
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
tanimlandigini sanar. Bagimsiz fonksiyonun `this`'i yoktur: sondaki `const`
anlamsiz kalir, govdedeki alan isimleri bulunamaz:

```
Otomobil.cpp(6): error C2270: 'ruhsatBelgesiGoster': modifiers not allowed on nonmember functions
Otomobil.cpp(10): error C2065: 'model': undeclared identifier
Otomobil.cpp(11): error C2065: 'renk': undeclared identifier
Otomobil.cpp(12): error C2065: 'beygirGucu': undeclared identifier
```

Hepsi compile hatasidir; `Otomobil.obj` olusmaz, link asamasina gecilmez.
Fonksiyon `const` olmasaydi ve govdesi hic alan kullanmasaydi dosya
derlenirdi. O zaman class'in kendi fonksiyonu govdesiz kalir ve cagrildigi
yerde link Hata 2'yi verirdi.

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
   main.cpp(24): error C2662: 'void Otomobil::ruhsatBelgesiGoster(void)':
                 cannot convert 'this' pointer from 'const Otomobil' to 'Otomobil &'
   main.cpp(24): note: Conversion loses qualifiers
   ```

   Bu bir **compile** hatasidir (`C`): header'daki imza derleyiciye yeterliydi.

5. **`endl` yerine `"\n"`.** `endl` her seferinde tamponu da bosaltir
   (flush); 02'nin sonunda gecti.

6. **Uc ayri cagri yerine `vector` + range-for** (02 bolum 5).

---

## 8. OZETLE ZINCIR

```
preprocess     -> derlemeden once metin isleme; C++ bilmez, sonuc .i
  #include     -> metni kopyala
  #define      -> kelimeyi degistir
  #ifdef/#endif-> satirlari birak ya da sil
#pragma once   -> ayni .cpp'ye bir kez kopyala
compile (cl)   -> her .cpp tek basina, sirasiz .obj olur; bilmedigi fonksiyonu UNDEF birakir
                  header asla .obj olmaz
link (link)    -> ayri program; her UNDEF icin tek bir govde bulur (kutuphaneler dahil)
                  govde yoksa LNK2019, iki govde varsa LNK2005
calisma        -> tek .exe, main() baslar, fonksiyonlar dosyasina bakilmadan cagrilir
header         -> bildirim (herkes derleyebilsin diye)
.cpp           -> govde (linker tek bir tane bulsun diye)
```

Bu bolum (19) burada bitiyor. Siradaki bolumun (20) ilk konusu constructor:
02'nin acik biraktigi "object olustugu anda alanlarin degerini kim
belirliyor?" sorusunun cevabi.
