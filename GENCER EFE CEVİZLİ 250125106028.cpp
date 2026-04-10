#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
#include <windows.h>

using namespace std;

const int MAX_SORU_SAYISI = 1000;

string soruMetni[MAX_SORU_SAYISI];
string secenekA[MAX_SORU_SAYISI];
string secenekB[MAX_SORU_SAYISI];
string secenekC[MAX_SORU_SAYISI];
string secenekD[MAX_SORU_SAYISI];
char dogruSecenek[MAX_SORU_SAYISI];
bool soru_soruldumu[MAX_SORU_SAYISI];

int toplamSoruSayisi = 0;
int sorulanSoruDegeri[MAX_SORU_SAYISI];
char kullaniciCevaplari[MAX_SORU_SAYISI];

void sorulariYukle() {
    ifstream dosya("sorular.txt");
    string satir;
    int i = 0;
    while (getline(dosya, satir)) {
        stringstream satirSay(satir);
        string dogru;
        getline(satirSay, soruMetni[i], ';');
        getline(satirSay, secenekA[i], ';');
        getline(satirSay, secenekB[i], ';');
        getline(satirSay, secenekC[i], ';');
        getline(satirSay, secenekD[i], ';');
        getline(satirSay, dogru, ';');
        dogruSecenek[i] = toupper(dogru[0]);
        i++;
    }
    toplamSoruSayisi = i;
    dosya.close();
}

int rastgele_soru_olustur() {
    int soruNo;
    do {
        soruNo = rand() % toplamSoruSayisi;
    } while (soru_soruldumu[soruNo]);
    soru_soruldumu[soruNo] = true;
    return soruNo;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    srand(time(NULL));
    sorulariYukle();

    char oyun_tekrari; 
    string bossil; 

    do {
        for (int i = 0; i < toplamSoruSayisi; i++)
            soru_soruldumu[i] = false;

        int istenenSoruSayisi; 
        while (true) {
            cout << "Kac soruluk yarisma istiyorsunuz (1-174): ";
            cin >> istenenSoruSayisi;
            
            if (istenenSoruSayisi > 0 && istenenSoruSayisi <= 174) {
                break; 
            } else {
                cout << "Hatalý giriþ! Lütfen 1 ile 174 arasýnda bir sayý giriniz.\n" << endl;
            }
        }

        if (istenenSoruSayisi > toplamSoruSayisi)
            istenenSoruSayisi = toplamSoruSayisi;

        cout << "\n=== BILGI YARISMASI BASLADI ===\n" << endl;

        int dogruSayisi = 0, yanlisSayisi = 0, bosSayisi = 0;

        for (int i = 0; i < istenenSoruSayisi; i++) {
            int soruNo = rastgele_soru_olustur(); 
            sorulanSoruDegeri[i] = soruNo;

            cout << "Soru " << i + 1 << ": " << soruMetni[soruNo] << endl;
            cout << "A) " << secenekA[soruNo] << endl;
            cout << "B) " << secenekB[soruNo] << endl;
            cout << "C) " << secenekC[soruNo] << endl;
            cout << "D) " << secenekD[soruNo] << endl;
            
            cout << "Cevabiniz (A-D, bos icin X): ";
            char cevap;
            cin >> cevap;
            cevap = toupper(cevap);
            kullaniciCevaplari[i] = cevap;

            if (cevap == 'X') bosSayisi++;
            else if (cevap == dogruSecenek[soruNo]) dogruSayisi++;
            else yanlisSayisi++;

            cout << "\nDevam etmek icin ENTER'a basin...";
            getline(cin, bossil); 
            getline(cin, bossil); 
            cout << endl;
        }

        cout << "===============================================================\n";
        cout << "                         SONUC RAPORU                          \n";
        cout << "===============================================================\n";

        for (int i = 0; i < istenenSoruSayisi; i++) {
            int soruNo = sorulanSoruDegeri[i];
            cout << "Soru " << i + 1 << " | Senin cevabin: " << kullaniciCevaplari[i] 
                 << " | Dogru cevap: " << dogruSecenek[soruNo] << endl;
        }

        float net_sonuc = (float)dogruSayisi - (yanlisSayisi / 3.0f);
        if (net_sonuc < 0) net_sonuc = 0.00f;

        float puan_sonuc = (100.0f / (float)istenenSoruSayisi) * net_sonuc;
        if (puan_sonuc < 0) puan_sonuc = 0.00f;

        cout << "\nISTATISTIKLER" << endl;
        cout << "Dogru: " << dogruSayisi << endl;
        cout << "Yanlis: " << yanlisSayisi << endl;
        cout << "Bos   : " << bosSayisi << endl;
        
        int n_sol = (int)net_sonuc;
        int n_sag = (int)((net_sonuc - n_sol) * 100 + 0.5f);
        if (n_sag >= 100) { n_sol++; n_sag -= 100; }
        cout << "Net : " << n_sol << "." << (n_sag < 10 ? "0" : "") << n_sag << endl;

        int p_sol = (int)puan_sonuc;
        int p_sag = (int)((puan_sonuc - p_sol) * 100 + 0.5f);
        if (p_sag >= 100) { p_sol++; p_sag -= 100; }
        cout << "\nPuaniniz: " << p_sol << "." << (p_sag < 10 ? "0" : "") << p_sag << " / 100" << endl;

        cout << "\nTekrar oynamak ister misiniz? (E/H): ";
        cin >> oyun_tekrari;
        oyun_tekrari = toupper(oyun_tekrari);
        
        getline(cin, bossil); 

    } while (oyun_tekrari == 'E');

    cout << "\nYarismamiz bitmistir ödül törenine beklenmektesiniz. Tesekkurler!" << endl;
    return 0;
}
