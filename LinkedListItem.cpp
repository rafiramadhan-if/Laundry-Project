#include "LinkedListItem.h"
#include <ostream>

LinkedListItem::~LinkedListItem() {
    while (firstItem) {
        Node* hapus = firstItem;
        firstItem = firstItem->next;
        delete hapus;
    }
}

bool LinkedListItem::tambah(const std::string& jenis, int jumlah,
                          const std::string& catatan) {
    if (jenis.empty() || jumlah <= 0) return false;
    Node* baru = new Node{jenis, catatan, jumlah};
    if (!firstItem) firstItem = lastItem = baru;
    else { lastItem->next = baru; lastItem = baru; }
    ++banyak;
    return true;
}

bool LinkedListItem::ubah(std::size_t urutan, const std::string& jenis,
                        int jumlah, const std::string& catatan) {
    if (urutan < 1 || urutan > banyak || jenis.empty() || jumlah <= 0) return false;
    Node* p = firstItem;
    for (std::size_t i = 1; i < urutan; ++i) p = p->next;
    p->jenis = jenis; p->jumlah = jumlah; p->catatan = catatan;
    return true;
}

bool LinkedListItem::hapus(std::size_t urutan) {
    if (urutan < 1 || urutan > banyak) return false;
    Node* sebelumnya = nullptr;
    Node* p = firstItem;
    for (std::size_t i = 1; i < urutan; ++i) { sebelumnya = p; p = p->next; }
    if (sebelumnya) sebelumnya->next = p->next;
    else firstItem = p->next;
    if (p == lastItem) lastItem = sebelumnya;
    delete p;
    --banyak;
    return true;
}

void LinkedListItem::tampilkan(std::ostream& out) const {
    if (!firstItem) out << "  Belum ada rincian.\n";
    std::size_t nomor = 1;
    for (Node* p = firstItem; p; p = p->next)
        out << "  " << nomor++ << ". " << p->jenis << " x " << p->jumlah
            << " | " << p->catatan << '\n';
}
