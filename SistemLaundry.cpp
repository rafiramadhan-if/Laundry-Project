#include "SistemLaundry.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <stdexcept>
using namespace std;

namespace {
// getline dipakai untuk semua input agar nama dengan spasi tetap terbaca.
string bacaTeks(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) throw runtime_error("Input berakhir.");
        size_t awal = s.find_first_not_of(" \t\r");
        if (awal != string::npos)
            return s.substr(awal, s.find_last_not_of(" \t\r") - awal + 1);
        cout << "Input tidak boleh kosong.\n";
    }
}

template <typename T>
T bacaAngka(const string& prompt, T minimum, T maksimum) {
    while (true) {
        string s = bacaTeks(prompt);
        istringstream in(s);
        T nilai{};
        if (in >> nilai) {
            in >> ws;
            if (in.eof() && isfinite(static_cast<double>(nilai)) &&
                nilai >= minimum && nilai <= maksimum) return nilai;
        }
        cout << "Masukkan angka antara " << minimum << " dan " << maksimum
             << ". Desimal memakai titik.\n";
    }
}

} // namespace

void SistemLaundry::inputItem(Nota* nota) {
    string jenis = bacaTeks("Jenis pakaian: ");
    int jumlah = bacaAngka<int>("Jumlah item: ", 1, 100000);
    string catatan = bacaTeks("Catatan khusus (isi - jika tidak ada): ");
    nota->items.tambah(jenis, jumlah, catatan);
    cout << "Rincian pakaian ditambahkan ke " << nota->id << ".\n";
}

void SistemLaundry::jalankan() {
    cout << "SISTEM MANAJEMEN LAUNDRY - PROGRES 1\n"
         << "Data hanya tersimpan selama program berjalan.\n"
         << "Tarif dimasukkan manual; katalog BST menyusul di progres 2.\n";
    try {
        while (true) {
            cout << "\n1. Tambah nota cucian\n2. Tambah rincian pakaian\n"
                 << "3. Tampilkan antrean\n0. Keluar\n";
            int menu = bacaAngka<int>("Pilihan: ", 0, 3);
            if (menu == 0) break;
            if (menu == 1) {
                string nama = bacaTeks("Nama pelanggan: ");
                double berat = bacaAngka<double>("Berat cucian (kg): ", 0.01, 10000.0);
                double tarif = bacaAngka<double>("Tarif per kg (Rp): ", 1.0, 1000000.0);
                Nota* nota = antrean.enqueue(nama, berat, tarif);
                cout << "Nota " << nota->id << " masuk ke belakang antrean.\n";
                cout << "Masukkan rincian pertama untuk nota ini.\n";
                inputItem(nota);
            } else if (menu == 2) {
                string id = bacaTeks("ID nota (contoh N001): ");
                Nota* nota = antrean.cariNota(id);
                if (nota == nullptr) cout << "Nota tidak ditemukan.\n";
                else inputItem(nota);
            } else antrean.tampilkan();
        }
    } catch (const runtime_error& e) {
        cout << '\n' << e.what() << '\n';
    }
    cout << "Program selesai.\n";
}
