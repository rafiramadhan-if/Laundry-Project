#ifndef QUEUE_NOTA_H
#define QUEUE_NOTA_H
#include "LinkedListItem.h"
#include "BSTLayanan.h"
#include <memory>
#include <string>
#include <cstddef>

enum class QueueNotaStatus { Queued, Washing, ReadyForPickup, PickedUp };

struct QueueNotaData {
    std::string id, customerName;
    double weightKg;
    BSTLayananData service;
    long long total;
    QueueNotaStatus status = QueueNotaStatus::Queued;
    std::string completionTime;
    LinkedListItem items;
    QueueNotaData(const std::string& newId, const std::string& customer,
         double weight, const BSTLayananData& selectedService);
    void display(std::ostream& output) const;
};

class QueueNota {
    struct QueueNotaNode {
        std::unique_ptr<QueueNotaData> data;
        QueueNotaNode* next = nullptr;
    };
    QueueNotaNode* front = nullptr;
    QueueNotaNode* rear = nullptr;
    std::size_t count = 0;
public:
    QueueNota() = default;
    ~QueueNota();
    QueueNota(const QueueNota&) = delete;
    QueueNota& operator=(const QueueNota&) = delete;
    void enqueue(std::unique_ptr<QueueNotaData>&& receipt);
    std::unique_ptr<QueueNotaData> dequeue();
    QueueNotaData* find(const std::string& id) const;
    std::size_t size() const { return count; }
    void display(std::ostream& output) const;
};
#endif
