#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0 // Suyun özgül ısısı

// Yardımcı fonksiyon tanımları
void tamponTemizle(void);
double pozitifDegerAl(const char *mesaj, int sifirOlabilirMi);
double reelDegerAl(const char *mesaj);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void tutanakBasligiYazdir(const char *muhendisAd, const char *sicilNo, const char *deneyBilgisi);
void sonucOzetiYazdir(const char * const *malzemeler, const double *sonuclar, const char *birim, int ondalik);

// 9 Deney fonksiyonu tanımları
void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const char *ad, const char *sicil);
void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const char *ad, const char *sicil);
void deney3_KutleOlcumu(const char * const *malzemeler, const double *rho, const char *ad, const char *sicil);
void deney4_IsiSigasi(const char * const *malzemeler, const double *rho, const double *c, const char *ad, const char *sicil);
void deney5_BoycaUzama(const char * const *malzemeler, const double *alpha, const char *ad, const char *sicil);
void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alpha, const char *ad, const char *sicil);
void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const char *ad, const char *sicil);
void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const char *ad, const char *sicil);
void deney9_IsilDenge(const char * const *malzemeler, const double *c, const char *ad, const char *sicil);

int main(void) {
    // 2.0 Malzeme Verileri (İndis sırası ve struct yasağı kuralına uygun paralel diziler)
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus", 
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    
    // Özgül ısı c (J/kg.K)
    const double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    
    // Özkütle rho (kg/m^3)
    const double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    
    // Boyca uzama katsayısı alpha (1/K)
    const double uzamaKatsayisi[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };
    
    // Isı iletkenliği k (W/m.K)
    const double isiIletkenligi[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAd[60];
    char sicilNo[30];
    int secim = -1;
    int yapilanDeneySayisi = 0;

    printf("=== MALZEME LABORATUVARI ISIL DENEY SIMULASYONU ===\n");
    printf("Muhendis Adi Soyadi: ");
    fgets(muhendisAd, sizeof(muhendisAd), stdin);
    *(muhendisAd + strcspn(muhendisAd, "\n")) = '\0';

    printf("Laboratuvar Sicil No: ");
    fgets(sicilNo, sizeof(sicilNo), stdin);
    *(sicilNo + strcspn(sicilNo, "\n")) = '\0';

    while (secim != 0) {
        printf("\n--- DENEY MENUSU ---\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("Seciminiz: ");

        if (scanf("%d", &secim) != 1) {
            printf("Uyari: Lutfen gecerli bir tam sayi giriniz!\n");
            tamponTemizle();
            secim = -1;
            continue;
        }
        tamponTemizle();

        if (secim < 0 || secim > 9) {
            printf("Uyari: Menu disi bir secim yaptiniz! Lutfen 0-9 arasi bir deger girin.\n");
            continue;
        }

        switch (secim) {
            case 1:
                deney1_IsiMiktari(malzemeler, ozgulIsi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 2:
                deney2_SicaklikDegisimi(malzemeler, ozgulIsi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 3:
                deney3_KutleOlcumu(malzemeler, ozkutle, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 4:
                deney4_IsiSigasi(malzemeler, ozkutle, ozgulIsi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 5:
                deney5_BoycaUzama(malzemeler, uzamaKatsayisi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 6:
                deney6_HacimceGenlesme(malzemeler, uzamaKatsayisi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 7:
                deney7_IsiIletimi(malzemeler, isiIletkenligi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 8:
                deney8_IsiticiSuresi(malzemeler, ozgulIsi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 9:
                deney9_IsilDenge(malzemeler, ozgulIsi, muhendisAd, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 0:
                printf("\nOturum sonlandiriliyor...\n");
                printf("Bu oturumda toplam %d deney gerceklestirildi. Iyi calismalar!\n", yapilanDeneySayisi);
                break;
        }
    }

    return 0;
}

// ============================================================================
// YARDIMCI FONKSİYONLAR
// ============================================================================

void tamponTemizle(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Kütle, uzunluk, alan, hacim, kalınlık ve güç gibi negatif olamayan değerler için
double pozitifDegerAl(const char *mesaj, int sifirOlabilirMi) {
    double deger;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%lf", &deger) != 1) {
            printf("Uyari: Gecersiz giris! Lutfen sayisal bir deger giriniz.\n");
            tamponTemizle();
            continue;
        }
        tamponTemizle();

        // KURAL 3.3: Negatif değerler SADECE ternary operatör (?:) ile mutlak değere çevrilir.
        deger = (deger < 0.0) ? -deger : deger;

        if (!sifirOlabilirMi && deger == 0.0) {
            printf("Uyari: Bu deger sifir olamaz (sifira bolme hatasi)! Lutfen yeniden giriniz.\n");
            continue;
        }
        return deger;
    }
}

// Sıcaklık, sıcaklık farkı (Delta T) ve Deney 2'deki Q gibi negatif olabilen değerler için
double reelDegerAl(const char *mesaj) {
    double deger;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%lf", &deger) != 1) {
            printf("Uyari: Gecersiz giris! Lutfen sayisal bir deger giriniz.\n");
            tamponTemizle();
            continue;
        }
        tamponTemizle();
        return deger;
    }
}

// KURAL 3.2: Pointer aritmetiği ile en büyük ve en küçük elemanın indisini bulma
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

// KURAL 3.5: Deney tutanağı üst bilgisi
void tutanakBasligiYazdir(const char *muhendisAd, const char *sicilNo, const char *deneyBilgisi) {
    printf("\n============================================================\n");
    printf("                     DENEY TUTANAGI\n");
    printf("============================================================\n");
    printf("Muhendis : %s\n", muhendisAd);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney    : %s\n", deneyBilgisi);
    printf("------------------------------------------------------------\n");
}

// Tüm deneylerin ortak En Yüksek / En Düşük çıktısını formatlı yazdırır
void sonucOzetiYazdir(const char * const *malzemeler, const double *sonuclar, const char *birim, int ondalik) {
    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    printf("------------------------------------------------------------\n");
    printf("En yuksek : %-10s (%.*f %s)\n", *(malzemeler + maxIndis), ondalik, *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %-10s (%.*f %s)\n", *(malzemeler + minIndis), ondalik, *(sonuclar + minIndis), birim);
    printf("============================================================\n");
}

// ============================================================================
// DENEY FONKSİYONLARI
// ============================================================================

void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double m = pozitifDegerAl("Cismin kutlesi (m, kg): ", 1);
    double deltaT = reelDegerAl("Sicaklik degisimi (Delta T, C): ");

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 1: Isi Miktari (m = %.2f kg, Delta T = %.2f C)", m, deltaT);
    tutanakBasligiYazdir(ad, sicil, baslik);

    if (deltaT < 0.0) {
        printf("Durum: cisim isi verdi.\n\n");
    } else if (deltaT > 0.0) {
        printf("Durum: cisim isi aldi.\n\n");
    } else {
        printf("Durum: isi alisverisi olmadi.\n\n");
    }


    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i)) * deltaT;
        printf("%-10s : Q = %12.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "J", 2);
    free(sonuclar);
}

void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double Q = reelDegerAl("Cisme verilen/alinan isi (Q, J): ");
    double m = pozitifDegerAl("Cismin kutlesi (m, kg - sifir olamaz): ", 0);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 2: Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)", Q, m);
    tutanakBasligiYazdir(ad, sicil, baslik);
    printf("Fiziksel Yorum: Ozgul isisi dusuk olan malzemelerde sicaklik degisimi daha yuksektir.\n\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = Q / (m * (*(c + i)));
        printf("%-10s : Delta T = %10.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "C", 2);
    free(sonuclar);
}

void deney3_KutleOlcumu(const char * const *malzemeler, const double *rho, const char *ad, const char *sicil) {
    double V = pozitifDegerAl("Numunenin hacmi (V, m^3): ", 1);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 3: Kutle Olcumu (V = %.4f m^3)", V);
    tutanakBasligiYazdir(ad, sicil, baslik);
    printf("Fiziksel Yorum: Esit hacimdeki numunelerde kutle dogrudan ozkutle ile orantilidir.\n\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * V;
        printf("%-10s : m = %12.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "kg", 2);
    free(sonuclar);
}

void deney4_IsiSigasi(const char * const *malzemeler, const double *rho, const double *c, const char *ad, const char *sicil) {
    double V = pozitifDegerAl("Numunenin hacmi (V, m^3): ", 1);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 4: Isi Sigasi (V = %.4f m^3)", V);
    tutanakBasligiYazdir(ad, sicil, baslik);
    printf("Fiziksel Yorum: Birim hacmin sicakligini 1 K artirmak icin gereken isi (C = rho * V * c).\n\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * V;
        *(sonuclar + i) = kutle * (*(c + i));
        printf("%-10s : m = %8.2f kg | C = %12.2f J/K\n", *(malzemeler + i), kutle, *(sonuclar + i));
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "J/K", 2);
    free(sonuclar);
}

void deney5_BoycaUzama(const char * const *malzemeler, const double *alpha, const char *ad, const char *sicil) {
    double L0 = pozitifDegerAl("Cubugun ilk boyu (L0, m): ", 1);
    double deltaT = reelDegerAl("Sicaklik degisimi (Delta T, C): ");

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 5: Boyca Uzama (L0 = %.2f m, Delta T = %.2f C)", L0, deltaT);
    tutanakBasligiYazdir(ad, sicil, baslik);
    printf("Fiziksel Yorum: %s\n\n", (deltaT < 0.0) ? "Soguma nedeniyle cubuklarda boyca buzulme (kisalma) gozlendi." : "Isinma nedeniyle cubuklarda boyca uzama gozlendi.");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaL_metre = L0 * (*(alpha + i)) * deltaT;
        double deltaL_mm = deltaL_metre * 1000.0;
        double L_son = L0 + deltaL_metre;

        *(sonuclar + i) = deltaL_mm;
        printf("%-10s : Delta L = %8.2f mm | L = %.6f m\n", *(malzemeler + i), deltaL_mm, L_son);
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "mm", 2);
    free(sonuclar);
}

void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alpha, const char *ad, const char *sicil) {
    double V0 = pozitifDegerAl("Cismin ilk hacmi (V0, m^3): ", 1);
    double deltaT = reelDegerAl("Sicaklik degisimi (Delta T, C): ");

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 6: Hacimce Genlesme (V0 = %.4f m^3, Delta T = %.2f C)", V0, deltaT);
    tutanakBasligiYazdir(ad, sicil, baslik);
    printf("Fiziksel Yorum: Izotrop katilarda hacimce genlesme katsayisi yaklasik 3*alpha alinir.\n\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaV_m3 = V0 * (3.0 * (*(alpha + i))) * deltaT;
        *(sonuclar + i) = deltaV_m3 * 1e6;
        printf("%-10s : Delta V = %12.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "cm^3", 2);
    free(sonuclar);
}

void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const char *ad, const char *sicil) {
    double A = pozitifDegerAl("Levhanin yuzey alani (A, m^2): ", 1);
    double d = pozitifDegerAl("Levhanin kalinligi (d, m - sifir olamaz): ", 0);
    double T1 = reelDegerAl("Sicak tarafin sicakligi (T1, C): ");
    double T2 = reelDegerAl("Soguk tarafin sicakligi (T2, C): ");

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 7: Isi Iletimi (A = %.2f m^2, d = %.4f m, T1 = %.2f C, T2 = %.2f C)", A, d, T1, T2);
    tutanakBasligiYazdir(ad, sicil, baslik);
    printf("Fiziksel Yorum: Fourier yasasina gore isi akisi yuksek iletkenlikte (metaller) hizli, camda yavastir.\n\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * A * (T1 - T2)) / d;
        printf("%-10s : P = %12.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "W", 2);
    free(sonuclar);
}

void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double m = pozitifDegerAl("Cismin kutlesi (m, kg): ", 1);
    
    double deltaT;
    while (1) {
        deltaT = reelDegerAl("Istenen sicaklik artisi (Delta T, C - negatif olamaz): ");
        if (deltaT < 0.0) {
            printf("Uyari: Isitici sogutma yapamaz! Lutfen negatif olmayan bir Delta T giriniz.\n");
            continue;
        }
        break;
    }

    double P = pozitifDegerAl("Isiticinin gucu (P, W - sifir olamaz): ", 0);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 8: Isitici Suresi (m = %.2f kg, Delta T = %.2f C, P = %.2f W)", m, deltaT, P);
    tutanakBasligiYazdir(ad, sicil, baslik);
    printf("Fiziksel Yorum: Ozgul isisi yuksek olan malzemelerin hedef sicakliga ulasma suresi daha uzundur.\n\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sure_sn = (m * (*(c + i)) * deltaT) / P;
        *(sonuclar + i) = sure_sn;

        int toplamSaniye = (int)(sure_sn + 0.5);
        int dakika = toplamSaniye / 60;
        int saniye = toplamSaniye % 60;

        printf("%-10s : t = %10.2f s (%02d:%02d dk:sn)\n", *(malzemeler + i), sure_sn, dakika, saniye);
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "s", 2);
    free(sonuclar);
}

void deney9_IsilDenge(const char * const *malzemeler, const double *c, const char *ad, const char *sicil) {
    double m1, m2, T1, T2;

    while (1) {
        m1 = pozitifDegerAl("Malzeme parcasinin kutlesi (m1, kg): ", 1);
        T1 = reelDegerAl("Malzemenin baslangic sicakligi (T1, C): ");
        m2 = pozitifDegerAl("Suyun kutlesi (m2, kg): ", 1);
        T2 = reelDegerAl("Suyun baslangic sicakligi (T2, C): ");

        if (m1 == 0.0 && m2 == 0.0) {
            printf("Uyari: m1 ve m2 birlikte sifir olamaz (payda sifir hatasi)! Lutfen degerleri yeniden giriniz.\n");
            continue;
        }
        break;
    }

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 9: Isil Denge (m1=%.2f kg, T1=%.2f C | m2=%.2f kg, T2=%.2f C)", m1, T1, m2, T2);
    tutanakBasligiYazdir(ad, sicil, baslik);

    if (T1 > T2) {
        printf("Fiziksel Yorum: Malzeme sudan sicak oldugu icin malzeme isi verdi, su isi aldi.\n\n");
    } else if (T1 < T2) {
        printf("Fiziksel Yorum: Su malzemeden sicak oldugu icin su isi verdi, malzeme isi aldi.\n\n");
    } else {
        printf("Fiziksel Yorum: Baslangic sicakliklari esit oldugu icin isi alisverisi olmadi.\n\n");
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = (m1 * (*(c + i)) * T1) + (m2 * C_SU * T2);
        double payda = (m1 * (*(c + i))) + (m2 * C_SU);
        *(sonuclar + i) = pay / payda;

        printf("%-10s : T_son = %10.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    sonucOzetiYazdir(malzemeler, sonuclar, "C", 2);
    free(sonuclar);
}
