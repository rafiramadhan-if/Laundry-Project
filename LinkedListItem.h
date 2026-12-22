#ifndef LINKED_LIST_ITEM_H
#define LINKED_LIST_ITEM_H
#include <iosfwd>
#include <string>
#include <cstddef>

class LinkedListItem {
    struct Node {
        std::string jenis, catatan;
        int jumlah;
        Node* next = nullptr;
    };
    Node* firstItem = nullptr;
    Node* lastItem = nullptr;
    std::size_t banyak = 0;
public:
    LinkedListItem() = default;
    ~LinkedListItem();
    LinkedListItem(const LinkedListItem&) = delete;
    LinkedListItem& operator=(const LinkedListItem&) = delete;
    bool tambah(const std::string& jenis, int jumlah, const std::string& catatan);
    bool ubah(std::size_t urutan, const std::string& jenis, int jumlah,
              const std::string& catatan);
    bool hapus(std::size_t urutan);
    std::size_t ukuran() const { return banyak; }
    void tampilkan(std::ostream& out) const;
};
#endif
