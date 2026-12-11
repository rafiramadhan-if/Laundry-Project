#ifndef LINKED_LIST_ITEM_H
#define LINKED_LIST_ITEM_H
#include <string>

struct ItemPakaian {
    std::string jenis, catatan;
    int jumlah;
    ItemPakaian* next = nullptr;
};

// Memiliki dan membebaskan seluruh node rincian milik satu nota.
class LinkedListItem {
    ItemPakaian* firstItem = nullptr;
    ItemPakaian* lastItem = nullptr;
public:
    LinkedListItem() = default;
    ~LinkedListItem();
    LinkedListItem(const LinkedListItem&) = delete;
    LinkedListItem& operator=(const LinkedListItem&) = delete;
    void tambah(const std::string& jenis, int jumlah, const std::string& catatan);
    void tampilkan() const;
};
#endif
