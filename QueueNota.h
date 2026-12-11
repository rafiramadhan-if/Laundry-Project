#ifndef QUEUE_NOTA_H
#define QUEUE_NOTA_H
#include "LinkedListItem.h"
#include <string>

struct Nota {
    std::string id, nama;
    double berat, tarifPerKg;
    LinkedListItem items;
    Nota* next = nullptr;
    Nota(const std::string& idBaru, const std::string& namaBaru,
         double beratBaru, double tarifBaru)
        : id(idBaru), nama(namaBaru), berat(beratBaru), tarifPerKg(tarifBaru) {}
};

class QueueNota {
    Nota* front = nullptr;
    Nota* rear = nullptr;
    int nomorBerikutnya = 1;
public:
    QueueNota() = default;
    ~QueueNota();
    QueueNota(const QueueNota&) = delete;
    QueueNota& operator=(const QueueNota&) = delete;
    Nota* enqueue(const std::string& nama, double berat, double tarif);
    Nota* cariNota(const std::string& id) const;
    void tampilkan() const;
    // Dequeue operasional menyusul pada progres 2.
};
#endif
