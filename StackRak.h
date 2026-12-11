#ifndef STACK_RAK_H
#define STACK_RAK_H
#include <string>

// KERANGKA PROGRES 2: tipe data saja, belum ada Stack yang berfungsi.
struct NodeRak {
    std::string idNota, namaPelanggan, waktuSelesai;
    NodeRak* next = nullptr;
};
// TODO: class StackRak, top, push, pop, traversal, destructor.
// Tentukan aturan pengambilan nota yang bukan paling atas.
#endif
