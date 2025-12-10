/**
 * @file Agac.hpp
 * @description Ikili Arama Agaci sinif tanimi
 * @course [Ders Kodu ve Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#ifndef AGAC_HPP
#define AGAC_HPP

#include "Dugum.hpp"

class Agac
{
public:
    Dugum *kok;
    Agac();
    ~Agac();
    void Ekle(int veri);
    int Yukseklik();
    bool BosMu();
    int DugumSayisi();    // Agacta kac dugum var?
    int *PostorderDizi(); // Dugumleri dizi olarak dondur

private:
    void Ekle(Dugum *&aktif, int veri);
    int Yukseklik(Dugum *aktif);
    void Sil(Dugum *&aktif);
    int DugumSayisi(Dugum *aktif);
    void PostorderDizi(Dugum *aktif, int *dizi, int &index);
};

#endif