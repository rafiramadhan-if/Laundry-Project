#include "BSTLayanan.h"
#include <ostream>

// Key operations use lexicographical string IDs. Application IDs are always Lxxx.
// Search complexity is O(h), not necessarily O(log n).
const BSTLayananData* BSTLayanan::find(const std::string& id) const {
    BSTLayananNode* current = root;
    while (current) {
        if (id == current->data.id) return &current->data;
        current = id < current->data.id ? current->left : current->right;
    }
    return nullptr;
}

bool BSTLayanan::add(const BSTLayananData& service) {
    if (service.id.empty() || service.name.empty() ||
        service.pricePerKg <= 0 || service.estimatedHours <= 0) return false;
    BSTLayananNode** link = &root;
    while (*link) {
        if (service.id == (*link)->data.id) return false;
        link = service.id < (*link)->data.id ? &(*link)->left : &(*link)->right;
    }
    *link = new BSTLayananNode(service);
    return true;
}

bool BSTLayanan::update(const BSTLayananData& service) {
    if (service.name.empty() || service.pricePerKg <= 0 || service.estimatedHours <= 0)
        return false;
    BSTLayananNode* current = root;
    while (current) {
        if (service.id == current->data.id) {
            current->data = service;
            return true;
        }
        current = service.id < current->data.id ? current->left : current->right;
    }
    return false;
}

bool BSTLayanan::remove(const std::string& id) {
    BSTLayananNode** link = &root;
    while (*link && (*link)->data.id != id)
        link = id < (*link)->data.id ? &(*link)->left : &(*link)->right;
    if (!*link) return false;
    BSTLayananNode* nodeToDelete = *link;
    if (!nodeToDelete->left) *link = nodeToDelete->right;
    else if (!nodeToDelete->right) *link = nodeToDelete->left;
    else {
        // Replace with the successor: the smallest node in the right subtree.
        BSTLayananNode** successorLink = &nodeToDelete->right;
        while ((*successorLink)->left)
            successorLink = &(*successorLink)->left;
        BSTLayananNode* successor = *successorLink;
        nodeToDelete->data = successor->data;
        *successorLink = successor->right;
        delete successor;
        return true;
    }
    delete nodeToDelete;
    return true;
}

void BSTLayanan::inorder(const BSTLayananNode* node, std::ostream& output) {
    if (!node) return;
    inorder(node->left, output);
    output << node->data.id << " | " << node->data.name << " | Rp "
        << node->data.pricePerKg << "/kg | " << node->data.estimatedHours << " hours\n";
    inorder(node->right, output);
}

void BSTLayanan::display(std::ostream& output) const {
    if (!root) output << "Service catalog is empty.\n";
    else inorder(root, output);
}

BSTLayanan::~BSTLayanan() {
    // Iteratively clean up the tree using simple rotations.
    while (root) {
        if (root->left) {
            BSTLayananNode* left = root->left;
            root->left = left->right;
            left->right = root;
            root = left;
        } else {
            BSTLayananNode* nodeToDelete = root;
            root = root->right;
            delete nodeToDelete;
        }
    }
}
