#ifndef LAUNDRY_ITEM_LIST_H
#define LAUNDRY_ITEM_LIST_H
#include <iosfwd>
#include <string>
#include <cstddef>

class LinkedListItem {
    struct Node {
        std::string type, notes;
        int quantity;
        Node* next = nullptr;
    };
    Node* firstItem = nullptr;
    Node* lastItem = nullptr;
    std::size_t count = 0;
public:
    LinkedListItem() = default;
    ~LinkedListItem();
    LinkedListItem(const LinkedListItem&) = delete;
    LinkedListItem& operator=(const LinkedListItem&) = delete;
    bool add(const std::string& type, int quantity, const std::string& notes);
    bool update(std::size_t index, const std::string& type, int quantity,
                const std::string& notes);
    bool remove(std::size_t index);
    std::size_t size() const { return count; }
    void display(std::ostream& output) const;
};
#endif
