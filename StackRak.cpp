#include "StackRak.h"
#include <ostream>
#include <utility>

StackRak::Node* StackRak::lepasAtas() {
    if (!top) return nullptr;
    Node* hasil = top;
    top = top->next;
    hasil->next = nullptr;
    --banyak;
    return hasil;
}

void StackRak::pasangAtas(Node* node) {
    if (!node) return;
    node->next = top;
    top = node;
    ++banyak;
}

void StackRak::push(std::unique_ptr<Nota>&& nota) {
    if (nota) pasangAtas(new Node{std::move(nota)});
}

std::unique_ptr<Nota> StackRak::pop() {
    Node* node = lepasAtas();
    if (!node) return nullptr;
    auto hasil = std::move(node->data);
    delete node;
    return hasil;
}

const Nota* StackRak::peek() const { return top ? top->data.get() : nullptr; }

Nota* StackRak::cari(const std::string& id) const {
    for (Node* p = top; p; p = p->next)
        if (p->data->id == id) return p->data.get();
    return nullptr;
}

std::unique_ptr<Nota> StackRak::ambil(const std::string& id, std::size_t& dipindah) {
    dipindah = 0;
    if (!cari(id)) return nullptr;
    StackRak sementara;
    // Pemindahan node melalui top tetap mengikuti LIFO, tanpa alokasi tambahan.
    while (top->data->id != id) {
        sementara.pasangAtas(lepasAtas());
        ++dipindah;
    }
    auto hasil = pop();
    while (sementara.top) pasangAtas(sementara.lepasAtas());
    return hasil;
}

void StackRak::tampilkan(std::ostream& out) const {
    if (!top) out << "Rak masih kosong.\n";
    for (Node* p = top; p; p = p->next) {
        out << "----------------------------------------\n";
        if (p == top) out << "[TOP] ";
        p->data->tampilkan(out);
    }
}

StackRak::~StackRak() {
    while (top) delete lepasAtas();
}
