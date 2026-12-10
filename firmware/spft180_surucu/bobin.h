// Bobin secimi: ayni surucu kutusu (12 V, IR2104 kopru, INA240A1) iki bobinle kullanilir.
//   varsayilan : SP-FT-180 Rodin tam toroid (0.23 Ohm)
//   BOBIN_YB480: YB-480 yastik bobini (girdap_bobin/dogrulama/yastik_bobin.py): 480x320 stadyum spiral, 144 tur
//                O0.5 Cu, 15.2 Ohm, 16.5 mH, beyin merkezinde (bobinden 150 mm) 222 uT/A
// YB-480 icin derleme: arduino-cli compile ... --build-property "compiler.cpp.extra_flags=-DBOBIN_YB480"
// YB-480 kartinda sont 50 mOhm olmali (R5): 10 mOhm ile 135 mA yalniz 27 mV verir, ADC icin cok kaba.
#pragma once

#ifdef BOBIN_YB480
constexpr const char *BOBIN_AD  = "YB480";
constexpr float SONT_OHM        = 0.050f;          // INA240A1 x20 -> 1 V/A, olcum araligi +-1.6 A
constexpr float BOBIN_R         = 15.19f;          // Ohm, 20 C
constexpr float BOBIN_L         = 16.47e-3f;       // H
constexpr float UT_PER_A        = 221.9f;          // beyin merkezi (bobin ust yuzunden 150 mm), 1 A
constexpr float I_SET_MAX       = 0.50f;           // A tepe (~110 uT); kopru zaten en fazla ~0.75 A verebilir
constexpr float I_TRIP          = 1.2f;            // A anlik
constexpr float UYKU_B_UT_VARS  = 30.0f;           // uyku profili varsayilan hedef (beyin merkezi)
#else
constexpr const char *BOBIN_AD  = "SPFT180";
constexpr float SONT_OHM        = 0.010f;          // INA240A1 x20 -> 0.2 V/A, +-8 A
constexpr float BOBIN_R         = 0.233f;
constexpr float BOBIN_L         = 42.3e-6f;
constexpr float UT_PER_A        = 136.3f;          // toroid merkezi, 1 A
constexpr float I_SET_MAX       = 3.0f;            // A tepe (merkezde ~410 uT)
constexpr float I_TRIP          = 4.5f;
constexpr float UYKU_B_UT_VARS  = 30.0f;
#endif

constexpr float R_DEVRE = 0.08f;                   // sok + kopru + sont (ilk tahmin)
constexpr float R_INIT  = BOBIN_R + R_DEVRE;       // ileri besleme icin toplam direnc
