/**
 * @file Yonetici.cpp
 * @description Yonetici sinifi metod govdesi
 * @course [Ders Kodu ve Adi]
 * @assignment 2. Odev
 * @date [Tarih]
 * @author [Adin Soyadin]
 */
#include "Yonetici.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>

using namespace std;

Yonetici::Yonetici(string dosyaAdi)
{
    this->dosyaAdi = dosyaAdi;
    this->kuyruklar = 0;
    this->kuyrukSayisi = 0;
}

Yonetici::~Yonetici()
{
    if (kuyruklar)
    {
        for (int i = 0; i < kuyrukSayisi; i++)
        {
            if (kuyruklar[i])
                delete kuyruklar[i];
        }
        delete[] kuyruklar;
    }
}

void Yonetici::OkuVeOlustur()
{
    ifstream dosya(dosyaAdi.c_str());
    string satir;
    int satirSayisi = 0;

    // 1. Asama: Dosyada kac satir oldugunu bulalim
    if (dosya.is_open())
    {
        while (getline(dosya, satir))
        {
            if (!satir.empty())
                satirSayisi++;
        }
        dosya.clear();
        dosya.seekg(0);
    }
    else
    {
        cout << "Dosya acilamadi!" << endl;
        return;
    }

    kuyrukSayisi = (satirSayisi + 5) / 6;

    kuyruklar = new Kuyruk *[kuyrukSayisi];
    for (int i = 0; i < kuyrukSayisi; i++)
    {
        kuyruklar[i] = new Kuyruk();
    }

    // 2. Asama: Verileri yerlestirme
    int anlikKuyrukIndex = 0;
    int anlikKuyrukDoluluk = 0;

    while (getline(dosya, satir))
    {
        if (satir.empty())
            continue;

        if (anlikKuyrukDoluluk == 6)
        {
            anlikKuyrukIndex++;
            anlikKuyrukDoluluk = 0;
        }

        SatirEkle(satir, kuyruklar[anlikKuyrukIndex]);
        anlikKuyrukDoluluk++;
    }

    dosya.close();

    cout << "Dosya okundu. Toplam " << kuyrukSayisi << " adet altigen (kuyruk) olusturuldu." << endl;
}

void Yonetici::SatirEkle(string satir, Kuyruk *aktifKuyruk)
{
    stringstream ss(satir);
    int sayi;
    Agac *yeniAgac = new Agac();

    while (ss >> sayi)
    {
        yeniAgac->Ekle(sayi);
    }

    aktifKuyruk->Ekle(yeniAgac);
}

void Yonetici::Listele()
{
    int sayac = 0;

    while (sayac < kuyrukSayisi)
    {

        // 1. SATIR: Ust Kenarlar
        cout << endl;
        for (int i = 0; i < 6; i++)
        {
            if (sayac + i < kuyrukSayisi)
            {
                cout << "   __     "; // Sabit bosluk
            }
        }
        cout << endl;

        // 2. SATIR: Sayilarin oldugu orta kisim
        for (int i = 0; i < 6; i++)
        {
            if (sayac + i < kuyrukSayisi)
            {
                int sayi = kuyruklar[sayac + i]->OrtadakiSayi();
                cout << "  /" << sayi << "\\    ";
                // Sayi tek basamakliysa fazladan bir bosluk koy ki sekil kaymasin
                if (sayi < 10)
                    cout << " ";
            }
        }
        cout << endl;

        // 3. SATIR: Alt Kenarlar
        for (int i = 0; i < 6; i++)
        {
            if (sayac + i < kuyrukSayisi)
            {
                cout << "  \\__/    ";
            }
        }
        cout << endl
             << endl;

        sayac += 6;
    }
}

void Yonetici::Baslat()
{
    int turSayisi;
    cout << "Kac tur calissin: ";
    cin >> turSayisi;

    // Once baslangic durumunu gosterelim
    // system("CLS"); // Windows icin ekrani temizler (Linux/Mac ise system("clear"))
    // Listele();
    // cout << "Baslamak icin bir tusa basin (Enter)...";
    // cin.ignore(); cin.get();

    for (int tur = 1; tur <= turSayisi; tur++)
    {

        // Gecici olarak silinecek agaclardan cikan sayilari tutacak diziler
        // Her kuyruk icin bir pointer tutalim
        int **silinenSayilar = new int *[kuyrukSayisi];
        int *silinenBoyutlar = new int[kuyrukSayisi];

        // 1. ASAMA: Her kuyruktan ilgili agaci cikar ve sayilarini al
        for (int i = 0; i < kuyrukSayisi; i++)
        {
            Agac *silinenAgac = 0;

            if (tur % 2 != 0)
            {
                // Tek tur: Normal cikar
                silinenAgac = kuyruklar[i]->Cikar();
            }
            else
            {
                // Cift tur: Oncelikli cikar
                silinenAgac = kuyruklar[i]->OncelikliCikar();
            }

            if (silinenAgac)
            {
                // Agacin dugum sayisini ve postorder dizisini al
                silinenBoyutlar[i] = silinenAgac->DugumSayisi();
                silinenSayilar[i] = silinenAgac->PostorderDizi();

                // Agacin isi bitti, hafizadan silelim
                delete silinenAgac;
            }
            else
            {
                // Kuyruk bossa null isaretle
                silinenSayilar[i] = 0;
                silinenBoyutlar[i] = 0;
            }
        }

        // 2. ASAMA: Sayilari bir sonraki kuyruga dagit
        // i. kuyruktan cikanlar -> (i+1). kuyruga gider
        // Son kuyruktan cikan -> 0. kuyruga gider (Dairesel)
        for (int i = 0; i < kuyrukSayisi; i++)
        {
            if (silinenSayilar[i] != 0)
            {
                int hedefIndex = (i + 1) % kuyrukSayisi;
                kuyruklar[hedefIndex]->Dagit(silinenSayilar[i], silinenBoyutlar[i]);

                // Isimiz bitince sayi dizisini de temizleyelim
                delete[] silinenSayilar[i];
            }
        }

        // Temizlik
        delete[] silinenSayilar;
        delete[] silinenBoyutlar;

        // Ekrani guncelle
        system("CLS");
        cout << "Tur: " << tur << endl;
        Listele();
    }

    // Dongu bitince son durumu goster
    cout << "--- SON DURUM ---" << endl;
    Listele();
}