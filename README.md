# MinerCraft Switch

PSP surumunun Nintendo Switch homebrew portu (libnx + OpenGL/Mesa).

Her gonderimde GitHub Actions `minercraft.nro` uretir (Actions sekmesi > son calisma > Artifacts).
`minercraft.nro` dosyasini SD kartta `switch/` klasorune kopyala, Homebrew Menu'den ac.

## Kontroller
| Dugme | Islev |
|---|---|
| Sol analog | Yuru (ileri 2 kez it: kos) |
| Sag analog | Etrafa bak |
| A | Zipla (cift bas: ucus, yaratici mod) |
| B / D-Pad asagi | Comel / ucarken alcal |
| ZL (veya L) | Blok koy / ye / etkilesim |
| ZR (veya R) | Kir / saldir |
| D-Pad sol/sag | Hotbar |
| D-Pad yukari / sol analog tiklama | Kosu ac/kapat |
| Y | Envanter |
| X | Eldeki esyayi at |
| + | Menu |
| Menu / envanterde A, B, X | Onay, geri, bol / tek tane |

## Kayit
`sdmc:/switch/MinerCraft/world.sav` (PSP kayit dosyasi buraya kopyalanirsa okunur).
Hata ayiklama gunlugu: `sdmc:/switch/MinerCraft/log.txt`.

## Dosyalar
- `source/main.c`: oyun (PSP kodundan, grafik/ses/giris katmani Switch'e uyarlandi)
- `source/gx.c`, `source/gx.h`: PSP `sceGu`/`sceGum` cagrilarini OpenGL 3.3 core uzerine oturtan uyum katmani
