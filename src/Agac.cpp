/**
 * @file Agac.cpp
 * @description Ikili Arama Agaci metod govdesi
 * @course [Ders Kodu ve Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#include "Agac.hpp"
#include <cmath>
#include <iostream>

using namespace std;

Agac::Agac()
{
    kok = 0;
}

Agac::~Agac()
{
    Sil(kok);
}

void Agac::Sil(Dugum *&aktif)
{
    if (aktif)
    {
        Sil(aktif->sol);
        Sil(aktif->sag);
        delete aktif;
        aktif = 0;
    }
}

void Agac::Ekle(int veri)
{
    Ekle(kok, veri);
}

void Agac::Ekle(Dugum *&aktif, int veri)
{
    if (!aktif)
    {
        aktif = new Dugum(veri);
    }
    else if (veri <= aktif->veri)
    {
        Ekle(aktif->sol, veri);
    }
    else
    {
        Ekle(aktif->sag, veri);
    }
}

int Agac::Yukseklik()
{
    return Yukseklik(kok);
}

int Agac::Yukseklik(Dugum *aktif)
{
    if (!aktif)
        return 0;

    int solYukseklik = Yukseklik(aktif->sol);
    int sagYukseklik = Yukseklik(aktif->sag);

    if (solYukseklik > sagYukseklik)
        return solYukseklik + 1;
    else
        return sagYukseklik + 1;
}

bool Agac::BosMu()
{
    return kok == 0;
}

int Agac::DugumSayisi()
{
    return DugumSayisi(kok);
}

int Agac::DugumSayisi(Dugum *aktif)
{
    if (!aktif)
        return 0;
    return 1 + DugumSayisi(aktif->sol) + DugumSayisi(aktif->sag);
}

int *Agac::PostorderDizi()
{
    int sayi = DugumSayisi();
    int *dizi = new int[sayi]; // Dinamik dizi olustur
    int index = 0;
    PostorderDizi(kok, dizi, index);
    return dizi;
}

void Agac::PostorderDizi(Dugum *aktif, int *dizi, int &index)
{
    if (aktif)
    {
        PostorderDizi(aktif->sol, dizi, index);
        PostorderDizi(aktif->sag, dizi, index);
        dizi[index++] = aktif->veri; // Veriyi diziye kaydet ve indeksi artir
    }
}