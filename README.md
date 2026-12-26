# Editor slika

Konzolni program u C++17 za obradu slika u nijansama sive: negativ, promena osvetljenosti i rotacija, uz poništavanje i ponavljanje izmena.

## Prevođenje i pokretanje

Potrebni su CMake 3.16 ili noviji i C++17 kompajler. Iz korena projekta:

```
cmake -S . -B build
cmake --build build
./build/editor ulaz.pgm komande.txt izlaz.pgm 50
```

| Argument | Značenje |
|---|---|
| `ulaz.pgm` | putanja do ulazne slike |
| `komande.txt` | putanja do fajla sa komandama |
| `izlaz.pgm` | putanja do izlazne slike |
| `50` | kapacitet istorije izmena, od 1 do 50 |

Primeri se nalaze u folderu `data/`.

## Format slike

Koristi se binarni PGM (P5). Zaglavlje čine tri reda, svaki završen znakom `0x0A`:

```
P5
W H
255
```

Širina `W` i visina `H` su od 1 do 512, bez vodećih nula i razdvojene jednim razmakom. Iza zaglavlja sledi tačno `W * H` bajtova, red po red od gornjeg levog ugla. Vrednost 0 je crna, a 255 bela.

## Komande

Svaki neprazan red sadrži jednu komandu, velikim slovima.

| Komanda | Dejstvo |
|---|---|
| `INVERT` | piksel `p` postaje `255 - p` |
| `BRIGHTNESS d` | dodaje `d` (od -255 do 255) i ograničava na [0, 255] |
| `ROTATE_CW` | rotacija za 90° udesno |
| `ROTATE_CCW` | rotacija za 90° ulevo |
| `UNDO` | poništava poslednju aktivnu izmenu |
| `REDO` | ponavlja poslednju poništenu izmenu |
| `HISTORY` | ispisuje istoriju, od najstarije izmene ka najnovijoj |

- `UNDO` i `REDO` se zanemaruju ako tražena izmena ne postoji.
- Nova transformacija trajno uklanja sve poništene izmene.
- Kada je istorija puna, gubi se najstarija izmena.

Primer ispisa komande `HISTORY`:

```
1. INVERT
2. BRIGHTNESS 20
3. ROTATE_CW (UNDONE)
```

Za praznu istoriju ispisuje se `HISTORY EMPTY`.

## Greške

Argumenti, slika i svi redovi sa komandama proveravaju se pre izvršavanja. U slučaju greške ispisuje se poruka (za komande i broj reda), program vraća kod 1 i izlazna slika se ne upisuje.

## Struktura projekta

Zaglavlja su u `headers/`, a implementacije u `src/`.

| Klasa | Odgovornost |
|---|---|
| `Image` | dimenzije i pikseli slike, pristup preko `operator()` |
| `PgmIO` | čitanje i upis PGM P5 fajla |
| `Transformation` | apstraktna baza: `apply`, `undo`, `redo`, `describe` |
| `Invert`, `Brightness`, `Rotate` | pojedinačne transformacije |
| `RingBuffer` | kružni bafer fiksnog kapaciteta |
| `RingBufferIterator` | obilazak bafera od najstarijeg ka najnovijem |
| `History` | izvršavanje, `UNDO`, `REDO` i ispis istorije |
| `CommandParser` | provera i parsiranje fajla sa komandama |

## Projektne odluke

**Polimorfizam.** `History` radi samo sa baznom klasom `Transformation`. Za novu transformaciju potrebno je napisati izvedenu klasu i registrovati komandu u `CommandParser`, a istorija se ne menja.

**Podaci za poništavanje.**
- `Invert` ne čuva ništa, jer je negativ negativa original.
- `Rotate` čuva samo smer, a poništava se rotacijom na suprotnu stranu.
- `Brightness` čuva piksele pre izmene, jer se ograničavanjem na [0, 255] gubi informacija. U najgorem slučaju to je oko 12,5 MiB za 50 izmena slike 512 × 512.

**Kružni bafer.** Elementi su u vektoru fiksne veličine. Pozicija logičkog indeksa `i` je `(head + i) % kapacitet`, pa su dodavanje, uklanjanje najnovijeg i pristup po indeksu `O(1)`.

**Kopiranje bafera** je onemogućeno (`= delete`). Bafer je jedini vlasnik transformacija, a njegovo kopiranje programu nije potrebno i zahtevalo bi kloniranje polimorfnih objekata.

**Kopiranje slike.** `Image` čuva piksele u `std::vector`, pa podrazumevani konstruktor kopije i operator dodele prave duboku kopiju.

**Standardna biblioteka.**
- `std::unique_ptr`: svaka transformacija ima tačno jednog vlasnika, pa brojanje referenci nije potrebno.
- `std::map`: povezuje naziv komande sa funkcijom koja je pravi. Broj komandi je mali, pa je pretraga zanemarljiva.
- `std::transform` sa lambda izrazom: u `Invert` i `Brightness` menja svaki piksel u mestu.
- `std::clamp`: ograničava osvetljenost na dozvoljeni opseg.

## Testiranje

Rizični scenariji koje treba proveriti:

| Scenario | Očekivano ponašanje |
|---|---|
| Nekvadratna slika i rotacija | širina i visina se zamene |
| Četiri rotacije u istom smeru | slika jednaka ulaznoj |
| `BRIGHTNESS` sa zasićenjem, pa `UNDO` | slika jednaka ulaznoj |
| Više transformacija od `N` | ostaje poslednjih `N` |
| `UNDO` na praznoj istoriji, `REDO` bez poništenih | bez greške i bez promene |
| `UNDO`, pa nova transformacija, pa `REDO` | `REDO` nema dejstvo |
| Pikseli sa vrednostima 9, 10, 13 i 32 | učitavaju se nepromenjeni |
| Manjak ili višak bajtova u slici | greška, bez izlazne slike |
| Nepoznata komanda ili pogrešan argument | greška sa brojem reda |
| `N` jednako 0, 51 ili tekst | greška |