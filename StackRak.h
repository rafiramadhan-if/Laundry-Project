#ifndef STACK_RAK_H
#define STACK_RAK_H
#include "QueueNota.h"

class StackRak {
    struct StackRakNode {
        std::unique_ptr<QueueNotaData> data;
        StackRakNode* next = nullptr;
    };
    StackRakNode* top = nullptr;
    std::size_t count = 0;
    StackRakNode* detachTop();
    void attachTop(StackRakNode* node);
public:
    StackRak() = default;
    ~StackRak();
    StackRak(const StackRak&) = delete;
    StackRak& operator=(const StackRak&) = delete;
    void push(std::unique_ptr<QueueNotaData>&& receipt);
    std::unique_ptr<QueueNotaData> pop();
    const QueueNotaData* peek() const;
    QueueNotaData* find(const std::string& id) const;
    std::unique_ptr<QueueNotaData> take(const std::string& id, std::size_t& movedCount);
    std::size_t size() const { return count; }
    void display(std::ostream& output) const;
};
#endif
