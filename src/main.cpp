/**
 * @file main.cpp
 * @description Programin giris noktasi
 * @course [Dersin Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#include <iostream>
#include "Yonetici.hpp"

using namespace std;

int main()
{
    Yonetici yonetici("Data.txt");
    yonetici.OkuVeOlustur();

    // Artik direkt baslatiyoruz, Listele() metodunu Baslat() kendi icinde cagiracak
    yonetici.Baslat();

    return 0;
}