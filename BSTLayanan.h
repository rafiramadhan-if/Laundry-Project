#ifndef BST_LAYANAN_H
#define BST_LAYANAN_H
#include <iosfwd>
#include <string>

struct BSTLayananData {
    std::string id, name;
    long long pricePerKg = 0;
    int estimatedHours = 0;
};

class BSTLayanan {
    struct BSTLayananNode {
        BSTLayananData data;
        BSTLayananNode* left = nullptr;
        BSTLayananNode* right = nullptr;
        explicit BSTLayananNode(const BSTLayananData& value) : data(value) {}
    };
    BSTLayananNode* root = nullptr;
    static void inorder(const BSTLayananNode* node, std::ostream& output);
public:
    BSTLayanan() = default;
    ~BSTLayanan();
    BSTLayanan(const BSTLayanan&) = delete;
    BSTLayanan& operator=(const BSTLayanan&) = delete;
    bool add(const BSTLayananData& service);
    const BSTLayananData* find(const std::string& id) const;
    bool update(const BSTLayananData& service);
    bool remove(const std::string& id);
    bool isEmpty() const { return root == nullptr; }
    void display(std::ostream& output) const;
};
#endif
