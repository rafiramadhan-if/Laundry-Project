#ifndef BST_LAYANAN_H
#define BST_LAYANAN_H
#include <string>

// KERANGKA PROGRES 2: tipe data saja, belum ada BST yang berfungsi.
struct NodeLayanan {
    std::string idLayanan, namaLayanan;
    double hargaPerKg = 0;
    int estimasiJam = 0;
    NodeLayanan* left = nullptr;
    NodeLayanan* right = nullptr;
};
// TODO: class BSTLayanan, root, insert, search, traversal, destructor.
// Search O(h), terburuk O(n) jika tree tidak seimbang.
#endif
