#ifndef STACK_RAK_H
#define STACK_RAK_H
#include "QueueNota.h"

class StackRak {
    struct Node {
        std::unique_ptr<Nota> data;
        Node* next = nullptr;
    };
    Node* top = nullptr;
    std::size_t banyak = 0;
    Node* lepasAtas();
    void pasangAtas(Node* node);
public:
    StackRak() = default;
    ~StackRak();
    StackRak(const StackRak&) = delete;
    StackRak& operator=(const StackRak&) = delete;
    void push(std::unique_ptr<Nota>&& nota);
    std::unique_ptr<Nota> pop();
    const Nota* peek() const;
    Nota* cari(const std::string& id) const;
    // Pakai stack sementara, lalu pulihkan urutan nota lain.
    std::unique_ptr<Nota> ambil(const std::string& id, std::size_t& dipindah);
    std::size_t ukuran() const { return banyak; }
    void tampilkan(std::ostream& out) const;
};
#endif
