#include "QueueNota.h"
#include <cmath>
#include <ostream>
#include <iomanip>
#include <utility>

namespace {
    // Nilai lebih kecil = prioritas lebih tinggi (Kilat 6 jam < Express 24 jam < Reguler 72 jam)
    int tingkatPrioritas(const Nota& nota) {
        return nota.layanan.estimasiJam;
    }
}

Nota::Nota(const std::string& idBaru, const std::string& pelanggan,
           double beratKg, const Layanan& pilihan)
    : id(idBaru), nama(pelanggan), berat(beratKg), layanan(pilihan),
      total(std::llround(beratKg * static_cast<double>(pilihan.hargaPerKg))) {}

void Nota::tampilkan(std::ostream& out) const {
    const char* namaStatus = "Mengantre";
    switch (status) {
        case StatusNota::Mengantre: break;
        case StatusNota::Dicuci: namaStatus = "Dicuci"; break;
        case StatusNota::SiapDiambil: namaStatus = "Siap diambil"; break;
        case StatusNota::Diambil: namaStatus = "Diambil"; break;
    }
    out << id << " | " << nama << " | " << namaStatus << '\n'
        << "Layanan: " << layanan.id << " " << layanan.nama << '\n'
        << std::fixed << std::setprecision(2)
        << "Berat: " << berat << " kg | Tarif: Rp " << layanan.hargaPerKg << "/kg\n"
        << "Total: Rp " << total << " | Estimasi pengerjaan: "
        << layanan.estimasiJam << " jam\n";
    if (!waktuSelesai.empty()) out << "Selesai: " << waktuSelesai << '\n';
    items.tampilkan(out);
}

void QueueNota::enqueue(std::unique_ptr<Nota>&& nota) {
    if (!nota) return;
    Node* baru = new Node{std::move(nota)};

    if (!front) {
        front = rear = baru;
    } else if (tingkatPrioritas(*baru->data) < tingkatPrioritas(*front->data)) {
        baru->next = front;
        front = baru;
    } else {
        Node* curr = front;
        while (curr->next && tingkatPrioritas(*curr->next->data) <= tingkatPrioritas(*baru->data)) {
            curr = curr->next;
        }
        baru->next = curr->next;
        curr->next = baru;
        if (!baru->next) {
            rear = baru;
        }
    }
    ++banyak;
}

std::unique_ptr<Nota> QueueNota::dequeue() {
    if (!front) return nullptr;
    Node* lama = front;
    front = front->next;
    if (!front) rear = nullptr;
    auto hasil = std::move(lama->data);
    delete lama;
    --banyak;
    return hasil;
}

Nota* QueueNota::cari(const std::string& id) const {
    for (Node* p = front; p; p = p->next)
        if (p->data->id == id) return p->data.get();
    return nullptr;
}

void QueueNota::tampilkan(std::ostream& out) const {
    if (!front) out << "Daftar kosong.\n";
    for (Node* p = front; p; p = p->next) {
        out << "----------------------------------------\n";
        if (p == front) out << "[FRONT] ";
        if (p == rear) out << "[REAR] ";
        p->data->tampilkan(out);
    }
}

QueueNota::~QueueNota() {
    while (front) {
        Node* lama = front;
        front = front->next;
        delete lama; // unique_ptr membebaskan Nota beserta LinkedListItem.
    }
}