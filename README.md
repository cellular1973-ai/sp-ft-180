# SP-FT-180 · Yıldız-Poligon Tam Toroid

**Uygulama:** https://cellular1973-ai.github.io/sp-ft-180/sp_ft_180.html
(kök adres ve `spft180.html` aynı sayfayı açar)

SP-FT-180, tek telle Rodin (yıldız-poligon) düzeninde sarılmış Ø180 mm'lik bir tam toroid bobindir. Bobin beyaz kaidede durur; uçları kaidenin ön yüzündeki iki banana direğine bağlıdır. Sürücü ayrı bir kutudadır (12 V adaptör) ve kaideye iki kabloyla bağlanır. Telefon veya bilgisayardan Web Bluetooth ile kontrol edilir.

> Tıbbi cihaz değildir; herhangi bir hastalığın tanı veya tedavisi için tasarlanmamıştır. Kalp pili, defibrilatör veya başka bir aktif implant taşıyanlar kullanmamalıdır.

## Bobin

| | Değer |
|---|---|
| Gövde | Ø180 mm dış, Ø40 mm delik, 83 mm yükseklik, elips kesit |
| Sargı | tek tel, Rodin N = 37 poloidal × M = 15 toroidal, Ø1 mm bakır |
| Tel | 10,63 m · 233 mΩ · 42,3 µH (τ 0,18 ms) |
| Merkezde alan | 136 µT/A |
| Eksende +50 mm / +100 mm | 77 / 24 µT/A |
| Tüp içinde | 143 µT/A |
| 1 m uzakta | 0,03 µT/A |

Değerler Biot-Savart / Neumann hesabındandır; ölçümle doğrulanmadı.

## Uygulama (`sp_ft_180.html`)

- Bluetooth bağlantısı (cihaz adı `SPFT180`, `YB480` veya `COIL200`; bobin cihaz adından seçilir), Demo modu (cihazsız deneme, bobin elle seçilir)
- Uyku programı: sinüs, 1 dk yumuşak açılış → frekans f1'den f2'ye üstel iner → sabit → 1 dk yumuşak kapanış, kendiliğinden durur (varsayılan 30 µT, 30 dk, 10 → 3 Hz); aşama göstergesi
- Sinyal: sinüs, darbe (%10–50 doluluk), 7,83 Hz dar darbe; frekans 0,5–200 Hz
- Şiddet: 100–3000 mA tepe (YB-480: 10–500 mA, Coil200: 10–800 mA)
- Oturum: 10 / 20 / 30 / 60 dk veya en fazla 12 adımlı program (hazır programlar + kendi adımlarınız)
- Durum: bobin akımı, köprü gerilimi, besleme gerilimi, akım fazı, kalan süre, tahmini merkez ve tüp içi alan, dB/dt
- Telefona kurulabilir (PWA), çevrimdışı açılır

Web Bluetooth: Android'de Chrome, iPhone'da Bluefy tarayıcısı; sayfa HTTPS üzerinden açılmalıdır.

## YB-480 yastık bobini (aynı sürücü kutusu)

Uyku için yastığın altına konan tek, düz bobin.

| | Değer |
|---|---|
| Biçim | 480 × 320 mm stadyum (uçlar R160) spiral, 40 mm sargı bandı |
| Sargı | 2 kat × 72 = 144 tur, Ø0,5 mm emaye bakır, 173 m, ≈ 300 g |
| Elektrik | 15,2 Ω · 16,5 mH (τ 1,1 ms) |
| Beyin merkezinde (bobinden 15 cm) | 222 µT/A; baş 12 cm yana kayınca ≈ %7 düşer |
| 30 µT için | ≈ 135 mA, 2 V, 0,14 W |

Bu bobinle kartta akım ölçme direnci (R5) 50 mΩ olmalıdır. Değerler Biot-Savart hesabındandır; ölçümle doğrulanmadı.

## Coil200 dairesel bobin (aynı sürücü kutusu)

Coil200N×15H×120R: yastık altında da kullanılabilen çok katlı dairesel bobin.

| | Değer |
|---|---|
| Biçim | Ø240 mm (ortalama yarıçap 120 mm), 15 mm yükseklik |
| Sargı | 200 tur (25 eksenel × 8 radyal), Ø0,5 mm bakır, ≈ 151 m |
| Elektrik | ölçülen 13 Ω · 24 mH |
| Beyin merkezinde (bobinden 15 cm) | 233 µT/A; ensede (6 cm) 694 µT/A; bobin merkezinde 1045 µT/A |
| 30 µT için | ≈ 130 mA, 0,11 W |

En fazla 0,8 A (≈ 4 W ısı); 100 Hz sinüste 12 V besleme ≈ 0,57 A verebilir; yastık içinde yüksek akımda uzun süre kullanmayın. Kartta akım ölçme direnci 50 mΩ olmalıdır. Alan değerleri Biot-Savart hesabındandır.

## Sürücü kutusu

- ESP32 DevKitC V4 (38 pin, WROOM-32), soketli
- 12 V DC adaptör (5,5/2,1 mm jak) → 2 A PTC sigorta → SS54 ters kutup diyotu
- Tam köprü: 2 × IR2104 + 4 × IRF540N (TO-220), 40 kHz PWM, tek kutuplu sürüş
- 47 µH seri şok, 10 mΩ şönt + INA240A1 akım ölçümü; genlik kapalı çevrimle ayarlanır
- AP63205 5 V regülatör (DevKitC beslemesi)
- Korumalar: 4,5 A anlık akım kesme, besleme 10–15 V dışında durma, bobin bağlı değil algısı

Kart 115 × 50 mm, 2 katman. Kutu 121 × 61 × 32 mm (3B baskı); kaide 124 × 90 × 38 mm.

## Firmware (`firmware/spft180_surucu/`)

ESP32 DevKitC, Arduino-ESP32 core 3.x. Taslaktır, donanımda henüz denenmedi. Bobin `bobin.h` içinde seçilir.

```bash
# SP-FT-180
arduino-cli compile -b "esp32:esp32:esp32:PartitionScheme=huge_app" --upload -p COMx firmware/spft180_surucu
# YB-480 yastık bobini (Bluetooth adı YB480)
arduino-cli compile -b "esp32:esp32:esp32:PartitionScheme=huge_app" --build-property "compiler.cpp.extra_flags=-DBOBIN_YB480" --upload -p COMx firmware/spft180_surucu
# Coil200 dairesel bobin (Bluetooth adı COIL200)
arduino-cli compile -b "esp32:esp32:esp32:PartitionScheme=huge_app" --build-property "compiler.cpp.extra_flags=-DBOBIN_C200" --upload -p COMx firmware/spft180_surucu
```

Uyku profili hesabının masaüstü testi: `g++ -std=c++17 firmware/spft180_surucu/test/uyku_test.cpp -o uyku_test && ./uyku_test`

Komutlar (seri port 115200 ve Bluetooth aynı):

```
on | off | a <mA> | t <dakika> | f <Hz> | m sinus | m darbe | d <yüzde> | w <us>
schumann | led on|off | s | cal
uyku [B_µT] [dk] [f1_Hz] [f2_Hz]   örnek: uyku 30 30 10 3
p <f>/<s|dNN|wNNN>/<dk>,...     örnek: p 7.83/w500/5,10/s/10,100/d25/5
```

Bluetooth servisi `7a1c0201-5b4e-4f6a-9c1d-2e3f4a5b6c7d` (komut `…0202`, durum `…0203`).
