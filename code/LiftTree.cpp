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

// Parses an entire field as a number. Fails on trailing junk, which is how the
// CSV header row and any non-numeric cell get rejected without a special case.
template <typename T>
static bool parseNumber(const std::string& text, T& out) {
    std::istringstream in(text);
    in >> out;
    return !in.fail() && in.eof();
}

static bool parseRow(const std::string& line, std::string& name, SetEntry& set) {
    std::istringstream in(line);
    std::string weightText, repsText;
    if (!std::getline(in, name, ',')) return false;
    if (!std::getline(in, set.date, ',')) return false;
    if (!std::getline(in, weightText, ',')) return false;
    if (!std::getline(in, repsText)) return false;
    return parseNumber(weightText, set.weight) && parseNumber(repsText, set.reps);
}

int LiftTree::loadFromCSV(const std::string& path) {
    std::ifstream file(path);
    std::string line, name;
    SetEntry set;
    int loaded = 0;
    while (std::getline(file, line))
        if (parseRow(line, name, set) && addSet(name, set)) ++loaded;
    return loaded;
}

// Heavier wins; on equal weight, more reps wins.
static bool isBetter(const SetEntry& a, const SetEntry& b) {
    if (a.weight != b.weight) return a.weight > b.weight;
    return a.reps > b.reps;
}

bool LiftTree::bestSet(const std::string& name, SetEntry& out) const {
    const ExerciseNode* node = findExercise(name);
    if (node == nullptr || node->sets.empty()) return false;
    out = node->sets.front();
    for (const SetEntry& s : node->sets)
        if (isBetter(s, out)) out = s;
    return true;
}

// Epley. A single-rep set already IS a one-rep max, so return it unscaled
// rather than inflating it by the formula's 1 + 1/30 factor.
static double epley(const SetEntry& s) {
    if (s.reps == 1) return s.weight;
    return s.weight * (1.0 + s.reps / 30.0);
}

double LiftTree::estimateOneRepMax(const std::string& name) const {
    const ExerciseNode* node = findExercise(name);
    if (node == nullptr) return 0.0;
    double best = 0.0;
    for (const SetEntry& s : node->sets) {
        double estimate = epley(s);
        if (estimate > best) best = estimate;
    }
    return best;
}

double LiftTree::totalVolume(const std::string& name) const {
    const ExerciseNode* node = findExercise(name);
    if (node == nullptr) return 0.0;
    double total = 0.0;
    for (const SetEntry& s : node->sets)
        total += s.weight * s.reps;
    return total;
}

bool LiftTree::deleteSet(const std::string& name, const std::string& date) {
    ExerciseNode* node = findNode(root, name);
    if (node == nullptr) return false;
    for (std::vector<SetEntry>::iterator it = node->sets.begin(); it != node->sets.end(); ++it)
        if (it->date == date) {
            node->sets.erase(it);
            return true;
        }
    return false;
}
