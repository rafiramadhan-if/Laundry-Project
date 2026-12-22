#ifndef SISTEM_LAUNDRY_H
#define SISTEM_LAUNDRY_H
#include "BSTLayanan.h"
#include "QueueNota.h"
#include "StackRak.h"

class SistemLaundry {
    BSTLayanan katalog;
    QueueNota antrean;
    std::unique_ptr<Nota> sedangDicuci;
    StackRak rak;
    QueueNota riwayat; // Menggunakan kembali ADT Queue untuk arsip sesi.
    unsigned long long nomorBerikutnya = 1;
    void menuLayanan();
    void terimaCucian();
    void kelolaItem();
    void mulaiProses();
    void selesaikan();
    void ambilCucian();
    void cariNota() const;
public:
    SistemLaundry();
    void jalankan();
};
#endif
