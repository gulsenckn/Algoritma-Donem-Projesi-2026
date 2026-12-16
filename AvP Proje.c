#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define SU_OZGUL_ISI 4186.0

/* Malzemeler ve fiziksel özellikleri: tüm diziler aynı indis sırasındadır. */
const char *malzemeler[MALZEME_SAYISI] = {
    "Alüminyum", "Bakir", "Demir", "Gümüs",
    "Altin", "Kursun", "Titanyum", "Cam"
};

double ozgulIsi[MALZEME_SAYISI] = {
    900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
};

double ozkutle[MALZEME_SAYISI] = {
    2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
};

double genlesmeKatsayisi[MALZEME_SAYISI] = {
    23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
};

double isiIletkenligi[MALZEME_SAYISI] = {
    237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
};

char muhendisAdi[100];
char sicilNo[50];
int yapilanDeney = 0;

/* Sayisal girdiyi guvenli bicimde okur. */
double sayiOku(const char *mesaj) {
    double deger;
    int sonuc;
    int karakter;

    while (1) {
        printf("%s", mesaj);
        sonuc = scanf("%lf", &deger);

        if (sonuc == 1) {
            while ((karakter = getchar()) != '\n' && karakter != EOF) {
                /* Satirin kalanini temizle. */
            }
            return deger;
        }

        if (sonuc == EOF) {
            printf("\nGirdi okunamadi. Program sonlandiriliyor.\n");
            exit(EXIT_FAILURE);
        }

        printf("Hatali giris! Lutfen sayisal bir deger giriniz.\n");
        while ((karakter = getchar()) != '\n' && karakter != EOF) {
            /* Hatali girdiyi temizle. */
        }
    }
}

/* Negatif olamayacak fiziksel buyuklukleri ternary ile mutlak deger yapar. */
double negatifOlmayanOku(const char *mesaj) {
    double deger = sayiOku(mesaj);
    deger = (deger < 0.0) ? -deger : deger;
    return deger;
}

void tutanakBasligi(int deneyNo, const char *deneyAdi) {
    printf("\n\n DENEY TUTANAGI \n");
    printf("Muhendis : %s\n", muhendisAdi);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney %d : %s\n", deneyNo, deneyAdi);
    printf("-----------------------------------\n");
}

/* Isaretli degerlerle en buyuk/en kucuk sonucu bulur.
   Esitlikte ilk indis korunur. */
void enBuyukEnKucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void sonuclariYazdir(const char **adlar, const char *etiket, const char *birim,
                     const double *sonuclar) {
    int i;
    int maxIndis, minIndis;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %s = %.2f %s\n",
               *(adlar + i), etiket, *(sonuclar + i), birim);
    }

    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("-----------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n",
           *(adlar + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %s (%.2f %s)\n",
           *(adlar + minIndis), *(sonuclar + minIndis), birim);
}

/* 1. Isi miktari: Q = m*c*DeltaT */
void isiMiktariDeneyi(const char **adlar, const double *c,
                      const double *mPtr, const double *deltaTPtr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(1, "Isi Miktari Deneyi");
    printf("Kutle = %.2f kg, Sicaklik degisimi = %.2f C\n", *mPtr, *deltaTPtr);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*mPtr) * (*(c + i)) * (*deltaTPtr);
    }

    sonuclariYazdir(adlar, "Q", "J", sonuclar);
    if (*deltaTPtr < 0.0)
        printf("Yorum: Sicaklik degisimi negatif oldugu icin cisim isi verdi.\n");
    else if (*deltaTPtr > 0.0)
        printf("Yorum: Sicaklik degisimi pozitif oldugu icin cisim isi aldi.\n");
    else
        printf("Yorum: Sicaklik degisimi olmadigi icin isi alisverisi yoktur.\n");

    free(sonuclar);
}
/* 2. Sicaklik degisimi: DeltaT = Q/(m*c) */
void sicaklikDegisimiDeneyi(const char **adlar, const double *c,
                            const double *qPtr, const double *mPtr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(2, "Sicaklik Degisimi Deneyi");
    printf("Verilen isi = %.2f J, Kutle = %.2f kg\n", *qPtr, *mPtr);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*qPtr) / ((*mPtr) * (*(c + i)));
    }

    sonuclariYazdir(adlar, "DeltaT", "C", sonuclar);
    if (*qPtr < 0.0)
        printf("Yorum: Negatif isi, cismin sicakliginin azaldigini gosterir.\n");
    else
        printf("Yorum: Pozitif isi, cismin sicakliginin arttigini gosterir.\n");

    free(sonuclar);
}

/* 3. Kutle olcumu: m = rho*V */
void kutleOlcumDeneyi(const char **adlar, const double *rho,
                      const double *vPtr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(3, "Kutle Olcum Deneyi");
    printf("Numune hacmi = %.2f m^3\n", *vPtr);

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*(rho + i)) * (*vPtr);

    sonuclariYazdir(adlar, "m", "kg", sonuclar);
    printf("Yorum: Ayni hacimde kutlesi en buyuk olan malzeme, ozkutlesi en buyuk malzemedir.\n");

    free(sonuclar);
}

/* 4. Isi sigasi: C = rho*V*c */
void isiSigasiDeneyi(const char **adlar, const double *c,
                     const double *rho, const double *vPtr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(4, "Isi Sigasi Deneyi");
    printf("Numune hacmi = %.2f m^3\n", *vPtr);

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*(rho + i)) * (*vPtr) * (*(c + i));

    sonuclariYazdir(adlar, "C", "J/K", sonuclar);
    printf("Yorum: Isi sigasi buyuk olan numunenin sicakligini 1 K artirmak icin daha fazla isi gerekir.\n");

    free(sonuclar);
}

/* 5. Boyca uzama: DeltaL = L0*alpha*DeltaT; son boy = L0+DeltaL */
void boycaUzamaDeneyi(const char **adlar, const double *alpha,
                      const double *l0Ptr, const double *deltaTPtr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(5, "Boyca Uzama Deneyi");
    printf("Ilk boy = %.2f m, Sicaklik degisimi = %.2f C\n", *l0Ptr, *deltaTPtr);

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*l0Ptr) * (*(alpha + i)) * (*deltaTPtr) * 1000.0;

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double deltaLMetre = *(sonuclar + i) / 1000.0;
        double sonBoy = (*l0Ptr) + deltaLMetre;
        printf("%-12s : DeltaL = %10.2f mm, Son boy = %.6f m\n",
               *(adlar + i), *(sonuclar + i), sonBoy);
    }

    {
        int maxIndis, minIndis;
        enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
        printf("-----------------------------------\n");
        printf("En yuksek uzama : %s (%.2f mm)\n",
               *(adlar + maxIndis), *(sonuclar + maxIndis));
        printf("En dusuk uzama  : %s (%.2f mm)\n",
               *(adlar + minIndis), *(sonuclar + minIndis));
    }

    if (*deltaTPtr < 0.0)
        printf("Yorum: Sicaklik azaldigi icin malzemelerde boyca kisalma gorulur.\n");
    else
        printf("Yorum: Sicaklik arttikca malzemeler boyca uzar.\n");

    free(sonuclar);
}

/* 6. Hacimce genlesme: DeltaV = V0*(3*alpha)*DeltaT */
void hacimceGenlesmeDeneyi(const char **adlar, const double *alpha,
                           const double *v0Ptr, const double *deltaTPtr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(6, "Hacimce Genlesme Deneyi");
    printf("Ilk hacim = %.2f m^3, Sicaklik degisimi = %.2f C\n", *v0Ptr, *deltaTPtr);

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*v0Ptr) * (3.0 * (*(alpha + i))) * (*deltaTPtr) * 1e6;

    sonuclariYazdir(adlar, "DeltaV", "cm^3", sonuclar);
    if (*deltaTPtr < 0.0)
        printf("Yorum: Sicaklik azaldigi icin numunelerin hacmi azalir.\n");
    else
        printf("Yorum: Sicaklik arttikca numunelerin hacmi artar.\n");

    free(sonuclar);
}

/* 7. Isi iletimi: P = k*A*(T1-T2)/d */
void isiIletimiDeneyi(const char **adlar, const double *k,
                      const double *aPtr, const double *dPtr,
                      const double *t1Ptr, const double *t2Ptr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(7, "Isi Iletimi Deneyi");
    printf("Alan = %.2f m^2, Kalinlik = %.2f m, T1 = %.2f C, T2 = %.2f C\n",
           *aPtr, *dPtr, *t1Ptr, *t2Ptr);

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = (*(k + i)) * (*aPtr) * ((*t1Ptr) - (*t2Ptr)) / (*dPtr);

    sonuclariYazdir(adlar, "P", "W", sonuclar);
    printf("Yorum: Isil iletkenligi buyuk olan malzeme, ayni kosullarda daha fazla isi aktarir.\n");

    free(sonuclar);
}

/* 8. Isitici suresi: t = m*c*DeltaT/P */
void isiticiSuresiDeneyi(const char **adlar, const double *c,
                         const double *mPtr, const double *deltaTPtr,
                         const double *pPtr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(8, "Isitici Suresi Deneyi");
    printf("Kutle = %.2f kg, Sicaklik artisi = %.2f C, Isitici gucu = %.2f W\n",
           *mPtr, *deltaTPtr, *pPtr);

    for (i = 0; i < MALZEME_SAYISI; i++)
        *(sonuclar + i) = ((*mPtr) * (*(c + i)) * (*deltaTPtr)) / (*pPtr);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double toplamSaniye = *(sonuclar + i);
        int dakika = (int)(toplamSaniye / 60.0);
        double saniye = toplamSaniye - (dakika * 60.0);
        printf("%-12s : t = %.2f s (%d dakika : %.2f saniye)\n",
               *(adlar + i), toplamSaniye, dakika, saniye);
    }

    {
        int maxIndis, minIndis;
        enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
        printf("-----------------------------------\n");
        printf("En uzun sure : %s (%.2f s)\n",
               *(adlar + maxIndis), *(sonuclar + maxIndis));
        printf("En kisa sure : %s (%.2f s)\n",
               *(adlar + minIndis), *(sonuclar + minIndis));
    }
    printf("Yorum: Ozgul isi buyuk olan malzemeyi ayni kosullarda isitmak daha uzun surer.\n");

    free(sonuclar);
}

/* 9. Isil denge: Tson = (m1*c*T1 + m2*csu*T2)/(m1*c + m2*csu) */
void isilDengeDeneyi(const char **adlar, const double *c,
                     const double *m1Ptr, const double *t1Ptr,
                     const double *m2Ptr, const double *t2Ptr) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    int i;

    if (sonuclar == NULL) {
        printf("Bellek ayirma hatasi! Deney gerceklestirilemedi.\n");
        return;
    }

    tutanakBasligi(9, "Isil Denge (Kalorimetre) Deneyi");
    printf("Malzeme: m1 = %.2f kg, T1 = %.2f C | Su: m2 = %.2f kg, T2 = %.2f C\n",
           *m1Ptr, *t1Ptr, *m2Ptr, *t2Ptr);

    for (i = 0; i < MALZEME_SAYISI; i++) {
        double pay = ((*m1Ptr) * (*(c + i)) * (*t1Ptr)) +
                     ((*m2Ptr) * SU_OZGUL_ISI * (*t2Ptr));
        double payda = ((*m1Ptr) * (*(c + i))) +
                       ((*m2Ptr) * SU_OZGUL_ISI);
        *(sonuclar + i) = pay / payda;
    }

    sonuclariYazdir(adlar, "Tson", "C", sonuclar);

    if (*t1Ptr > *t2Ptr)
        printf("Yorum: Malzeme isi verdi, su isi aldi.\n");
    else if (*t1Ptr < *t2Ptr)
        printf("Yorum: Malzeme isi aldi, su isi verdi.\n");
    else
        printf("Yorum: T1 = T2 oldugu icin isi alisverisi olmadi.\n");

    printf("Not: Denge sicakligi, verilen kosullarda malzeme ve suyun ortak son sicakligidir.\n");
    free(sonuclar);
}

void menuYazdir(void) {
    printf("\n DENEY MENUSU \n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Programi Bitir\n");
    printf("\n");
}

int main(void) {
    int secim;

    printf("\n");
    printf("   ISIL DENEY LABORATUVARI SIMULASYONU\n");
    printf("\n");
    printf("Muhendisin adi soyadi: ");
    if (fgets(muhendisAdi, sizeof(muhendisAdi), stdin) == NULL) {
        printf("Isim okunamadi.\n");
        return EXIT_FAILURE;
    }
    { char *satirSonu = strchr(muhendisAdi, '\n'); if (satirSonu != NULL) *satirSonu = '\0'; }

    printf("Laboratuvar sicil numarasi: ");
    if (fgets(sicilNo, sizeof(sicilNo), stdin) == NULL) {
        printf("Sicil numarasi okunamadi.\n");
        return EXIT_FAILURE;
    }
    { char *satirSonu = strchr(sicilNo, '\n'); if (satirSonu != NULL) *satirSonu = '\0'; }

    while (1) {
        menuYazdir();
        secim = (int)sayiOku("Deney seciminiz (0-9): ");

        if (secim == 0) {
            printf("\n OTURUM OZETI \n");
            printf("Muhendis : %s\n", muhendisAdi);
            printf("Sicil No : %s\n", sicilNo);
            printf("Yapilan deney sayisi: %d\n", yapilanDeney);
            printf("Laboratuvar oturumu sona erdi.\n");
            break;
        }

        if (secim < 1 || secim > 9) {
            printf("Gecersiz secim! Lutfen 0-9 arasinda bir secim yapiniz.\n");
            continue;
        }

        if (secim == 1) {
            double m = negatifOlmayanOku("Cismin kutlesi (kg): ");
            double deltaT = sayiOku("Sicaklik degisimi (C): ");
            isiMiktariDeneyi(malzemeler, ozgulIsi, &m, &deltaT);
        } else if (secim == 2) {
            double q = sayiOku("Cisme verilen/alinan isi (J): ");
            double m;
            do {
                m = negatifOlmayanOku("Cismin kutlesi (kg, sifirdan buyuk): ");
                if (m == 0.0)
                    printf("Kutle sifir olamaz. Lutfen yeniden giriniz.\n");
            } while (m == 0.0);
            sicaklikDegisimiDeneyi(malzemeler, ozgulIsi, &q, &m);
        } else if (secim == 3) {
            double v = negatifOlmayanOku("Numune hacmi (m^3): ");
            kutleOlcumDeneyi(malzemeler, ozkutle, &v);
        } else if (secim == 4) {
            double v = negatifOlmayanOku("Numune hacmi (m^3): ");
            isiSigasiDeneyi(malzemeler, ozgulIsi, ozkutle, &v);
        } else if (secim == 5) {
            double l0 = negatifOlmayanOku("Cubugun ilk boyu (m): ");
            double deltaT = sayiOku("Sicaklik degisimi (C): ");
            boycaUzamaDeneyi(malzemeler, genlesmeKatsayisi, &l0, &deltaT);
        } else if (secim == 6) {
            double v0 = negatifOlmayanOku("Cismin ilk hacmi (m^3): ");
            double deltaT = sayiOku("Sicaklik degisimi (C): ");
            hacimceGenlesmeDeneyi(malzemeler, genlesmeKatsayisi, &v0, &deltaT);
        } else if (secim == 7) {
            double alan = negatifOlmayanOku("Levhanin alani (m^2): ");
            double d;
            do {
                d = negatifOlmayanOku("Levhanin kalinligi (m, sifirdan buyuk): ");
                if (d == 0.0)
                    printf("Kalinlik sifir olamaz. Lutfen yeniden giriniz.\n");
            } while (d == 0.0);
            double t1 = sayiOku("Sicak tarafin sicakligi T1 (C): ");
            double t2 = sayiOku("Soguk tarafin sicakligi T2 (C): ");
            isiIletimiDeneyi(malzemeler, isiIletkenligi, &alan, &d, &t1, &t2);
        } else if (secim == 8) {
            double m = negatifOlmayanOku("Cismin kutlesi (kg): ");
            double deltaT;
            do {
                deltaT = sayiOku("Istenen sicaklik artisi DeltaT (C, negatif olamaz): ");
                if (deltaT < 0.0)
                    printf("Isitici sogutma yapamaz. Negatif DeltaT girilemez.\n");
            } while (deltaT < 0.0);
            double p;
            do {
                p = negatifOlmayanOku("Isiticinin gucu (W, sifirdan buyuk): ");
                if (p == 0.0)
                    printf("Isitici gucu sifir olamaz. Lutfen yeniden giriniz.\n");
            } while (p == 0.0);
            isiticiSuresiDeneyi(malzemeler, ozgulIsi, &m, &deltaT, &p);
        } else if (secim == 9) {
            double m1, m2, t1, t2;
            do {
                m1 = negatifOlmayanOku("Malzeme kutlesi m1 (kg): ");
                m2 = negatifOlmayanOku("Su kutlesi m2 (kg): ");
                if (m1 == 0.0 && m2 == 0.0)
                    printf("m1 ve m2 ayni anda sifir olamaz. Iki kutleyi yeniden giriniz.\n");
            } while (m1 == 0.0 && m2 == 0.0);
            t1 = sayiOku("Malzemenin ilk sicakligi T1 (C): ");
            t2 = sayiOku("Suyun ilk sicakligi T2 (C): ");
            isilDengeDeneyi(malzemeler, ozgulIsi, &m1, &t1, &m2, &t2);
        }

        yapilanDeney++;
        printf("\nDeney tamamlandi. Ana menuye donuluyor...\n");
    }

    return 0;
}

