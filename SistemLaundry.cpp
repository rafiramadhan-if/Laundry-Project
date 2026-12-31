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

std::string textInput(const std::string& prompt) {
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
T numberInput(const std::string& prompt, T minimum, T maksimum) {
    while (true) {
        std::istringstream in(textInput(prompt));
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
    std::string id = textInput(prompt);
    for (char& c : id) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return id;
}

bool idLayananValid(const std::string& id) {
    return id.size() == 4 && id[0] == 'L' &&
           id[1] >= '0' && id[1] <= '9' &&
           id[2] >= '0' && id[2] <= '9' &&
           id[3] >= '0' && id[3] <= '9';
}

double readWeight() {
    while (true) {
        double weight = numberInput<double>("Berat kg (maks. 2 desimal): ", 0.01, 10000.0);
        double rounded = std::round(weight * 100) / 100;
        if (std::abs(rounded - weight) < 1e-8) return rounded;
        std::cout << "Gunakan maksimal dua angka desimal, contoh 2.50.\n";
    }
}

void inputItem(LinkedListItem& items, std::size_t index = 0) {
    const std::string type = textInput("Jenis pakaian: ");
    int quantity = numberInput<int>("Jumlah helai: ", 1, 100000);
    const std::string notes = textInput("Catatan (- jika tidak ada): ");
    if (index == 0) items.add(type, quantity, notes);
    else items.update(index, type, quantity, notes);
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
    catalog.add({"L002", "Express", 12000, 24});
    catalog.add({"L001", "Reguler", 7000, 72});
    catalog.add({"L003", "Kilat", 18000, 6});
}

void SistemLaundry::manageServices() {
    while (true) {
        std::cout << "\n=== KATALOG LAYANAN (BST) ===\n"
                  << "1. Daftar layanan\n2. Tambah layanan\n3. Cari layanan\n"
                  << "4. Ubah layanan\n5. Hapus layanan\n0. Kembali\n";
        int choice = numberInput<int>("Pilihan: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) { catalog.display(std::cout); continue; }
        const auto id = idInput("ID layanan Lxxx (0 untuk batal): ");
        if (id == "0") continue;
        if (!idLayananValid(id)) {
            std::cout << "Format ID harus L diikuti 3 angka, contoh L004.\n";
            continue;
        }
        const BSTLayananData* existing = catalog.find(id);
        if (choice == 2 && existing) { std::cout << "ID sudah digunakan.\n"; continue; }
        if (choice != 2 && !existing) { std::cout << "Layanan tidak ditemukan.\n"; continue; }
        if (choice == 3) {
            std::cout << existing->id << " | " << existing->name << " | Rp " << existing->pricePerKg
                      << "/kg | " << existing->estimatedHours << " jam\n";
        } else if (choice == 5) {
            catalog.remove(id);
            std::cout << "Layanan dihapus. Data pada nota lama tetap tersimpan.\n";
        } else {
            BSTLayananData data;
            data.id = id;
            data.name = textInput("Nama layanan: ");
            data.pricePerKg = numberInput<long long>("Tarif Rp/kg (bulat): ", 1LL, 1000000LL);
            data.estimatedHours = numberInput<int>("Estimasi pengerjaan (jam): ", 1, 8760);
            if (choice == 2) catalog.add(data);
            else catalog.update(data);
            std::cout << "Layanan tersimpan. Perubahan berlaku untuk nota baru.\n";
        }
    }
}

void SistemLaundry::receiveLaundry() {
    if (catalog.isEmpty()) {
        std::cout << "Tambahkan layanan sebelum menerima cucian.\n";
        return;
    }
    catalog.display(std::cout);
    auto serviceId = idInput("Pilih ID layanan (0 untuk batal): ");
    if (serviceId == "0") return;
    const BSTLayananData* selectedService = catalog.find(serviceId);
    if (!selectedService) { std::cout << "Layanan tidak ditemukan.\n"; return; }
    std::string customerName = textInput("Nama pelanggan: ");
    double weight = readWeight();
    std::ostringstream id;
    id << 'N' << std::setfill('0') << std::setw(3) << nextNumber;
    auto receipt = std::make_unique<QueueNotaData>(id.str(), customerName, weight, *selectedService);
    int itemCount = numberInput<int>("Jumlah jenis/rincian pakaian: ", 1, 1000);
    for (int i = 0; i < itemCount; ++i) {
        std::cout << "Rincian ke-" << i + 1 << '\n';
        inputItem(receipt->items);
    }
    // Input selesai sebelum enqueue: EOF tidak meninggalkan nota setengah jadi.
    QueueNotaData* storedReceipt = receipt.get();
    queue.enqueue(std::move(receipt));
    ++nextNumber;
    std::cout << "Nota masuk ke belakang antrean.\n";
    storedReceipt->display(std::cout);
}

void SistemLaundry::manageItems() {
    auto id = idInput("ID nota mengantre (0 untuk batal): ");
    if (id == "0") return;
    QueueNotaData* nota = queue.find(id);
    if (!nota) { std::cout << "Nota tidak ada dalam antrean.\n"; return; }
    nota->items.display(std::cout);
    std::cout << "1. Tambah rincian\n2. Ubah rincian\n3. Hapus rincian\n0. Batal\n";
    int choice = numberInput<int>("Pilihan: ", 0, 3);
    if (choice == 0) return;
    if (choice == 1) {
        if (nota->items.size() >= 1000) {
            std::cout << "Maksimal 1000 rincian per nota.\n";
            return;
        }
        inputItem(nota->items);
    } else {
        if (choice == 3 && nota->items.size() == 1) {
            std::cout << "Nota harus memiliki minimal satu rincian.\n";
            return;
        }
        const auto itemNumber = numberInput<int>("Nomor rincian: ", 1, static_cast<int>(nota->items.size()));
        if (choice == 2) inputItem(nota->items, static_cast<std::size_t>(itemNumber));
        else nota->items.remove(static_cast<std::size_t>(itemNumber));
    }
    std::cout << "Rincian diperbarui. Tarif tetap berdasarkan berat, bukan jumlah helai.\n";
}

void SistemLaundry::startProcessing() {
    if (currentReceipt) {
        std::cout << "Selesaikan " << currentReceipt->id << " terlebih dahulu.\n";
        return;
    }
    currentReceipt = queue.dequeue();
    if (!currentReceipt) { std::cout << "Antrean masih kosong.\n"; return; }
    currentReceipt->status = QueueNotaStatus::Washing;
    std::cout << "Mulai mencuci nota terdepan: " << currentReceipt->id << '\n';
}

void SistemLaundry::completeProcessing() {
    if (!currentReceipt) { std::cout << "Tidak ada cucian yang sedang diproses.\n"; return; }
    const std::string waktu = waktuSekarang();
    QueueNotaData* selesai = currentReceipt.get();
    rack.push(std::move(currentReceipt));
    selesai->status = QueueNotaStatus::ReadyForPickup;
    selesai->completionTime = waktu;
    std::cout << selesai->id << " selesai dan masuk ke TOP rak.\n";
}

void SistemLaundry::pickupLaundry() {
    auto id = idInput("ID nota yang diambil (0 untuk batal): ");
    if (id == "0") return;
    if (!rack.find(id)) { std::cout << "Nota tidak ditemukan di rak siap ambil.\n"; return; }
    std::size_t dipindah = 0;
    auto nota = rack.take(id, dipindah);
    nota->status = QueueNotaStatus::PickedUp;
    std::cout << "Cucian diserahkan. " << dipindah
              << " nota dipindah sementara lalu dikembalikan ke rak.\n";
    nota->display(std::cout);
    history.enqueue(std::move(nota));
}

void SistemLaundry::findReceipt() const {
    auto id = idInput("ID nota (0 untuk batal): ");
    if (id == "0") return;
    const QueueNotaData* nota = queue.find(id);
    if (!nota && currentReceipt && currentReceipt->id == id) nota = currentReceipt.get();
    if (!nota) nota = rack.find(id);
    if (!nota) nota = history.find(id);
    if (!nota) std::cout << "Nota tidak ditemukan.\n";
    else nota->display(std::cout);
}

void SistemLaundry::run() {
    std::cout << "=== SISTEM MANAJEMEN LAUNDRY ===\n"
              << "Queue + Linked List + BST + Stack\n"
              << "Tarif awal adalah contoh. Data sesi hilang setelah program ditutup.\n"
              << "Semua layanan mengikuti FIFO. Estimasi dihitung sejak mulai dikerjakan.\n";
    try {
        while (true) {
            std::cout << "\nMengantre: " << queue.size()
                      << " | Dicuci: " << (currentReceipt ? 1 : 0)
                      << " | Siap ambil: " << rack.size()
                      << " | Sudah diambil: " << history.size() << '\n'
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
            const int choice = numberInput<int>("Pilihan: ", 0, 11);
            if (choice == 0) break;
            switch (choice) {
                case 1: manageServices(); break;
                case 2: receiveLaundry(); break;
                case 3: manageItems(); break;
                case 4: queue.display(std::cout); break;
                case 5: startProcessing(); break;
                case 6:
                    if (currentReceipt) currentReceipt->display(std::cout);
                    else std::cout << "Tidak ada cucian dalam proses.\n";
                    break;
                case 7: completeProcessing(); break;
                case 8: rack.display(std::cout); break;
                case 9: pickupLaundry(); break;
                case 10: findReceipt(); break;
                case 11: history.display(std::cout); break;
            }
        }
    } catch (const InputBerakhir&) {
        std::cout << "\nInput berakhir.\n";
    }
    std::cout << "Program selesai. Seluruh data sesi dibebaskan.\n";
}
