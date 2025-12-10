/**
 * @file Kuyruk.hpp
 * @description Agaclari tutan kuyruk sinifi tanimi
 * @course [Ders Kodu ve Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#ifndef KUYRUK_HPP
#define KUYRUK_HPP

#include "Agac.hpp"

class Kuyruk
{
public:
    Kuyruk();
    ~Kuyruk();
    void Ekle(Agac *veri);
    Agac *Cikar();          // Normal siradan cikar
    Agac *OncelikliCikar(); // Yuksekligi en fazla olani cikar
    Agac *Tepe();           // Siradakini silmeden goster
    Agac *OncelikliTepe();  // En yuksegi silmeden goster
    bool BosMu();
    bool DoluMu();
    int ElemanSayisi();
    int OrtadakiSayi();
    void Dagit(int *dizi, int boyut);

private:
    Agac *veriler[6]; // Sabit 6 elemanli dizi
    int on;           // Kuyrugun basi
    int arka;         // Kuyrugun sonu
    int sayi;         // Anlik eleman sayisi
};

#endif