#include "BSTLayanan.h"
#include <ostream>

// Semua operasi kunci memakai urutan ID string. ID aplikasi selalu Lxxx.
// Kompleksitas pencarian O(h), bukan selalu O(log n).
const Layanan* BSTLayanan::cari(const std::string& id) const {
    Node* p = root;
    while (p) {
        if (id == p->data.id) return &p->data;
        p = id < p->data.id ? p->left : p->right;
    }
    return nullptr;
}

bool BSTLayanan::tambah(const Layanan& layanan) {
    if (layanan.id.empty() || layanan.nama.empty() ||
        layanan.hargaPerKg <= 0 || layanan.estimasiJam <= 0) return false;
    Node** posisi = &root;
    while (*posisi) {
        if (layanan.id == (*posisi)->data.id) return false;
        posisi = layanan.id < (*posisi)->data.id ? &(*posisi)->left : &(*posisi)->right;
    }
    *posisi = new Node(layanan);
    return true;
}

bool BSTLayanan::ubah(const Layanan& layanan) {
    if (layanan.nama.empty() || layanan.hargaPerKg <= 0 || layanan.estimasiJam <= 0)
        return false;
    Node* p = root;
    while (p) {
        if (layanan.id == p->data.id) { p->data = layanan; return true; }
        p = layanan.id < p->data.id ? p->left : p->right;
    }
    return false;
}

bool BSTLayanan::hapus(const std::string& id) {
    Node** posisi = &root;
    while (*posisi && (*posisi)->data.id != id)
        posisi = id < (*posisi)->data.id ? &(*posisi)->left : &(*posisi)->right;
    if (!*posisi) return false;
    Node* korban = *posisi;
    if (!korban->left) *posisi = korban->right;
    else if (!korban->right) *posisi = korban->left;
    else {
        // Ganti dengan successor: node terkecil pada subtree kanan.
        Node** posisiPengganti = &korban->right;
        while ((*posisiPengganti)->left) posisiPengganti = &(*posisiPengganti)->left;
        Node* pengganti = *posisiPengganti;
        korban->data = pengganti->data;
        *posisiPengganti = pengganti->right;
        delete pengganti;
        return true;
    }
    delete korban;
    return true;
}

void BSTLayanan::inorder(const Node* node, std::ostream& out) {
    if (!node) return;
    inorder(node->left, out);
    out << node->data.id << " | " << node->data.nama << " | Rp "
        << node->data.hargaPerKg << "/kg | " << node->data.estimasiJam << " jam\n";
    inorder(node->right, out);
}

void BSTLayanan::tampilkan(std::ostream& out) const {
    if (!root) out << "Katalog layanan kosong.\n";
    else inorder(root, out);
}

BSTLayanan::~BSTLayanan() {
    // Rotasi sederhana untuk pembersihan iteratif, tanpa rekursi dalam destructor.
    while (root) {
        if (root->left) {
            Node* kiri = root->left;
            root->left = kiri->right;
            kiri->right = root;
            root = kiri;
        } else {
            Node* hapus = root;
            root = root->right;
            delete hapus;
        }
    }
}
