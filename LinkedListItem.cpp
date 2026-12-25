#include "LinkedListItem.h"
#include <ostream>

LinkedListItem::~LinkedListItem() {
    while (firstItem) {
        Node* nodeToDelete = firstItem;
        firstItem = firstItem->next;
        delete nodeToDelete;
    }
}

bool LinkedListItem::add(const std::string& type, int quantity,
                         const std::string& notes) {
    if (type.empty() || quantity <= 0) return false;
    Node* node = new Node{type, notes, quantity};
    if (!firstItem) firstItem = lastItem = node;
    else { lastItem->next = node; lastItem = node; }
    ++count;
    return true;
}

bool LinkedListItem::update(std::size_t index, const std::string& type,
                            int quantity, const std::string& notes) {
    if (index < 1 || index > count || type.empty() || quantity <= 0) return false;
    Node* current = firstItem;
    for (std::size_t i = 1; i < index; ++i) current = current->next;
    current->type = type;
    current->quantity = quantity;
    current->notes = notes;
    return true;
}

bool LinkedListItem::remove(std::size_t index) {
    if (index < 1 || index > count) return false;
    Node* previous = nullptr;
    Node* current = firstItem;
    for (std::size_t i = 1; i < index; ++i) { previous = current; current = current->next; }
    if (previous) previous->next = current->next;
    else firstItem = current->next;
    if (current == lastItem) lastItem = previous;
    delete current;
    --count;
    return true;
}

void LinkedListItem::display(std::ostream& output) const {
    if (!firstItem) output << "  Belum ada rincian.\n";
    std::size_t number = 1;
    for (Node* current = firstItem; current; current = current->next)
        output << "  " << number++ << ". " << current->type << " x " << current->quantity
            << " | " << current->notes << '\n';
}
