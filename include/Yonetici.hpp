/**
 * @file Yonetici.hpp
 * @description Dosya okuma ve kuyruk yonetimini saglayan sinif
 * @course [Ders Kodu ve Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#ifndef YONETICI_HPP
#define YONETICI_HPP

#include "Kuyruk.hpp"
#include <string>

class Yonetici
{
public:
    Yonetici(std::string dosyaAdi);
    ~Yonetici();
    void OkuVeOlustur();
    void Listele();
    void Baslat();

private:
    std::string dosyaAdi;
    Kuyruk **kuyruklar; // Kuyruk isaretcilerinin dizisi
    int kuyrukSayisi;   // Toplam olusan kuyruk (altigen) sayisi

    void SatirEkle(std::string satir, Kuyruk *aktifKuyruk);
};

#endif