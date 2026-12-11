#include "LinkedListItem.h"
#include <iostream>

LinkedListItem::~LinkedListItem() {
    while (firstItem != nullptr) {
        ItemPakaian* hapus = firstItem;
        firstItem = firstItem->next;
        delete hapus;
    }
    lastItem = nullptr;
}

// Append O(1) karena menggunakan pointer lastItem.
void LinkedListItem::tambah(const std::string& jenis, int jumlah,
                          const std::string& catatan) {
    ItemPakaian* baru = new ItemPakaian{jenis, catatan, jumlah};
    if (firstItem == nullptr) firstItem = lastItem = baru;
    else {
        lastItem->next = baru;
        lastItem = baru;
    }
}

void LinkedListItem::tampilkan() const {
    if (firstItem == nullptr) std::cout << "  Belum ada rincian pakaian.\n";
    for (ItemPakaian* i = firstItem; i != nullptr; i = i->next)
        std::cout << "  - " << i->jenis << ": " << i->jumlah
                  << " buah | Catatan: " << i->catatan << '\n';
}
