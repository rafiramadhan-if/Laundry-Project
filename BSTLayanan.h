#ifndef BST_LAYANAN_H
#define BST_LAYANAN_H
#include <iosfwd>
#include <string>

struct Layanan {
    std::string id, nama;
    long long hargaPerKg = 0; // Rupiah bulat
    int estimasiJam = 0;
};

class BSTLayanan {
    struct Node {
        Layanan data;
        Node* left = nullptr;
        Node* right = nullptr;
        explicit Node(const Layanan& nilai) : data(nilai) {}
    };
    Node* root = nullptr;
    static void inorder(const Node* node, std::ostream& out);
public:
    BSTLayanan() = default;
    ~BSTLayanan();
    BSTLayanan(const BSTLayanan&) = delete;
    BSTLayanan& operator=(const BSTLayanan&) = delete;
    bool tambah(const Layanan& layanan);
    const Layanan* cari(const std::string& id) const;
    bool ubah(const Layanan& layanan);
    bool hapus(const std::string& id);
    bool kosong() const { return root == nullptr; }
    void tampilkan(std::ostream& out) const;
};
#endif
