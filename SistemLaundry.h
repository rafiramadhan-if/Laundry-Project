#ifndef SISTEM_LAUNDRY_H
#define SISTEM_LAUNDRY_H
#include "BSTLayanan.h"
#include "QueueNota.h"
#include "StackRak.h"

class SistemLaundry {
    BSTLayanan catalog;
    QueueNota queue;
    std::unique_ptr<QueueNotaData> currentReceipt;
    StackRak rack;
    QueueNota history;
    unsigned long long nextNumber = 1;
    void manageServices();
    void receiveLaundry();
    void manageItems();
    void startProcessing();
    void completeProcessing();
    void pickupLaundry();
    void findReceipt() const;
public:
    SistemLaundry();
    void run();
};
#endif
