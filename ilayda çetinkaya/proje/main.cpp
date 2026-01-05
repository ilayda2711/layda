#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// --- NESNE TABANLI MODELLEME ---
class Kitap {
public:
    string ad, yazar, isbn;
    Kitap(string a, string y, string i) : ad(a), yazar(y), isbn(i) {}

    string formatliVeri() {
        return ad + "," + yazar + "," + isbn;
    }
};

// --- YÖNETİM SİSTEMİ ---
class KutuphaneSistemi {
private:
    string dosyaAdi = "kutuphane.txt";

public:
    // 1. KİTAP EKLE
    void kitapEkle() {
        string ad, yazar, isbn;
        cin.ignore();
        cout << "Kitap Adi: "; getline(cin, ad);
        cout << "Yazar: "; getline(cin, yazar);
        cout << "ISBN: "; getline(cin, isbn);

        ofstream dosya(dosyaAdi, ios::app);
        if (dosya.is_open()) {
            Kitap yeni(ad, yazar, isbn);
            dosya << yeni.formatliVeri() << endl;
            dosya.close();
            cout << "\n[Sistem] Kayit basarili.\n";
        }
    }

    // 2. KİTAPLARI LİSTELE
    void kitaplariListele() {
        ifstream dosya(dosyaAdi);
        string satir;
        cout << "\n--- MEVCUT KITAPLAR ---\n";
        if (!dosya.is_open()) { cout << "Veritabani dosyasi bulunamadi.\n"; return; }

        while (getline(dosya, satir)) {
            cout << ">> " << satir << endl;
        }
        dosya.close();
    }

    // 3. KİTAP ARA (Yeni eklendi)
    void kitapAra() {
        string aranan;
        cout << "Aramak istediginiz Kitap Adi veya ISBN girin: ";
        cin.ignore();
        getline(cin, aranan);

        ifstream dosya(dosyaAdi);
        string satir;
        bool bulundu = false;

        while (getline(dosya, satir)) {
            if (satir.find(aranan) != string::npos) {
                cout << "\n[Kayit Bulundu]: " << satir << endl;
                bulundu = true;
            }
        }
        if (!bulundu) cout << "\n[!] Aranan kriterde bir kitap bulunamadi.\n";
        dosya.close();
    }

    // 4. KİTAP SİL
    void kitapSil() {
        string silinecekIsbn;
        cout << "Silmek istediginiz kitabin tam ISBN numarasini girin: ";
        cin >> silinecekIsbn;

        ifstream dosya(dosyaAdi);
        vector<string> geciciListe;
        string satir;
        bool bulundu = false;

        while (getline(dosya, satir)) {
            if (satir.find(silinecekIsbn) == string::npos) {
                geciciListe.push_back(satir);
            } else {
                bulundu = true;
            }
        }
        dosya.close();

        if (bulundu) {
            ofstream yeniDosya(dosyaAdi, ios::trunc);
            for (const string& s : geciciListe) {
                yeniDosya << s << endl;
            }
            yeniDosya.close();
            cout << "\n[Sistem] Kitap silindi.\n";
        } else {
            cout << "\n[Hata] ISBN bulunamadi.\n";
        }
    }
};

// --- ANA MENÜ ---
int main() {
    KutuphaneSistemi sistem;
    int secim;

    while (true) {
        cout << "\n===== KUTUPHANE OTOMASYONU =====";
        cout << "\n1. Kitap Ekle";
        cout << "\n2. Kitaplari Listele";
        cout << "\n3. Kitap Ara";
        cout << "\n4. Kitap Sil";
        cout << "\n5. Cikis";
        cout << "\nSeciminiz: ";
        cin >> secim;

        switch(secim) {
            case 1: sistem.kitapEkle(); break;
            case 2: sistem.kitaplariListele(); break;
            case 3: sistem.kitapAra(); break;
            case 4: sistem.kitapSil(); break;
            case 5: cout << "Hoscakalin!\n"; return 0;
            default: cout << "Gecersiz secim!\n";
        }
    }
    return 0;
}













