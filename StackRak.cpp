#include "StackRak.h"
#include <ostream>
#include <utility>

StackRak::StackRakNode* StackRak::detachTop() {
    if (!top) return nullptr;
    StackRakNode* result = top;
    top = top->next;
    result->next = nullptr;
    --count;
    return result;
}

void StackRak::attachTop(StackRakNode* node) {
    if (!node) return;
    node->next = top;
    top = node;
    ++count;
}

void StackRak::push(std::unique_ptr<QueueNotaData>&& receipt) {
    if (receipt) attachTop(new StackRakNode{std::move(receipt)});
}

std::unique_ptr<QueueNotaData> StackRak::pop() {
    StackRakNode* node = detachTop();
    if (!node) return nullptr;
    auto result = std::move(node->data);
    delete node;
    return result;
}

const QueueNotaData* StackRak::peek() const { return top ? top->data.get() : nullptr; }

QueueNotaData* StackRak::find(const std::string& id) const {
    for (StackRakNode* current = top; current; current = current->next)
        if (current->data->id == id) return current->data.get();
    return nullptr;
}

std::unique_ptr<QueueNotaData> StackRak::take(const std::string& id, std::size_t& movedCount) {
    movedCount = 0;
    if (!find(id)) return nullptr;
    StackRak temporary;
    while (top->data->id != id) {
        temporary.attachTop(detachTop());
        ++movedCount;
    }
    auto result = pop();
    while (temporary.top) attachTop(temporary.detachTop());
    return result;
}

void StackRak::display(std::ostream& output) const {
    if (!top) output << "Rack is empty.\n";
    for (StackRakNode* current = top; current; current = current->next) {
        output << "----------------------------------------\n";
        if (current == top) output << "[TOP] ";
        current->data->display(output);
    }
}

StackRak::~StackRak() {
    while (top) delete detachTop();
}
