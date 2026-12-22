#include "SistemLaundry.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cctype>
#include <ctime>
#include <utility>

namespace {
struct InputBerakhir {};

std::string teks(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string nilai;
        if (!std::getline(std::cin, nilai)) throw InputBerakhir{};
        const auto awal = nilai.find_first_not_of(" \t\r");
        if (awal != std::string::npos) {
            nilai = nilai.substr(awal, nilai.find_last_not_of(" \t\r") - awal + 1);
            if (nilai.size() <= 200) return nilai;
        }
        std::cout << "Isi 1 sampai 200 karakter, bukan hanya spasi.\n";
    }
}

template <typename T>
T angka(const std::string& prompt, T minimum, T maksimum) {
    while (true) {
        std::istringstream in(teks(prompt));
        T nilai{};
        if (in >> nilai) {
            in >> std::ws;
            if (in.eof() && std::isfinite(static_cast<double>(nilai)) &&
                nilai >= minimum && nilai <= maksimum) return nilai;
        }
        std::cout << "Masukkan angka " << minimum << " sampai " << maksimum
                  << ". Gunakan titik untuk desimal.\n";
    }
}

std::string idInput(const std::string& prompt) {
    std::string id = teks(prompt);
    for (char& c : id) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return id;
}

bool idLayananValid(const std::string& id) {
    return id.size() == 4 && id[0] == 'L' &&
           id[1] >= '0' && id[1] <= '9' &&
           id[2] >= '0' && id[2] <= '9' &&
           id[3] >= '0' && id[3] <= '9';
}

double bacaBerat() {
    while (true) {
        double berat = angka<double>("Berat kg (maks. 2 desimal): ", 0.01, 10000.0);
        double bulat = std::round(berat * 100) / 100;
        if (std::abs(bulat - berat) < 1e-8) return bulat;
        std::cout << "Gunakan maksimal dua angka desimal, contoh 2.50.\n";
    }
}

void inputItem(LinkedListItem& items, std::size_t urutan = 0) {
    const std::string jenis = teks("Jenis pakaian: ");
    int jumlah = angka<int>("Jumlah helai: ", 1, 100000);
    const std::string catatan = teks("Catatan (- jika tidak ada): ");
    if (urutan == 0) items.tambah(jenis, jumlah, catatan);
    else items.ubah(urutan, jenis, jumlah, catatan);
}

std::string waktuSekarang() {
    const std::time_t sekarang = std::time(nullptr);
    const std::tm* lokal = std::localtime(&sekarang);
    if (!lokal) return "Waktu tidak tersedia";
    std::ostringstream out;
    out << std::put_time(lokal, "%Y-%m-%d %H:%M:%S");
    return out.str(); // Mengikuti waktu lokal komputer pengguna.
}
} // namespace

SistemLaundry::SistemLaundry() {
    // Contoh tarif untuk simulasi. Dapat diubah melalui menu layanan.
    katalog.tambah({"L002", "Express", 12000, 24});
    katalog.tambah({"L001", "Reguler", 7000, 72});
    katalog.tambah({"L003", "Kilat", 18000, 6});
}

void SistemLaundry::menuLayanan() {
    while (true) {
        std::cout << "\n=== KATALOG LAYANAN (BST) ===\n"
                  << "1. Daftar layanan\n2. Tambah layanan\n3. Cari layanan\n"
                  << "4. Ubah layanan\n5. Hapus layanan\n0. Kembali\n";
        int menu = angka<int>("Pilihan: ", 0, 5);
        if (menu == 0) return;
        if (menu == 1) { katalog.tampilkan(std::cout); continue; }
        const auto id = idInput("ID layanan Lxxx (0 untuk batal): ");
        if (id == "0") continue;
        if (!idLayananValid(id)) {
            std::cout << "Format ID harus L diikuti 3 angka, contoh L004.\n";
            continue;
        }
        const Layanan* ada = katalog.cari(id);
        if (menu == 2 && ada) { std::cout << "ID sudah digunakan.\n"; continue; }
        if (menu != 2 && !ada) { std::cout << "Layanan tidak ditemukan.\n"; continue; }
        if (menu == 3) {
            std::cout << ada->id << " | " << ada->nama << " | Rp " << ada->hargaPerKg
                      << "/kg | " << ada->estimasiJam << " jam\n";
        } else if (menu == 5) {
            katalog.hapus(id);
            std::cout << "Layanan dihapus. Data pada nota lama tetap tersimpan.\n";
        } else {
            Layanan data;
            data.id = id;
            data.nama = teks("Nama layanan: ");
            data.hargaPerKg = angka<long long>("Tarif Rp/kg (bulat): ", 1LL, 1000000LL);
            data.estimasiJam = angka<int>("Estimasi pengerjaan (jam): ", 1, 8760);
            if (menu == 2) katalog.tambah(data);
            else katalog.ubah(data);
            std::cout << "Layanan tersimpan. Perubahan berlaku untuk nota baru.\n";
        }
    }
}

void SistemLaundry::terimaCucian() {
    if (katalog.kosong()) {
        std::cout << "Tambahkan layanan sebelum menerima cucian.\n";
        return;
    }
    katalog.tampilkan(std::cout);
    auto idLayanan = idInput("Pilih ID layanan (0 untuk batal): ");
    if (idLayanan == "0") return;
    const Layanan* pilihan = katalog.cari(idLayanan);
    if (!pilihan) { std::cout << "Layanan tidak ditemukan.\n"; return; }
    std::string nama = teks("Nama pelanggan: ");
    double berat = bacaBerat();
    std::ostringstream id;
    id << 'N' << std::setfill('0') << std::setw(3) << nomorBerikutnya;
    auto nota = std::make_unique<Nota>(id.str(), nama, berat, *pilihan);
    int banyak = angka<int>("Jumlah jenis/rincian pakaian: ", 1, 1000);
    for (int i = 0; i < banyak; ++i) {
        std::cout << "Rincian ke-" << i + 1 << '\n';
        inputItem(nota->items);
    }
    // Input selesai sebelum enqueue: EOF tidak meninggalkan nota setengah jadi.
    Nota* tersimpan = nota.get();
    antrean.enqueue(std::move(nota));
    ++nomorBerikutnya;
    std::cout << "Nota masuk ke belakang antrean.\n";
    tersimpan->tampilkan(std::cout);
}

void SistemLaundry::kelolaItem() {
    auto id = idInput("ID nota mengantre (0 untuk batal): ");
    if (id == "0") return;
    Nota* nota = antrean.cari(id);
    if (!nota) { std::cout << "Nota tidak ada dalam antrean.\n"; return; }
    nota->items.tampilkan(std::cout);
    std::cout << "1. Tambah rincian\n2. Ubah rincian\n3. Hapus rincian\n0. Batal\n";
    int menu = angka<int>("Pilihan: ", 0, 3);
    if (menu == 0) return;
    if (menu == 1) {
        if (nota->items.ukuran() >= 1000) {
            std::cout << "Maksimal 1000 rincian per nota.\n";
            return;
        }
        inputItem(nota->items);
    } else {
        if (menu == 3 && nota->items.ukuran() == 1) {
            std::cout << "Nota harus memiliki minimal satu rincian.\n";
            return;
        }
        const auto nomor = angka<int>("Nomor rincian: ", 1, static_cast<int>(nota->items.ukuran()));
        if (menu == 2) inputItem(nota->items, static_cast<std::size_t>(nomor));
        else nota->items.hapus(static_cast<std::size_t>(nomor));
    }
    std::cout << "Rincian diperbarui. Tarif tetap berdasarkan berat, bukan jumlah helai.\n";
}

void SistemLaundry::mulaiProses() {
    if (sedangDicuci) {
        std::cout << "Selesaikan " << sedangDicuci->id << " terlebih dahulu.\n";
        return;
    }
    sedangDicuci = antrean.dequeue();
    if (!sedangDicuci) { std::cout << "Antrean masih kosong.\n"; return; }
    sedangDicuci->status = StatusNota::Dicuci;
    std::cout << "Mulai mencuci nota terdepan: " << sedangDicuci->id << '\n';
}

void SistemLaundry::selesaikan() {
    if (!sedangDicuci) { std::cout << "Tidak ada cucian yang sedang diproses.\n"; return; }
    const std::string waktu = waktuSekarang();
    Nota* selesai = sedangDicuci.get();
    rak.push(std::move(sedangDicuci));
    selesai->status = StatusNota::SiapDiambil;
    selesai->waktuSelesai = waktu;
    std::cout << selesai->id << " selesai dan masuk ke TOP rak.\n";
}

void SistemLaundry::ambilCucian() {
    auto id = idInput("ID nota yang diambil (0 untuk batal): ");
    if (id == "0") return;
    if (!rak.cari(id)) { std::cout << "Nota tidak ditemukan di rak siap ambil.\n"; return; }
    std::size_t dipindah = 0;
    auto nota = rak.ambil(id, dipindah);
    nota->status = StatusNota::Diambil;
    std::cout << "Cucian diserahkan. " << dipindah
              << " nota dipindah sementara lalu dikembalikan ke rak.\n";
    nota->tampilkan(std::cout);
    riwayat.enqueue(std::move(nota));
}

void SistemLaundry::cariNota() const {
    auto id = idInput("ID nota (0 untuk batal): ");
    if (id == "0") return;
    const Nota* nota = antrean.cari(id);
    if (!nota && sedangDicuci && sedangDicuci->id == id) nota = sedangDicuci.get();
    if (!nota) nota = rak.cari(id);
    if (!nota) nota = riwayat.cari(id);
    if (!nota) std::cout << "Nota tidak ditemukan.\n";
    else nota->tampilkan(std::cout);
}

void SistemLaundry::jalankan() {
    std::cout << "=== SISTEM MANAJEMEN LAUNDRY ===\n"
              << "Queue + Linked List + BST + Stack\n"
              << "Tarif awal adalah contoh. Data sesi hilang setelah program ditutup.\n"
              << "Semua layanan mengikuti FIFO. Estimasi dihitung sejak mulai dikerjakan.\n";
    try {
        while (true) {
            std::cout << "\nMengantre: " << antrean.ukuran()
                      << " | Dicuci: " << (sedangDicuci ? 1 : 0)
                      << " | Siap ambil: " << rak.ukuran()
                      << " | Sudah diambil: " << riwayat.ukuran() << '\n'
                      << "1. Kelola layanan (BST)\n"
                      << "2. Terima cucian baru\n"
                      << "3. Kelola rincian nota mengantre\n"
                      << "4. Tampilkan antrean\n"
                      << "5. Mulai cuci\n"
                      << "6. Lihat cucian dalam proses\n"
                      << "7. Selesaikan cucian dan simpan di rak\n"
                      << "8. Tampilkan rak dari atas\n"
                      << "9. Ambil cucian pelanggan\n"
                      << "10. Cari nota semua status\n"
                      << "11. Riwayat pengambilan sesi\n"
                      << "0. Keluar\n";
            const int menu = angka<int>("Pilihan: ", 0, 11);
            if (menu == 0) break;
            switch (menu) {
                case 1: menuLayanan(); break;
                case 2: terimaCucian(); break;
                case 3: kelolaItem(); break;
                case 4: antrean.tampilkan(std::cout); break;
                case 5: mulaiProses(); break;
                case 6:
                    if (sedangDicuci) sedangDicuci->tampilkan(std::cout);
                    else std::cout << "Tidak ada cucian dalam proses.\n";
                    break;
                case 7: selesaikan(); break;
                case 8: rak.tampilkan(std::cout); break;
                case 9: ambilCucian(); break;
                case 10: cariNota(); break;
                case 11: riwayat.tampilkan(std::cout); break;
            }
        }
    } catch (const InputBerakhir&) {
        std::cout << "\nInput berakhir.\n";
    }
    std::cout << "Program selesai. Seluruh data sesi dibebaskan.\n";
}
