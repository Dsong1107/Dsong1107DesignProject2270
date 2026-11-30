#include "LiftTree.hpp"

#include <fstream>
#include <ostream>
#include <sstream>

LiftTree::LiftTree() : root(nullptr) {}

LiftTree::~LiftTree() {
    destroy(root);
    root = nullptr;
}

void LiftTree::destroy(ExerciseNode* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

bool LiftTree::isEmpty() const {
    return root == nullptr;
}

int LiftTree::exerciseCount() const {
    return count(root);
}

int LiftTree::count(const ExerciseNode* node) {
    if (node == nullptr) return 0;
    return 1 + count(node->left) + count(node->right);
}
