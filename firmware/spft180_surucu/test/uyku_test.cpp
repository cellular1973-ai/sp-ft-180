// Masaustu testi: g++ -std=c++17 -I.. uyku_test.cpp -o uyku_test && ./uyku_test
#include <initializer_list>
#include <cmath>
#include <cstdio>
#include "../uyku.h"

static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("HATA satir %d: %s\n", __LINE__, #c); fails++; } } while (0)
static bool near(float a, float b, float e = 1e-3f) { return fabsf(a - b) <= e; }

int main() {
  UykuProfil p;
  CHECK(p.ayarla("", 110.0f, 30.0f));                       // varsayilan
  CHECK(p.toplam() == 1800);
  CHECK(p.gecis_s == 60 && p.kayma_s + p.sabit_s == 1680);
  CHECK(near(p.frekans(0), 10.0f) && near(p.frekans(60), 10.0f));
  CHECK(near(p.frekans(60 + p.kayma_s / 2.0f), sqrtf(30.0f), 1e-3f));   // ustel orta nokta = sqrt(f1 f2)
  CHECK(near(p.frekans(60 + p.kayma_s), 3.0f) && near(p.frekans(1799), 3.0f));
  float prev = 99;                                          // monoton azalma
  for (int t = 0; t <= 1800; t++) { float f = p.frekans(t); CHECK(f <= prev + 1e-6f); prev = f; }
  CHECK(near(p.genlik(0), 0.1f) && near(p.genlik(30), 0.5f) && near(p.genlik(60), 1.0f));
  CHECK(near(p.genlik(900), 1.0f) && near(p.genlik(1770), 0.5f) && near(p.genlik(1800), 0.1f));
  CHECK(!p.bitti(1799) && p.bitti(1800));
  // parametreli
  CHECK(p.ayarla("20 40 8 2.5", 110.0f, 30.0f));
  CHECK(near(p.b_uT, 20) && near(p.f1, 8) && near(p.f2, 2.5f) && p.toplam() == 2400);
  // hatalilar profili degistirmez
  CHECK(!p.ayarla("200", 110.0f, 30.0f) && near(p.b_uT, 20));
  CHECK(!p.ayarla("30 3", 110.0f, 30.0f));
  CHECK(!p.ayarla("30 30 50", 110.0f, 30.0f));
  CHECK(!p.ayarla("30 30 10 0.1", 110.0f, 30.0f));
  CHECK(p.ayarla("abc", 110.0f, 30.0f) && near(p.b_uT, 30));   // sayi yok -> varsayilan
  // profil tablosu (YB-480: 221.9 uT/A)
  p.ayarla("", 110.0f, 30.0f);
  for (int t : {0, 30, 60, 300, 600, 900, 1152, 1500, 1740, 1770, 1799})
    printf("t=%4ds f=%5.2f Hz genlik=%.2f I=%5.1f mA B=%4.1f uT\n", t, p.frekans(t), p.genlik(t),
           p.b_uT / 221.9f * p.genlik(t) * 1000, p.b_uT * p.genlik(t));
  printf(fails ? "%d HATA\n" : "TUM TESTLER GECTI\n", fails);
  return fails != 0;
}
