// Uyku profili (yalniz hesap; Arduino'ya bagli degil, masaustunde test edilebilir: test/uyku_test.cpp).
//   sinus; 1) yumusak acilis (genlik %10 -> %100), 2) frekans f1 -> f2 ustel kayma, 3) f2'de sabit,
//   4) yumusak kapanis (genlik -> %10), sonra kapanir. Varsayilan: 30 uT, 30 dk, 10 Hz -> 3 Hz.
//   Sureler: gecis 60 s (her biri), kalanin %65'i kayma, %35'i sabit (30 dk -> 1 + 18.2 + 9.8 + 1 dk).
// Komut: uyku [B_uT] [dk] [f1_Hz] [f2_Hz]   ornek: uyku | uyku 20 | uyku 30 40 8 2.5
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>

struct UykuProfil {
  float b_uT = 30.0f, f1 = 10.0f, f2 = 3.0f;
  uint32_t gecis_s = 60, kayma_s = 1092, sabit_s = 588;

  uint32_t toplam() const { return 2 * gecis_s + kayma_s + sabit_s; }

  // t: baslangictan beri saniye
  float frekans(float t) const {
    if (t <= gecis_s) return f1;
    float x = (t - gecis_s) / (float)kayma_s;
    if (x >= 1.0f) return f2;
    return f1 * powf(f2 / f1, x);                   // ustel: her dakika ayni oranda azalir
  }

  float genlik(float t) const {                     // 0.1..1 (0'dan baslamaz: genlik duzeltmesi carpimsal)
    float T = (float)toplam(), a = 1.0f;
    if (t < gecis_s) a = t / gecis_s;
    else if (t > T - gecis_s) a = (T - t) / gecis_s;
    return fminf(fmaxf(a, 0.1f), 1.0f);
  }

  bool bitti(float t) const { return t >= (float)toplam(); }

  // "B dk f1 f2" (hepsi istege bagli). Sinirlar: B 1..b_max, dk 5..120, f 0.5..40 Hz. Hata -> false, profil degismez.
  bool ayarla(const char *arg, float b_max, float b_vars) {
    float v[4] = {b_vars, 30.0f, 10.0f, 3.0f};
    int n = arg ? sscanf(arg, "%f %f %f %f", &v[0], &v[1], &v[2], &v[3]) : 0;
    if (n < 0) n = 0;
    if (v[0] < 1.0f || v[0] > b_max || v[1] < 5.0f || v[1] > 120.0f) return false;
    for (int k = 2; k < 4; k++) if (v[k] < 0.5f || v[k] > 40.0f) return false;
    b_uT = v[0]; f1 = v[2]; f2 = v[3];
    gecis_s = 60;
    uint32_t kalan = (uint32_t)lroundf(v[1] * 60.0f) - 2 * gecis_s;
    kayma_s = (uint32_t)lroundf(kalan * 0.65f);
    sabit_s = kalan - kayma_s;
    return true;
  }
};
