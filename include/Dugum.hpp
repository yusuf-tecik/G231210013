/**
 * @file Dugum.hpp
 * @description Agac yapisi icin dugum sinifi
 * @course [Ders Kodu ve Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#ifndef DUGUM_HPP
#define DUGUM_HPP

class Dugum
{
public:
    int veri;
    Dugum *sol;
    Dugum *sag;
    Dugum(int veri);
};

#endif