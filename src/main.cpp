// stb_image in stb_image_write knjiznice sem našel na spletu
// vir: https://github.com/nothings/stb/blob/master/stb_image.h
// vir: https://github.com/nothings/stb/blob/master/stb_image_write.h

// macos ali linux
// g++ -std=c++17 -O2 vaja2.cpp -o vaja2
// ./vaja2

// windows
// v visual studio na windows priporocam spremembo iz debug x64 na release x64,
// drugace prevaja program zelo dolgo
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <math.h>
#include <stdlib.h>
#include <chrono>
#include <iomanip>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

using namespace std;

string pridobiMapoSlik()
{
    if (filesystem::exists("images")) return "images";
    if (filesystem::exists("../images")) return "../images";
    if (filesystem::exists("slike")) return "slike";
    if (filesystem::exists("../slike")) return "../slike";
    return "images";
}

string pridobiMapoIzhod()
{
    if (filesystem::exists("../images") || filesystem::exists("../slike"))
    {
        filesystem::create_directories("../output");
        return "../output";
    }
    filesystem::create_directories("output");
    return "output";
}

string vBinarno(int stevilo, int stBitov)
{
    string rezultat = "";
    for (int i = stBitov - 1; i >= 0; i--)
    {
        int delitelj = pow(2, i);
        if (stevilo >= delitelj)
        {
            rezultat = rezultat + "1";
            stevilo = stevilo - delitelj;
        }
        else
        {
            rezultat = rezultat + "0";
        }
    }
    return rezultat;
}

int vDesetisko(string binarno)
{
    int vrednost = 0;
    for (int i = 0; i < (int)binarno.size(); i++)
    {
        vrednost = vrednost * 2;
        if (binarno[i] == '1')
        {
            vrednost = vrednost + 1;
        }
    }
    return vrednost;
}

string vKomplement(int stevilo, int stBitov)
{
    if (stevilo < 0)
    {
        int dodatek = pow(2, stBitov);
        stevilo = dodatek + stevilo;
    }
    return vBinarno(stevilo, stBitov);
}

int izKomplementa(string binarno)
{
    int vrednost = vDesetisko(binarno);
    if ((int)binarno.size() > 0 && binarno[0] == '1')
    {
        int odstevek = pow(2, (int)binarno.size());
        vrednost = vrednost - odstevek;
    }
    return vrednost;
}

int dolzinaKoeficienta(int vrednost)
{
    for (int stBitov = 1; stBitov <= 13; stBitov++)
    {
        int minVrednost = -pow(2, stBitov - 1);
        int maxVrednost = pow(2, stBitov - 1) - 1;
        if (vrednost >= minVrednost && vrednost <= maxVrednost)
        {
            return stBitov;
        }
    }
    return 13;
}

vector<unsigned char> pretvoriVBajte(string biti)
{
    while (biti.size() % 8 != 0)
    {
        biti = biti + "0";
    }
    vector<unsigned char> bajti;
    for (int i = 0; i < (int)biti.size(); i = i + 8)
    {
        string kos = biti.substr(i, 8);
        int st = vDesetisko(kos);
        bajti.push_back((unsigned char)st);
    }
    return bajti;
}

string pretvoriIzBajtov(vector<unsigned char> bajti)
{
    string biti = "";
    for (int i = 0; i < (int)bajti.size(); i++)
    {
        int st = (int)bajti[i];
        biti.append(vBinarno(st, 8));
    }
    return biti;
}

void pripraviKosinus(double kosinus[8][8])
{
    double pi = 3.14159265358979323846;
    for (int x = 0; x <= 7; x++)
    {
        for (int u = 0; u <= 7; u++)
        {
            kosinus[x][u] = cos(((2 * x + 1) * u * pi) / 16.0);
        }
    }
}

void izvediFDCT(int vhod[8][8], int izhod[8][8], int faktor, double kosinus[8][8])
{
    double koren = 1.0 / sqrt(2.0);
    for (int u = 0; u <= 7; u++)
    {
        for (int v = 0; v <= 7; v++)
        {
            if (15 - (u + v) <= faktor)
            {
                izhod[u][v] = 0;
            }
            else
            {
                double cu = 1.0;
                double cv = 1.0;
                double vsota = 0.0;

                if (u == 0)
                {
                    cu = koren;
                }
                if (v == 0)
                {
                    cv = koren;
                }

                for (int x = 0; x <= 7; x++)
                {
                    for (int y = 0; y <= 7; y++)
                    {
                        vsota = vsota + vhod[x][y] * kosinus[x][u] * kosinus[y][v];
                    }
                }

                double rezultat = 0.25 * cu * cv * vsota;
                izhod[u][v] = (int)round(rezultat);
            }
        }
    }
}

void izvediIDCT(int vhod[8][8], int izhod[8][8], double kosinus[8][8])
{
    double koren = 1.0 / sqrt(2.0);
    for (int x = 0; x <= 7; x++)
    {
        for (int y = 0; y <= 7; y++)
        {
            double vsota = 0.0;
            for (int u = 0; u <= 7; u++)
            {
                for (int v = 0; v <= 7; v++)
                {
                    if (vhod[u][v] != 0)
                    {
                        double cu = 1.0;
                        double cv = 1.0;
                        if (u == 0)
                        {
                            cu = koren;
                        }
                        if (v == 0)
                        {
                            cv = koren;
                        }
                        vsota = vsota + cu * cv * vhod[u][v] * kosinus[x][u] * kosinus[y][v];
                    }
                }
            }
            double rezultat = 0.25 * vsota;
            izhod[x][y] = (int)round(rezultat);
        }
    }
}

vector<int> cikCak(int matrika[8][8])
{
    vector<int> seznam;
    for (int vsota = 0; vsota <= 14; vsota++)
    {
        if (vsota % 2 == 0)
        {
            for (int u = vsota; u >= 0; u--)
            {
                int v = vsota - u;
                if (u < 8 && v < 8)
                {
                    seznam.push_back(matrika[u][v]);
                }
            }
        }
        else
        {
            for (int u = 0; u <= vsota; u++)
            {
                int v = vsota - u;
                if (u < 8 && v < 8)
                {
                    seznam.push_back(matrika[u][v]);
                }
            }
        }
    }
    return seznam;
}

void inverzniCikCak(const vector<int>& seznam, int matrika[8][8])
{
    int indeks = 0;
    for (int vsota = 0; vsota <= 14; vsota++)
    {
        if (vsota % 2 == 0)
        {
            for (int u = vsota; u >= 0; u--)
            {
                int v = vsota - u;
                if (u < 8 && v < 8)
                {
                    matrika[u][v] = seznam[indeks];
                    indeks = indeks + 1;
                }
            }
        }
        else
        {
            for (int u = 0; u <= vsota; u++)
            {
                int v = vsota - u;
                if (u < 8 && v < 8)
                {
                    matrika[u][v] = seznam[indeks];
                    indeks = indeks + 1;
                }
            }
        }
    }
}

string zapisiPraviloA(int tekocaDolzina, int vrednost)
{
    int dolzina = dolzinaKoeficienta(vrednost);
    string zapis = "0";
    zapis = zapis + vBinarno(tekocaDolzina, 6);
    zapis = zapis + vBinarno(dolzina, 4);
    zapis = zapis + vKomplement(vrednost, dolzina);
    return zapis;
}

string zapisiPraviloB(int tekocaDolzina)
{
    string zapis = "0";
    zapis = zapis + vBinarno(tekocaDolzina, 6);
    return zapis;
}

string zapisiPraviloC(int vrednost)
{
    int dolzina = dolzinaKoeficienta(vrednost);
    string zapis = "1";
    zapis = zapis + vBinarno(dolzina, 4);
    zapis = zapis + vKomplement(vrednost, dolzina);
    return zapis;
}

string kodirajBlok(const vector<int>& seznam)
{
    string biti = vKomplement(seznam[0], 12);
    int stevecNicel = 0;

    for (int i = 1; i < 64; i++)
    {
        if (seznam[i] == 0)
        {
            stevecNicel = stevecNicel + 1;
        }
        else
        {
            if (stevecNicel > 0)
            {
                biti = biti + zapisiPraviloA(stevecNicel, seznam[i]);
                stevecNicel = 0;
            }
            else
            {
                biti = biti + zapisiPraviloC(seznam[i]);
            }
        }
    }

    if (stevecNicel > 0)
    {
        biti = biti + zapisiPraviloB(stevecNicel);
    }

    return biti;
}

int preberiAC(const string& biti, int& pozicija)
{
    if (pozicija + 4 > (int)biti.size())
    {
        pozicija = (int)biti.size();
        return 0;
    }
    int dolzina = vDesetisko(biti.substr(pozicija, 4));
    pozicija = pozicija + 4;

    if (dolzina <= 0 || pozicija + dolzina > (int)biti.size())
    {
        pozicija = (int)biti.size();
        return 0;
    }
    int vrednost = izKomplementa(biti.substr(pozicija, dolzina));
    pozicija = pozicija + dolzina;
    return vrednost;
}

vector<int> dekodirajBlok(const string& biti, int& pozicija)
{
    vector<int> seznam;
    if (pozicija + 12 > (int)biti.size())
    {
        for (int i = 0; i < 64; i++)
        {
            seznam.push_back(0);
        }
        return seznam;
    }

    int dc = izKomplementa(biti.substr(pozicija, 12));
    pozicija = pozicija + 12;
    seznam.push_back(dc);

    while ((int)seznam.size() < 64 && pozicija < (int)biti.size())
    {
        char prviBit = biti[pozicija];
        pozicija = pozicija + 1;

        if (prviBit == '0')
        {
            if (pozicija + 6 > (int)biti.size())
            {
                break;
            }
            int tekocaDolzina = vDesetisko(biti.substr(pozicija, 6));
            pozicija = pozicija + 6;

            for (int k = 0; k < tekocaDolzina && (int)seznam.size() < 64; k++)
            {
                seznam.push_back(0);
            }

            if ((int)seznam.size() < 64)
            {
                int ac = preberiAC(biti, pozicija);
                seznam.push_back(ac);
            }
        }
        else
        {
            int ac = preberiAC(biti, pozicija);
            seznam.push_back(ac);
        }
    }

    while ((int)seznam.size() < 64)
    {
        seznam.push_back(0);
    }

    return seznam;
}

string kodirajKanalBloka(const vector<unsigned char>& kanal, int sirina, int visina, int bx, int by, int faktor, double kosinus[8][8])
{
    int vhodBlok[8][8];
    int dctBlok[8][8];

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            int vrstica = by * 8 + x;
            int stolpec = bx * 8 + y;
            int vrednostPiksla = 0;

            if (vrstica < visina && stolpec < sirina)
            {
                vrednostPiksla = (int)kanal[vrstica * sirina + stolpec];
            }

            vhodBlok[x][y] = vrednostPiksla - 128;
        }
    }

    izvediFDCT(vhodBlok, dctBlok, faktor, kosinus);
    vector<int> seznam = cikCak(dctBlok);
    return kodirajBlok(seznam);
}

void dekodirajKanalBloka(const string& biti, int& pozicija, vector<unsigned char>& kanal, int sirina, int visina, int bx, int by, double kosinus[8][8])
{
    vector<int> seznam = dekodirajBlok(biti, pozicija);

    int dctBlok[8][8];
    int izhodBlok[8][8];

    inverzniCikCak(seznam, dctBlok);
    izvediIDCT(dctBlok, izhodBlok, kosinus);

    for (int x = 0; x < 8; x++)
    {
        for (int y = 0; y < 8; y++)
        {
            int vrstica = by * 8 + x;
            int stolpec = bx * 8 + y;

            if (vrstica < visina && stolpec < sirina)
            {
                int vrednost = izhodBlok[x][y] + 128;
                if (vrednost < 0)
                {
                    vrednost = 0;
                }
                if (vrednost > 255)
                {
                    vrednost = 255;
                }
                kanal[vrstica * sirina + stolpec] = (unsigned char)vrednost;
            }
        }
    }
}

vector<unsigned char> kompresija(int sirina, int visina, const vector<unsigned char>& rKanal, const vector<unsigned char>& gKanal, const vector<unsigned char>& bKanal, int faktor)
{
    if (faktor < 0)
    {
        faktor = 0;
    }
    if (faktor > 15)
    {
        faktor = 15;
    }

    double kosinus[8][8];
    pripraviKosinus(kosinus);

    string vsiBiti = vBinarno(sirina, 16) + vBinarno(visina, 16);

    int stBlokovX = (sirina + 7) / 8;
    int stBlokovY = (visina + 7) / 8;

    for (int by = 0; by < stBlokovY; by++)
    {
        for (int bx = 0; bx < stBlokovX; bx++)
        {
            vsiBiti.append(kodirajKanalBloka(rKanal, sirina, visina, bx, by, faktor, kosinus));
            vsiBiti.append(kodirajKanalBloka(gKanal, sirina, visina, bx, by, faktor, kosinus));
            vsiBiti.append(kodirajKanalBloka(bKanal, sirina, visina, bx, by, faktor, kosinus));
        }
    }

    return pretvoriVBajte(vsiBiti);
}

bool dekompresija(const vector<unsigned char>& bajti, int& sirina, int& visina, vector<unsigned char>& rKanal, vector<unsigned char>& gKanal, vector<unsigned char>& bKanal)
{
    if ((int)bajti.size() < 4)
    {
        return false;
    }

    sirina = (int)bajti[0] * 256 + (int)bajti[1];
    visina = (int)bajti[2] * 256 + (int)bajti[3];

    if (sirina <= 0 || visina <= 0)
    {
        return false;
    }

    double kosinus[8][8];
    pripraviKosinus(kosinus);

    string biti = pretvoriIzBajtov(bajti);

    int velikost = sirina * visina;
    rKanal = vector<unsigned char>(velikost, 0);
    gKanal = vector<unsigned char>(velikost, 0);
    bKanal = vector<unsigned char>(velikost, 0);

    int stBlokovX = (sirina + 7) / 8;
    int stBlokovY = (visina + 7) / 8;
    int pozicija = 32;

    for (int by = 0; by < stBlokovY; by++)
    {
        for (int bx = 0; bx < stBlokovX; bx++)
        {
            dekodirajKanalBloka(biti, pozicija, rKanal, sirina, visina, bx, by, kosinus);
            dekodirajKanalBloka(biti, pozicija, gKanal, sirina, visina, bx, by, kosinus);
            dekodirajKanalBloka(biti, pozicija, bKanal, sirina, visina, bx, by, kosinus);
        }
    }

    return true;
}

bool shraniBinarno(string pot, const vector<unsigned char>& bajti)
{
    filesystem::create_directories(pridobiMapoIzhod());
    ofstream datoteka(pot, ios::binary);
    if (!datoteka.is_open())
    {
        return false;
    }
    if ((int)bajti.size() > 0)
    {
        datoteka.write((const char*)&bajti[0], (int)bajti.size());
    }
    datoteka.close();
    return true;
}

vector<unsigned char> preberiBinarno(string pot)
{
    vector<unsigned char> bajti;
    ifstream datoteka(pot, ios::binary | ios::ate);
    if (!datoteka.is_open())
    {
        return bajti;
    }
    int velikost = (int)datoteka.tellg();
    datoteka.seekg(0, ios::beg);
    if (velikost > 0)
    {
        bajti.resize(velikost);
        datoteka.read((char*)&bajti[0], velikost);
    }
    datoteka.close();
    return bajti;
}

string pridobiKoncnico(string pot)
{
    int pika = -1;
    for (int i = (int)pot.size() - 1; i >= 0; i--)
    {
        if (pot[i] == '/' || pot[i] == '\\')
        {
            break;
        }
        if (pot[i] == '.')
        {
            pika = i;
            break;
        }
    }
    if (pika == -1)
    {
        return "";
    }
    string koncnica = pot.substr(pika);
    for (int i = 0; i < (int)koncnica.size(); i++)
    {
        if (koncnica[i] >= 'A' && koncnica[i] <= 'Z')
        {
            koncnica[i] = (char)(koncnica[i] - 'A' + 'a');
        }
    }
    return koncnica;
}

string pridobiOsnovoImena(string ime)
{
    int pika = -1;
    for (int i = (int)ime.size() - 1; i >= 0; i--)
    {
        if (ime[i] == '.')
        {
            pika = i;
            break;
        }
    }
    if (pika == -1)
    {
        return ime;
    }
    return ime.substr(0, pika);
}

bool naloziSliko(string pot, int& sirina, int& visina, vector<unsigned char>& rKanal, vector<unsigned char>& gKanal, vector<unsigned char>& bKanal)
{
    int kanali = 0;
    unsigned char* podatki = stbi_load(pot.c_str(), &sirina, &visina, &kanali, 3);
    if (podatki == NULL)
    {
        return false;
    }

    int velikost = sirina * visina;
    rKanal = vector<unsigned char>(velikost, 0);
    gKanal = vector<unsigned char>(velikost, 0);
    bKanal = vector<unsigned char>(velikost, 0);

    for (int i = 0; i < velikost; i++)
    {
        rKanal[i] = podatki[i * 3 + 0];
        gKanal[i] = podatki[i * 3 + 1];
        bKanal[i] = podatki[i * 3 + 2];
    }

    stbi_image_free(podatki);
    return true;
}

bool shraniSliko(string pot, int sirina, int visina, const vector<unsigned char>& rKanal, const vector<unsigned char>& gKanal, const vector<unsigned char>& bKanal)
{
    filesystem::create_directories(pridobiMapoIzhod());
    string koncnica = pridobiKoncnico(pot);
    int velikost = sirina * visina;
    vector<unsigned char> podatki(velikost * 3, 0);

    for (int i = 0; i < velikost; i++)
    {
        podatki[i * 3 + 0] = rKanal[i];
        podatki[i * 3 + 1] = gKanal[i];
        podatki[i * 3 + 2] = bKanal[i];
    }

    int uspeh = 0;
    if (koncnica == ".png")
    {
        uspeh = stbi_write_png(pot.c_str(), sirina, visina, 3, &podatki[0], sirina * 3);
    }
    else if (koncnica == ".jpg" || koncnica == ".jpeg")
    {
        uspeh = stbi_write_jpg(pot.c_str(), sirina, visina, 3, &podatki[0], 95);
    }
    else
    {
        uspeh = stbi_write_bmp(pot.c_str(), sirina, visina, 3, &podatki[0]);
    }

    return uspeh != 0;
}

vector<string> preberiDatotekeVMapi(string mapa, bool samoBin)
{
    vector<string> seznam;
    if (!filesystem::exists(mapa))
    {
        return seznam;
    }

    for (const auto& vnos : filesystem::directory_iterator(mapa))
    {
        if (vnos.is_regular_file())
        {
            string ime = vnos.path().filename().string();
            string koncnica = pridobiKoncnico(ime);
            if (samoBin)
            {
                if (koncnica == ".bin")
                {
                    seznam.push_back(ime);
                }
            }
            else
            {
                if (koncnica == ".bmp" || koncnica == ".png" || koncnica == ".jpg" || koncnica == ".jpeg")
                {
                    seznam.push_back(ime);
                }
            }
        }
    }

    for (int i = 0; i < (int)seznam.size(); i++)
    {
        for (int j = i + 1; j < (int)seznam.size(); j++)
        {
            if (seznam[j] < seznam[i])
            {
                string zacasno = seznam[i];
                seznam[i] = seznam[j];
                seznam[j] = zacasno;
            }
        }
    }

    return seznam;
}

string izberiIzSeznama(const vector<string>& seznam)
{
    if ((int)seznam.size() == 0)
    {
        return "";
    }

    for (int i = 0; i < (int)seznam.size(); i++)
    {
        cout << i + 1 << " - " << seznam[i] << endl;
    }

    cout << "Izbira datoteke: ";
    int indeks = 0;
    if (!(cin >> indeks))
    {
        return "";
    }
    if (indeks < 1 || indeks > (int)seznam.size())
    {
        return "";
    }

    return seznam[indeks - 1];
}

string poisciOriginalnoKoncnico(string osnovaBin)
{
    string iskanaOsnova = osnovaBin;
    for (int i = (int)osnovaBin.size() - 2; i >= 0; i--)
    {
        if (osnovaBin[i] == '_' && osnovaBin[i + 1] == 'f')
        {
            iskanaOsnova = osnovaBin.substr(0, i);
            break;
        }
    }

    vector<string> slike = preberiDatotekeVMapi("slike", false);
    for (int i = 0; i < (int)slike.size(); i++)
    {
        if (pridobiOsnovoImena(slike[i]) == iskanaOsnova)
        {
            return pridobiKoncnico(slike[i]);
        }
    }

    return ".bmp";
}

bool pozeniPrimer(string imeSlike, string vhodnaPot, string binarnaPot, string izhodnaPot, int faktor)
{
    int sirina = 0;
    int visina = 0;
    vector<unsigned char> rKanal;
    vector<unsigned char> gKanal;
    vector<unsigned char> bKanal;

    if (!naloziSliko(vhodnaPot, sirina, visina, rKanal, gKanal, bKanal))
    {
        cout << "Napaka pri odpiranju slike: " << vhodnaPot << endl;
        return false;
    }

    auto zacetekK = chrono::high_resolution_clock::now();
    vector<unsigned char> stisnjeno = kompresija(sirina, visina, rKanal, gKanal, bKanal, faktor);
    bool shranjenoBin = shraniBinarno(binarnaPot, stisnjeno);
    auto konecK = chrono::high_resolution_clock::now();

    if (!shranjenoBin || (int)stisnjeno.size() == 0)
    {
        cout << "Napaka pri shranjevanju datoteke: " << binarnaPot << endl;
        return false;
    }

    auto zacetekD = chrono::high_resolution_clock::now();
    vector<unsigned char> prebrano = preberiBinarno(binarnaPot);
    int izSirina = 0;
    int izVisina = 0;
    vector<unsigned char> izR;
    vector<unsigned char> izG;
    vector<unsigned char> izB;
    bool uspehDek = dekompresija(prebrano, izSirina, izVisina, izR, izG, izB);
    auto konecD = chrono::high_resolution_clock::now();

    if (!uspehDek || !shraniSliko(izhodnaPot, izSirina, izVisina, izR, izG, izB))
    {
        cout << "Napaka pri dekompresiji slike: " << izhodnaPot << endl;
        return false;
    }

    double casK = chrono::duration<double, milli>(konecK - zacetekK).count();
    double casD = chrono::duration<double, milli>(konecD - zacetekD).count();
    double razmerje = (double)(sirina * visina * 3) / (double)prebrano.size();

    cout << "Slika=" << imeSlike << " (" << sirina << "x" << visina << "), Faktor=" << faktor
    << " Ratio: " << fixed << setprecision(4) << razmerje
    << ",Compress: " << casK << " ms" << ",Decompress: " << casD << " ms" << endl;

    return true;
}

int main()
{
    filesystem::create_directories(pridobiMapoIzhod());

    cout << "1 - Kompresija slike" << endl;
    cout << "2 - Dekompresija slike" << endl;
    cout << "3 - Kompresija in dekompresija slike" << endl;
    cout << "4 - Testiranje 5 slik za porocilo" << endl;
    cout << "Izbira: ";

    int izbira = 0;
    if (!(cin >> izbira))
    {
        return 0;
    }

    if (izbira == 1)
    {
        vector<string> slike = preberiDatotekeVMapi(pridobiMapoSlik(), false);
        string imeSlike = izberiIzSeznama(slike);
        if (imeSlike == "")
        {
            cout << "Napacna izbira slike." << endl;
            return 1;
        }

        int faktor = 0;
        cout << "Faktor stiskanja (0 - 15): ";
        if (!(cin >> faktor))
        {
            cout << "Napacen vnos faktorja." << endl;
            return 1;
        }
        if (faktor < 0)
        {
            faktor = 0;
        }
        if (faktor > 15)
        {
            faktor = 15;
        }

        string vhodnaPot = pridobiMapoSlik() + "/" + imeSlike;
        string osnova = pridobiOsnovoImena(imeSlike);
        string binarnaPot = pridobiMapoIzhod() + "/" + osnova + "_f" + to_string(faktor) + ".bin";

        int sirina = 0;
        int visina = 0;
        vector<unsigned char> rKanal;
        vector<unsigned char> gKanal;
        vector<unsigned char> bKanal;

        if (!naloziSliko(vhodnaPot, sirina, visina, rKanal, gKanal, bKanal))
        {
            cout << "Napaka pri nalaganju slike." << endl;
            return 1;
        }

        auto zacetekK = chrono::high_resolution_clock::now();
        vector<unsigned char> stisnjeno = kompresija(sirina, visina, rKanal, gKanal, bKanal, faktor);
        bool shranjeno = shraniBinarno(binarnaPot, stisnjeno);
        auto konecK = chrono::high_resolution_clock::now();

        if (!shranjeno || (int)stisnjeno.size() == 0)
        {
            cout << "Napaka pri shranjevanju datoteke." << endl;
            return 1;
        }

        double casK = chrono::duration<double, milli>(konecK - zacetekK).count();
        double razmerje = (double)(sirina * visina * 3) / (double)stisnjeno.size();

        cout << "Shranjeno v: " << binarnaPot << endl;
        cout << "Kompresijsko razmerje: " << fixed << setprecision(4) << razmerje << endl;
        cout << "Cas kompresije: " << casK << " ms" << endl;
    }
    else if (izbira == 2)
    {
        vector<string> binarne = preberiDatotekeVMapi(pridobiMapoIzhod(), true);
        string imeBin = izberiIzSeznama(binarne);
        if (imeBin == "")
        {
            cout << "V mapi output ni izbrane .bin datoteke." << endl;
            return 1;
        }

        string binarnaPot = pridobiMapoIzhod() + "/" + imeBin;
        string osnovaBin = pridobiOsnovoImena(imeBin);
        string koncnica = poisciOriginalnoKoncnico(osnovaBin);
        string izhodnaPot = pridobiMapoIzhod() + "/" + osnovaBin + koncnica;

        auto zacetekD = chrono::high_resolution_clock::now();
        vector<unsigned char> prebrano = preberiBinarno(binarnaPot);
        int sirina = 0;
        int visina = 0;
        vector<unsigned char> rKanal;
        vector<unsigned char> gKanal;
        vector<unsigned char> bKanal;

        if (!dekompresija(prebrano, sirina, visina, rKanal, gKanal, bKanal))
        {
            cout << "Napaka pri dekompresiji datoteke." << endl;
            return 1;
        }
        auto konecD = chrono::high_resolution_clock::now();

        if (!shraniSliko(izhodnaPot, sirina, visina, rKanal, gKanal, bKanal))
        {
            cout << "Napaka pri shranjevanju dekompresirane slike." << endl;
            return 1;
        }

        double casD = chrono::duration<double, milli>(konecD - zacetekD).count();
        double razmerje = (double)(sirina * visina * 3) / (double)prebrano.size();

        cout << "Shranjeno v: " << izhodnaPot << endl;
        cout << "Kompresijsko razmerje: " << fixed << setprecision(4) << razmerje << endl;
        cout << "Cas dekompresije: " << casD << " ms" << endl;
    }
    else if (izbira == 3)
    {
        vector<string> slike = preberiDatotekeVMapi(pridobiMapoSlik(), false);
        string imeSlike = izberiIzSeznama(slike);
        if (imeSlike == "")
        {
            cout << "Napacna izbira slike." << endl;
            return 1;
        }

        int faktor = 0;
        cout << "Faktor stiskanja (0 - 15): ";
        if (!(cin >> faktor))
        {
            cout << "Napacen vnos faktorja." << endl;
            return 1;
        }
        if (faktor < 0)
        {
            faktor = 0;
        }
        if (faktor > 15)
        {
            faktor = 15;
        }

        string osnova = pridobiOsnovoImena(imeSlike);
        string koncnica = pridobiKoncnico(imeSlike);
        string vhodnaPot = pridobiMapoSlik() + "/" + imeSlike;
        string binarnaPot = pridobiMapoIzhod() + "/" + osnova + "_f" + to_string(faktor) + ".bin";
        string izhodnaPot = pridobiMapoIzhod() + "/" + osnova + "_f" + to_string(faktor) + koncnica;

        if (!pozeniPrimer(imeSlike, vhodnaPot, binarnaPot, izhodnaPot, faktor))
        {
            return 1;
        }

        cout << "Kompresirana datoteka: " << binarnaPot << endl;
        cout << "Dekompresirana slika: " << izhodnaPot << endl;
    }
    else if (izbira == 4)
    {
        string imena[5] = {"pokrajina.bmp", "sadje.bmp", "mesto.jpg", "zahod.png", "papiga.png"};
        string osnove[5] = {"pokrajina", "sadje", "mesto", "zahod", "papiga"};
        string koncnice[5] = {".bmp", ".bmp", ".jpg", ".png", ".png"};
        int faktorji[3] = {0, 8, 14};

        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                string vhod = pridobiMapoSlik() + "/" + imena[i];
                string bin = pridobiMapoIzhod() + "/" + osnove[i] + "_f" + to_string(faktorji[j]) + ".bin";
                string izhod = pridobiMapoIzhod() + "/" + osnove[i] + "_f" + to_string(faktorji[j]) + koncnice[i];
                if (!pozeniPrimer(imena[i], vhod, bin, izhod, faktorji[j]))
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}
