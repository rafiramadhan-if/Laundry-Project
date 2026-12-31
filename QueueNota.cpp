#include "QueueNota.h"
#include <cmath>
#include <ostream>
#include <iomanip>
#include <utility>

namespace {
    int priorityLevel(const QueueNotaData& receipt) {
        return receipt.service.estimatedHours;
    }
}

QueueNotaData::QueueNotaData(const std::string& newId, const std::string& customer,
           double weight, const BSTLayananData& selectedService)
    : id(newId), customerName(customer), weightKg(weight), service(selectedService),
      total(std::llround(weight * static_cast<double>(selectedService.pricePerKg))) {}

void QueueNotaData::display(std::ostream& output) const {
    const char* statusName = "Queued";
    switch (status) {
        case QueueNotaStatus::Queued: break;
        case QueueNotaStatus::Washing: statusName = "Washing"; break;
        case QueueNotaStatus::ReadyForPickup: statusName = "Ready for pickup"; break;
        case QueueNotaStatus::PickedUp: statusName = "Picked up"; break;
    }
    output << id << " | " << customerName << " | " << statusName << '\n'
        << "Service: " << service.id << " " << service.name << '\n'
        << std::fixed << std::setprecision(2)
        << "Weight: " << weightKg << " kg | Rate: Rp " << service.pricePerKg << "/kg\n"
        << "Total: Rp " << total << " | Estimated processing time: "
        << service.estimatedHours << " hours\n";
    if (!completionTime.empty()) output << "Completed: " << completionTime << '\n';
    items.display(output);
}

void QueueNota::enqueue(std::unique_ptr<QueueNotaData>&& receipt) {
    if (!receipt) return;
    QueueNotaNode* newNode = new QueueNotaNode{std::move(receipt)};

    if (!front) {
        front = rear = newNode;
    } else if (priorityLevel(*newNode->data) < priorityLevel(*front->data)) {
        newNode->next = front;
        front = newNode;
    } else {
        QueueNotaNode* current = front;
        while (current->next && priorityLevel(*current->next->data) <= priorityLevel(*newNode->data)) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
        if (!newNode->next) {
            rear = newNode;
        }
    }
    ++count;
}

std::unique_ptr<QueueNotaData> QueueNota::dequeue() {
    if (!front) return nullptr;
    QueueNotaNode* oldFront = front;
    front = front->next;
    if (!front) rear = nullptr;
    auto result = std::move(oldFront->data);
    delete oldFront;
    --count;
    return result;
}

QueueNotaData* QueueNota::find(const std::string& id) const {
    for (QueueNotaNode* current = front; current; current = current->next)
        if (current->data->id == id) return current->data.get();
    return nullptr;
}

void QueueNota::display(std::ostream& output) const {
    if (!front) output << "Queue is empty.\n";
    for (QueueNotaNode* current = front; current; current = current->next) {
        output << "----------------------------------------\n";
        if (current == front) output << "[FRONT] ";
        if (current == rear) output << "[REAR] ";
        current->data->display(output);
    }
}

QueueNota::~QueueNota() {
    while (front) {
        QueueNotaNode* oldFront = front;
        front = front->next;
        delete oldFront;
    }
}