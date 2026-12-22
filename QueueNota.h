#ifndef QUEUE_NOTA_H
#define QUEUE_NOTA_H
#include "LinkedListItem.h"
#include "BSTLayanan.h"
#include <memory>
#include <string>
#include <cstddef>

enum class StatusNota { Mengantre, Dicuci, SiapDiambil, Diambil };

struct Nota {
    std::string id, nama;
    double berat;
    Layanan layanan; // Salinan tarif: perubahan katalog tidak mengubah nota lama.
    long long total;
    StatusNota status = StatusNota::Mengantre;
    std::string waktuSelesai;
    LinkedListItem items;
    Nota(const std::string& idBaru, const std::string& pelanggan,
         double beratKg, const Layanan& pilihan);
    void tampilkan(std::ostream& out) const;
};

class QueueNota {
    struct Node {
        std::unique_ptr<Nota> data;
        Node* next = nullptr;
    };
    Node* front = nullptr;
    Node* rear = nullptr;
    std::size_t banyak = 0;
public:
    QueueNota() = default;
    ~QueueNota();
    QueueNota(const QueueNota&) = delete;
    QueueNota& operator=(const QueueNota&) = delete;
    // Pointer ownership berpindah. Objek Nota tidak disalin.
    void enqueue(std::unique_ptr<Nota>&& nota);
    std::unique_ptr<Nota> dequeue();
    Nota* cari(const std::string& id) const;
    std::size_t ukuran() const { return banyak; }
    void tampilkan(std::ostream& out) const;
};
#endif
