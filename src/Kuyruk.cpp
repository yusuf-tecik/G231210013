/**
 * @file Kuyruk.cpp
 * @description Kuyruk sinifi metod govdesi
 * @course [Ders Kodu ve Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#include "Kuyruk.hpp"
#include <iostream>

using namespace std;

Kuyruk::Kuyruk()
{
    on = 0;
    arka = -1;
    sayi = 0;
}

Kuyruk::~Kuyruk()
{
    // Kuyruk silinirken icindeki agaclari da temizleyelim
    for (int i = 0; i < sayi; i++)
    {
        delete veriler[(on + i) % 6];
    }
}

bool Kuyruk::BosMu()
{
    return sayi == 0;
}

bool Kuyruk::DoluMu()
{
    return sayi >= 6;
}

int Kuyruk::ElemanSayisi()
{
    return sayi;
}

void Kuyruk::Ekle(Agac *veri)
{
    if (DoluMu())
        return;

    arka = (arka + 1) % 6;
    veriler[arka] = veri;
    sayi++;
}

Agac *Kuyruk::Cikar()
{
    if (BosMu())
        return 0;

    Agac *veri = veriler[on];
    on = (on + 1) % 6;
    sayi--;
    return veri;
}

Agac *Kuyruk::Tepe()
{
    if (BosMu())
        return 0;
    return veriler[on];
}

// Odevdeki "Oncelik yuksekligi fazla olandir" kuralina gore [cite: 14]
Agac *Kuyruk::OncelikliTepe()
{
    if (BosMu())
        return 0;

    Agac *enYuksekAgac = veriler[on];
    int maxYukseklik = enYuksekAgac->Yukseklik();

    // Kuyruktaki tum elemanlari gez
    for (int i = 1; i < sayi; i++)
    {
        int index = (on + i) % 6;
        if (veriler[index]->Yukseklik() > maxYukseklik)
        {
            maxYukseklik = veriler[index]->Yukseklik();
            enYuksekAgac = veriler[index];
        }
    }
    return enYuksekAgac;
}

Agac *Kuyruk::OncelikliCikar()
{
    if (BosMu())
        return 0;

    // Once en yuksek agacin indeksini bulalim
    int maxIndex = on;
    int maxYukseklik = veriler[on]->Yukseklik();
    int goreceliIndex = 0; // on'den kac adim sonrasi

    for (int i = 1; i < sayi; i++)
    {
        int index = (on + i) % 6;
        if (veriler[index]->Yukseklik() > maxYukseklik)
        {
            maxYukseklik = veriler[index]->Yukseklik();
            maxIndex = index;
            goreceliIndex = i;
        }
    }

    Agac *silinecek = veriler[maxIndex];

    // Aradaki elemani cikardigimiz icin boslugu kapatmamiz lazim
    // Buldugumuz yerden arkaya kadar olanlari bir sola kaydir
    for (int i = goreceliIndex; i < sayi - 1; i++)
    {
        int mevcut = (on + i) % 6;
        int sonraki = (on + i + 1) % 6;
        veriler[mevcut] = veriler[sonraki];
    }

    sayi--;
    // Arka isaretciyi bir geri al (dairesel modda)
    arka = (arka - 1 + 6) % 6;

    return silinecek;
}

int Kuyruk::OrtadakiSayi()
{
    if (BosMu())
        return 0;

    Agac *siradaki = Tepe();
    Agac *oncelikli = OncelikliTepe();

    // Eger agaclar bossa hata almamak icin kontrol
    if (siradaki == 0 || oncelikli == 0 || siradaki->kok == 0 || oncelikli->kok == 0)
        return 0;

    // Odevdeki formul: Siradaki Kok / Oncelikli Kok
    return siradaki->kok->veri / oncelikli->kok->veri;
}

void Kuyruk::Dagit(int *dizi, int boyut)
{
    if (BosMu())
        return; // Eger kuyruk bossa yapacak bir sey yok

    int aktifAgacIndex = 0; // Hangi agaca ekleyecegimizi takip eder

    for (int i = 0; i < boyut; i++)
    {
        // Siradaki agaci bul: (on + o anki sira) % 6 formulu ile
        // Ancak dairesel donus icin % sayi kullaniyoruz (mevcut elemanlar arasinda don)
        int index = (on + aktifAgacIndex) % 6;

        veriler[index]->Ekle(dizi[i]);

        // Bir sonraki agaca gec, eger son agaca geldiysek basa don (moduler aritmetik)
        aktifAgacIndex = (aktifAgacIndex + 1) % sayi;
    }
}