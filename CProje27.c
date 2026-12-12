#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C_SU 4186.0

const char *malzemeler[8] = {"Aluminyum", "Bakir", "Demir", "Gumus", "Altin", "Kursun", "Titanyum", "Cam"};
const double ozgulIsi[8]  = {900, 385, 450, 235, 129, 128, 523, 840};
const double ozkutle[8]   = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
const double uzamaKat[] = {0.000023, 0.000017, 0.000012, 0.000019, 0.000014, 0.000029, 0.0000086, 0.000009};
const double iletkenlik[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};

void menu_genel(){
    printf("\nANA MENU\n");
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
    printf("Secim: ");
}

/* ---------- Yardimci fonksiyonlar ---------- */

void temizle(){
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF);
}

/* Sayi okur; sayi degilse tekrar ister. Deger pointer ile doner. */
void okuDouble(const char *mesaj, double *deger){
    while(1){
        printf("%s", mesaj);
        int r = scanf("%lf", deger);
        if(r == EOF) exit(1);
        temizle();
        if(r == 1) return;
        printf("Uyari: Gecersiz giris, lutfen bir sayi girin!\n");
    }
}

/* Negatif olamayan degerler: ternary ile mutlak deger */
void okuPozitif(const char *mesaj, double *deger){
    okuDouble(mesaj, deger);
    *deger = (*deger < 0) ? -*deger : *deger;
}

void baslikYaz(const char *isim, const char *sicil){
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", isim);
    printf("Sicil No : %s\n", sicil);
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis){
    *maxIndis = 0;
    *minIndis = 0;
    for(int i = 1; i < n; i++){
        if(*(sonuclar + i) > *(sonuclar + *maxIndis)) *maxIndis = i;
        if(*(sonuclar + i) < *(sonuclar + *minIndis)) *minIndis = i;
    }
}

void ozetYaz(const char **mal, const double *sonuc, const char *birim){
    int mx, mn;
    enBuyukEnKucuk(sonuc, 8, &mx, &mn);
    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(mal + mx), *(sonuc + mx), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(mal + mn), *(sonuc + mn), birim);
}

/* ---------- Deneyler ---------- */

void isiMiktariDeneyi(const char **mal, const double *c, const char *isim, const char *sicil){
    double m, dT;
    printf("\nIsi miktari deneyini gerceklestireceksin %s\n", isim);
    okuPozitif("Cismin kutlesi ne kadardir?(kg cinsinden)\n", &m);
    okuDouble("Sicaklik degisimi ne kadardir?(C cinsinden, negatif olabilir)\n", &dT);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++)
        *(sonuc + i) = m * *(c + i) * dT;

    baslikYaz(isim, sicil);
    printf("Deney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", m, dT);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++)
        printf("%s : Q = %.2f J\n", *(mal + i), *(sonuc + i));
    ozetYaz(mal, sonuc, "J");
    if(dT < 0) printf("Yorum    : dT negatif, cisim isi verdi.\n");
    else if(dT > 0) printf("Yorum    : dT pozitif, cisim isi aldi.\n");
    else printf("Yorum    : Sicaklik degismedi, isi alisverisi yok.\n");
    free(sonuc);
}

void sicaklikDegisimiDeneyi(const char **mal, const double *c, const char *isim, const char *sicil){
    double Q, m;
    printf("\nSicaklik degisimi deneyini gerceklestireceksin %s\n", isim);
    okuDouble("Cisme verilen isi ne kadardir?(J cinsinden, negatif olabilir)\n", &Q);
    do{
        okuPozitif("Cismin kutlesi ne kadardir?(kg cinsinden)\n", &m);
        if(m == 0) printf("Uyari: Kutle sifir olamaz, tekrar girin!\n");
    }while(m == 0);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++)
        *(sonuc + i) = Q / (m * *(c + i));

    baslikYaz(isim, sicil);
    printf("Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", Q, m);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++)
        printf("%s : dT = %.2f C\n", *(mal + i), *(sonuc + i));
    ozetYaz(mal, sonuc, "C");
    free(sonuc);
}

void kutleOlcumDeneyi(const char **mal, const double *rho, const char *isim, const char *sicil){
    double V;
    printf("\nKutle olcum deneyini gerceklestireceksin %s\n", isim);
    okuPozitif("Numunenin hacmi ne kadardir?(m^3 cinsinden)\n", &V);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++)
        *(sonuc + i) = *(rho + i) * V;

    baslikYaz(isim, sicil);
    printf("Deney 3 : Kutle Olcumu (V = %.2f m^3)\n", V);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++)
        printf("%s : m = %.2f kg\n", *(mal + i), *(sonuc + i));
    ozetYaz(mal, sonuc, "kg");
    free(sonuc);
}

void isiSigasiDeneyi(const char **mal, const double *c, const double *rho, const char *isim, const char *sicil){
    double V;
    printf("\nIsi sigasi deneyini gerceklestireceksin %s\n", isim);
    okuPozitif("Numunenin hacmi ne kadardir?(m^3 cinsinden)\n", &V);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++){
        double kutle = *(rho + i) * V;
        *(sonuc + i) = kutle * *(c + i);
    }

    baslikYaz(isim, sicil);
    printf("Deney 4 : Isi Sigasi (V = %.2f m^3)\n", V);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++)
        printf("%s : C = %.2f J/K\n", *(mal + i), *(sonuc + i));
    ozetYaz(mal, sonuc, "J/K");
    free(sonuc);
}

void boycaUzamaDeneyi(const char **mal, const double *alfa, const char *isim, const char *sicil){
    double L0, dT;
    printf("\nBoyca uzama deneyini gerceklestireceksin %s\n", isim);
    okuPozitif("Cubugun ilk boyu ne kadardir?(m cinsinden)\n", &L0);
    okuDouble("Sicaklik degisimi ne kadardir?(C cinsinden, negatif olabilir)\n", &dT);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++)
        *(sonuc + i) = L0 * *(alfa + i) * dT * 1000.0;   /* mm */

    baslikYaz(isim, sicil);
    printf("Deney 5 : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", L0, dT);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++){
        double L = L0 + *(sonuc + i) / 1000.0;
        printf("%s : dL = %.2f mm, L = %.6f m\n", *(mal + i), *(sonuc + i), L);
    }
    ozetYaz(mal, sonuc, "mm");
    free(sonuc);
}

void hacimceGenlesmeDeneyi(const char **mal, const double *alfa, const char *isim, const char *sicil){
    double V0, dT;
    printf("\nHacimce genlesme deneyini gerceklestireceksin %s\n", isim);
    okuPozitif("Cismin ilk hacmi ne kadardir?(m^3 cinsinden)\n", &V0);
    okuDouble("Sicaklik degisimi ne kadardir?(C cinsinden, negatif olabilir)\n", &dT);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++)
        *(sonuc + i) = V0 * (3.0 * *(alfa + i)) * dT * 1.0e6;   /* cm^3 */

    baslikYaz(isim, sicil);
    printf("Deney 6 : Hacimce Genlesme (V0 = %.2f m^3, dT = %.2f C)\n", V0, dT);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++)
        printf("%s : dV = %.2f cm^3\n", *(mal + i), *(sonuc + i));
    ozetYaz(mal, sonuc, "cm^3");
    free(sonuc);
}

void isiIletimiDeneyi(const char **mal, const double *k, const char *isim, const char *sicil){
    double A, d, T1, T2;
    printf("\nIsi iletimi deneyini gerceklestireceksin %s\n", isim);
    okuPozitif("Levhanin alani ne kadardir?(m^2 cinsinden)\n", &A);
    do{
        okuPozitif("Levhanin kalinligi ne kadardir?(m cinsinden)\n", &d);
        if(d == 0) printf("Uyari: Kalinlik sifir olamaz, tekrar girin!\n");
    }while(d == 0);
    okuDouble("Sicak tarafin sicakligi ne kadardir?(C cinsinden)\n", &T1);
    okuDouble("Soguk tarafin sicakligi ne kadardir?(C cinsinden)\n", &T2);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++)
        *(sonuc + i) = *(k + i) * A * (T1 - T2) / d;

    baslikYaz(isim, sicil);
    printf("Deney 7 : Isi Iletimi (A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)\n", A, d, T1, T2);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++)
        printf("%s : P = %.2f W\n", *(mal + i), *(sonuc + i));
    ozetYaz(mal, sonuc, "W");
    if(T1 < T2) printf("Yorum    : T1 < T2 oldugu icin isi akisi ters yonde (negatif P).\n");
    free(sonuc);
}

void isiticiSuresiDeneyi(const char **mal, const double *c, const char *isim, const char *sicil){
    double m, dT, P;
    printf("\nIsitici suresi deneyini gerceklestireceksin %s\n", isim);
    okuPozitif("Cismin kutlesi ne kadardir?(kg cinsinden)\n", &m);
    do{
        okuDouble("Istenen sicaklik artisi ne kadardir?(C cinsinden)\n", &dT);
        if(dT < 0) printf("Uyari: Isitici soguturamaz, dT negatif olamaz!\n");
    }while(dT < 0);
    do{
        okuPozitif("Isiticinin gucu ne kadardir?(W cinsinden)\n", &P);
        if(P == 0) printf("Uyari: Guc sifir olamaz, tekrar girin!\n");
    }while(P == 0);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++)
        *(sonuc + i) = m * *(c + i) * dT / P;

    baslikYaz(isim, sicil);
    printf("Deney 8 : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", m, dT, P);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++){
        int toplam = (int)*(sonuc + i);
        printf("%s : t = %.2f s (%d dk : %d sn)\n", *(mal + i), *(sonuc + i), toplam / 60, toplam % 60);
    }
    ozetYaz(mal, sonuc, "s");
    free(sonuc);
}

void isilDengeDeneyi(const char **mal, const double *c, const char *isim, const char *sicil){
    double m1, T1, m2, T2;
    printf("\nIsil denge (kalorimetre) deneyini gerceklestireceksin %s\n", isim);
    do{
        okuPozitif("Malzeme parcasinin kutlesi m1 ne kadardir?(kg cinsinden)\n", &m1);
        okuPozitif("Suyun kutlesi m2 ne kadardir?(kg cinsinden)\n", &m2);
        if(m1 == 0 && m2 == 0) printf("Uyari: m1 ve m2 ayni anda sifir olamaz, tekrar girin!\n");
    }while(m1 == 0 && m2 == 0);
    okuDouble("Malzemenin sicakligi T1 ne kadardir?(C cinsinden)\n", &T1);
    okuDouble("Suyun sicakligi T2 ne kadardir?(C cinsinden)\n", &T2);

    double *sonuc = (double *)malloc(8 * sizeof(double));
    if(sonuc == NULL){ printf("Uyari: Bellek ayrilamadi!\n"); return; }

    for(int i = 0; i < 8; i++){
        double ci = *(c + i);
        *(sonuc + i) = (m1 * ci * T1 + m2 * C_SU * T2) / (m1 * ci + m2 * C_SU);
    }

    baslikYaz(isim, sicil);
    printf("Deney 9 : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", m1, T1, m2, T2);
    printf("------------------------------------\n");
    for(int i = 0; i < 8; i++){
        printf("%s : T_son = %.2f C", *(mal + i), *(sonuc + i));
        if(T1 > T2) printf("  (malzeme isi verdi, su isi aldi)\n");
        else if(T1 < T2) printf("  (su isi verdi, malzeme isi aldi)\n");
        else printf("  (isi alisverisi olmadi)\n");
    }
    ozetYaz(mal, sonuc, "C");
    free(sonuc);
}

/* ---------- main ---------- */

int main(){
    char isim[50];
    char sicil[20];
    int secim, deneySayisi = 0;

    printf("Muhendisin adi nedir?\n");
    scanf(" %49[^\n]", isim);
    temizle();
    printf("Laboratuvar sicil numaranizi giriniz:\n");
    scanf("%19s", sicil);
    temizle();
    printf("MALZEME LABORATUVARI SIMULASYONUMUZA HOSGELDIN %s\n", isim);

    while(1){
        menu_genel();
        int r = scanf("%d", &secim);
        if(r == EOF) break;
        temizle();
        if(r != 1){
            printf("Uyari: Gecersiz secim, 0-9 arasinda bir sayi girin!\n");
            continue;
        }

        if(secim == 0){
            printf("\nProgramdan cikiliyor.\n");
            printf("Oturum ozeti: Toplam %d deney yapildi.\n", deneySayisi);
            break;
        }

        if(secim >= 1 && secim <= 9){
            if(secim == 1) isiMiktariDeneyi(malzemeler, ozgulIsi, isim, sicil);
            else if(secim == 2) sicaklikDegisimiDeneyi(malzemeler, ozgulIsi, isim, sicil);
            else if(secim == 3) kutleOlcumDeneyi(malzemeler, ozkutle, isim, sicil);
            else if(secim == 4) isiSigasiDeneyi(malzemeler, ozgulIsi, ozkutle, isim, sicil);
            else if(secim == 5) boycaUzamaDeneyi(malzemeler, uzamaKat, isim, sicil);
            else if(secim == 6) hacimceGenlesmeDeneyi(malzemeler, uzamaKat, isim, sicil);
            else if(secim == 7) isiIletimiDeneyi(malzemeler, iletkenlik, isim, sicil);
            else if(secim == 8) isiticiSuresiDeneyi(malzemeler, ozgulIsi, isim, sicil);
            else if(secim == 9) isilDengeDeneyi(malzemeler, ozgulIsi, isim, sicil);
            deneySayisi++;
        }
        else printf("Uyari: Gecersiz secim, 0-9 arasinda bir sayi girin!\n");
    }
    return 0;
}
