#ifndef LIFTTREE_HPP
#define LIFTTREE_HPP

#include <iosfwd>
#include <string>
#include <vector>

// One logged set. One row of the CSV is one SetEntry.
struct SetEntry {
    std::string date;
    double weight;
    int reps;
};

// One BST node: an exercise, keyed by name, plus every set logged for it.
struct ExerciseNode {
    std::string name;
    std::vector<SetEntry> sets;
    ExerciseNode* left  = nullptr;
    ExerciseNode* right = nullptr;
};

// Binary search tree of exercises, keyed on exercise name.
// Query methods return values and print nothing; display methods take an
// ostream so tests can assert against a stringstream instead of stdout.
class LiftTree {
public:
    LiftTree();
    ~LiftTree();

    // owns raw nodes, so copying is disabled rather than silently double-freeing
    LiftTree(const LiftTree&) = delete;
    LiftTree& operator=(const LiftTree&) = delete;

    // --- structure ---
    bool isEmpty() const;
    int  exerciseCount() const;

    // --- mutation ---
    bool addExercise(const std::string& name);
    bool addSet(const std::string& name, const SetEntry& set);
    bool deleteSet(const std::string& name, const std::string& date);

    // --- lookup ---
    const ExerciseNode* findExercise(const std::string& name) const;

    // --- computation ---
    bool   bestSet(const std::string& name, SetEntry& out) const;
    double estimateOneRepMax(const std::string& name) const;
    double totalVolume(const std::string& name) const;

    // --- io ---
    int  loadFromCSV(const std::string& path);
    void displayAll(std::ostream& os) const;
    void displayExercise(const std::string& name, std::ostream& os) const;

private:
    ExerciseNode* root;

    static ExerciseNode* insert(ExerciseNode* node, const std::string& name, bool& added);
    static ExerciseNode* findNode(ExerciseNode* node, const std::string& name);
    static void destroy(ExerciseNode* node);
    static int  count(const ExerciseNode* node);
    static void inorder(const ExerciseNode* node, std::ostream& os);
    static void printSets(const ExerciseNode* node, std::ostream& os);
};

#endif // LIFTTREE_HPP
