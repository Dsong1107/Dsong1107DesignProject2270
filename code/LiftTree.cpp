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

static ExerciseNode* makeNode(const std::string& name) {
    ExerciseNode* node = new ExerciseNode();
    node->name = name;
    return node;
}

ExerciseNode* LiftTree::insert(ExerciseNode* node, const std::string& name, bool& added) {
    if (node == nullptr) {
        added = true;
        return makeNode(name);
    }
    if (name < node->name)      node->left  = insert(node->left,  name, added);
    else if (name > node->name) node->right = insert(node->right, name, added);
    return node;
}

bool LiftTree::addExercise(const std::string& name) {
    bool added = false;
    root = insert(root, name, added);
    return added;
}

ExerciseNode* LiftTree::findNode(ExerciseNode* node, const std::string& name) {
    if (node == nullptr || node->name == name) return node;
    if (name < node->name) return findNode(node->left, name);
    return findNode(node->right, name);
}

const ExerciseNode* LiftTree::findExercise(const std::string& name) const {
    return findNode(root, name);
}

bool LiftTree::addSet(const std::string& name, const SetEntry& set) {
    if (set.weight <= 0 || set.reps < 1) return false;
    addExercise(name);
    findNode(root, name)->sets.push_back(set);
    return true;
}

void LiftTree::printSets(const ExerciseNode* node, std::ostream& os) {
    for (const SetEntry& s : node->sets)
        os << "    " << s.date << "  " << s.weight << " x " << s.reps << "\n";
}

void LiftTree::inorder(const ExerciseNode* node, std::ostream& os) {
    if (node == nullptr) return;
    inorder(node->left, os);
    os << node->name << "\n";
    printSets(node, os);
    inorder(node->right, os);
}

void LiftTree::displayAll(std::ostream& os) const {
    if (root == nullptr) {
        os << "No exercises logged.\n";
        return;
    }
    inorder(root, os);
}

void LiftTree::displayExercise(const std::string& name, std::ostream& os) const {
    const ExerciseNode* node = findExercise(name);
    if (node == nullptr) {
        os << "Exercise not found: " << name << "\n";
        return;
    }
    os << node->name << "\n";
    printSets(node, os);
}
