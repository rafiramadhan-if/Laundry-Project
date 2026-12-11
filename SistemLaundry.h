#ifndef SISTEM_LAUNDRY_H
#define SISTEM_LAUNDRY_H
#include "QueueNota.h"

// Mengatur menu, validasi input, dan pemanggilan modul yang sudah aktif.
class SistemLaundry {
    QueueNota antrean;
    void inputItem(Nota* nota);
public:
    void jalankan();
};
#endif
