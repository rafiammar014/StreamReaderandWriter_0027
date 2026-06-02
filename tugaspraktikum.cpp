#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <vector>
#include <stdexcept>
#include <limits>

using namespace std;

// Kelas utama untuk manajemen Toko Elektronik "Gibran Jaya"
class TokoElektronik {
private:
    // Atribut Private: Array berkapasitas 3 untuk etalase (Enkapsulasi)
    array<string, 3> etalase;
    const string namaFile = "gudang.txt";

public:
    // Constructor: Mengisi data awal ke etalase saat objek dibuat
    TokoElektronik() {
        etalase[0] = "Lampu LED Philips";
        etalase[1] = "Kabel HDMI 2 Meter";
        etalase[2] = "Stop Kontak Broco";
    }

    // Method Public: Mengambil produk di etalase dengan Exception Handling
    string ambilProduk(size_t nomorRak) {
        try {
            // Menggunakan .at() agar melempar out_of_range jika index salah
            return etalase.at(nomorRak);
        }
        catch (const out_of_range& e) {
            // Menangkap error bawaan dan melempar (throw) error kustom
            string errorMsg = "Gagal Mengambil Barang : Rak nomor " + to_string(nomorRak) + " kosong atau tidak tersedia!";
            throw errorMsg; 
        }
    }

    // --- FITUR MANAJEMEN GUDANG (CRUD BERBASIS FILE) ---

    // READ: Menampilkan isi gudang
    void bacaGudang() {
        ifstream file(namaFile);
        cout << "\n=== DAFTAR BARANG DI GUDANG ===" << endl;
        if (!file.is_open()) {
            cout << "[-] Data gudang masih kosong atau file belum dibuat." << endl;
            return;
        }

        string baris;
        int nomor = 1;
        bool adaData = false;
        while (getline(file, baris)) {
            cout << nomor << ". " << baris << endl;
            nomor++;
            adaData = true;
        }
        
        if (!adaData) {
            cout << "[-] Gudang kosong." << endl;
        }
        file.close();
    }

    // CREATE: Menambah barang baru ke gudang
    void tambahBarang() {
        ofstream file(namaFile, ios::app); // mode append
        if (!file.is_open()) {
            cout << "[!] Gagal membuka file untuk menulis." << endl;
            return;
        }

        string namaBarang;
        cout << "Masukkan nama barang elektronik baru: ";
        getline(cin, namaBarang);
        
        file << namaBarang << endl;
        file.close();
        cout << "[+] Barang '" << namaBarang << "' berhasil ditambahkan ke gudang." << endl;
    }

    // UPDATE: Mengubah data barang yang sudah ada
    void ubahBarang() {
        vector<string> dataBarang;
        ifstream fileIn(namaFile);
        string baris;
        
        // Baca semua data ke dalam vector
        while (getline(fileIn, baris)) {
            dataBarang.push_back(baris);
        }
        fileIn.close();

        if (dataBarang.empty()) {
            cout << "[!] Tidak ada data untuk diubah." << endl;
            return;
        }

        int indeks;
        cout << "Pilih nomor barang yang ingin diubah (1 - " << dataBarang.size() << "): ";
        cin >> indeks;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (indeks >= 1 && indeks <= dataBarang.size()) {
            cout << "Masukkan nama barang baru (pengganti '" << dataBarang[indeks-1] << "'): ";
            string barangBaru;
            getline(cin, barangBaru);
            
            dataBarang[indeks-1] = barangBaru; // Update data di vector

            // Tulis ulang file dengan data baru
            ofstream fileOut(namaFile, ios::trunc); 
            for (const auto& item : dataBarang) {
                fileOut << item << endl;
            }
            fileOut.close();
            cout << "[~] Barang berhasil diperbarui!" << endl;
        } else {
            cout << "[!] Nomor barang tidak valid." << endl;
        }
    }

    // DELETE: Menghapus data barang
    void hapusBarang() {
        vector<string> dataBarang;
        ifstream fileIn(namaFile);
        string baris;
        
        while (getline(fileIn, baris)) {
            dataBarang.push_back(baris);
        }
        fileIn.close();

        if (dataBarang.empty()) {
            cout << "[!] Tidak ada data untuk dihapus." << endl;
            return;
        }

        int indeks;
        cout << "Pilih nomor barang yang ingin dihapus (1 - " << dataBarang.size() << "): ";
        cin >> indeks;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (indeks >= 1 && indeks <= dataBarang.size()) {
            string barangDihapus = dataBarang[indeks-1];
            dataBarang.erase(dataBarang.begin() + (indeks - 1)); // Hapus dari vector

            // Tulis ulang file
            ofstream fileOut(namaFile, ios::trunc);
            for (const auto& item : dataBarang) {
                fileOut << item << endl;
            }
            fileOut.close();
            cout << "[-] Barang '" << barangDihapus << "' berhasil dihapus!" << endl;
        } else {
            cout << "[!] Nomor barang tidak valid." << endl;
        }
    }

    // SIMULASI ETALASE: Menguji Exception Handling
    void simulasiEtalase() {
        cout << "\n=== SIMULASI PENGAMBILAN BARANG ETALASE ===" << endl;
        
        // Skenario 1: Rak tersedia (indeks 1)
        cout << "Skenario 1: Mengambil barang di rak ke-1..." << endl;
        try {
            string hasil = ambilProduk(1);
            cout << ">> Sukses! Barang yang diambil: " << hasil << endl;
        } catch (const string& errorMessage) {
            cout << ">> Error: " << errorMessage << endl;
        }

        cout << "\nSkenario 2: Mengambil barang di rak ke-5..." << endl;
        // Skenario 2: Rak tidak tersedia (indeks 5)
        try {
            string hasil = ambilProduk(5);
            cout << ">> Sukses! Barang yang diambil: " << hasil << endl;
        } catch (const string& errorMessage) {
            // Error kustom akan ditangkap di sini
            cout << ">> Error: " << errorMessage << endl;
        }
    }
};

// Fungsi Utama untuk Menu CLI Interaktif
int main() {
    TokoElektronik tokoGibran;
    int pilihan;

    do {
        // Otomatis menampilkan isi gudang setiap menu di-load
        tokoGibran.bacaGudang();

        cout << "\n=========================================" << endl;
        cout << "  SISTEM MANAJEMEN TOKO GIBRAN JAYA" << endl;
        cout << "=========================================" << endl;
        cout << "1. Tambah Barang Baru (Create)" << endl;
        cout << "2. Ubah Data Barang (Update)" << endl;
        cout << "3. Hapus Data Barang (Delete)" << endl;
        cout << "4. Jalankan Simulasi Etalase (Test Error)" << endl;
        cout << "0. Keluar" << endl;
        cout << "=========================================" << endl;
        cout << "Masukkan pilihan (0-4): ";
        
        if (!(cin >> pilihan)) {
            cout << "[!] Input tidak valid. Harap masukkan angka." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        
        // Membersihkan buffer input sebelum memanggil getline di dalam fungsi
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        switch (pilihan) {
            case 1:
                tokoGibran.tambahBarang();
                break;
            case 2:
                tokoGibran.ubahBarang();
                break;
            case 3:
                tokoGibran.hapusBarang();
                break;
            case 4:
                tokoGibran.simulasiEtalase();
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan sistem Toko Gibran Jaya!\n" << endl;
                break;
            default:
                cout << "[!] Pilihan tidak ada di menu. Silakan coba lagi." << endl;
        }
        
        if (pilihan != 0) {
            cout << "\nTekan [Enter] untuk kembali ke menu utama...";
            cin.get(); 
            // Membersihkan terminal agar tampilan (CLI) tetap minimalis dan rapi
            // system("cls"); // Hapus komentar ini jika dijalankan di Windows
            // system("clear"); // Hapus komentar ini jika dijalankan di Linux/Mac
        }

    } while (pilihan != 0);

    return 0;
}