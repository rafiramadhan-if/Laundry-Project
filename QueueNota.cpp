#include "QueueNota.h"
#include <iostream>
#include <iomanip>
#include <sstream>

QueueNota::~QueueNota() {
    while (front != nullptr) {
        Nota* hapus = front;
        front = front->next;
        // Destructor LinkedListItem otomatis menghapus rincian nota ini.
        delete hapus;
    }
    rear = nullptr;
}

Nota* QueueNota::enqueue(const std::string& nama, double berat, double tarif) {
    std::ostringstream id;
    id << 'N' << std::setfill('0') << std::setw(3) << nomorBerikutnya;
    Nota* baru = new Nota(id.str(), nama, berat, tarif);
    ++nomorBerikutnya;
    if (front == nullptr) front = rear = baru;
    else {
        rear->next = baru;
        rear = baru;
    }
    return baru;
}

// Pencarian linear O(n), bukan BST.
Nota* QueueNota::cariNota(const std::string& id) const {
    for (Nota* p = front; p != nullptr; p = p->next)
        if (p->id == id) return p;
    return nullptr;
}

void QueueNota::tampilkan() const {
    if (front == nullptr) {
        std::cout << "Antrean masih kosong.\n";
        return;
    }
    std::cout << "\n=== ANTREAN CUCIAN (URUTAN MASUK) ===\n";
    for (Nota* p = front; p != nullptr; p = p->next) {
        std::cout << p->id << " | " << p->nama;
        if (p == front) std::cout << " [FRONT]";
        if (p == rear) std::cout << " [REAR]";
        std::cout << std::fixed << std::setprecision(2)
                  << "\nBerat: " << p->berat << " kg"
                  << " | Tarif: Rp " << p->tarifPerKg << "/kg"
                  << "\nTotal: Rp " << p->berat * p->tarifPerKg
                  << " | Status: Mengantre\n";
        p->items.tampilkan();
        std::cout << '\n';
    }
}
