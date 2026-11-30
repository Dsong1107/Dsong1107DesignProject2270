#include <iostream>
#include <sstream>
#include <string>
#include "../code/LiftTree.hpp"

// Run from the build directory, so the data folder is one level up.
static const char* DATA_PATH = "../data/lifting_log.csv";

static void printMenu() {
    std::cout << "\n==== Lifting Log ====\n"
              << "1. Show full log\n"
              << "2. Look up an exercise\n"
              << "3. Best set\n"
              << "4. Estimated one-rep max\n"
              << "5. Total volume\n"
              << "6. Add a set\n"
              << "7. Delete a set\n"
              << "8. Quit\n> ";
}

static std::string askLine(const std::string& prompt) {
    std::cout << prompt << std::endl;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

template <typename T>
static bool askNumber(const std::string& prompt, T& out) {
    std::istringstream in(askLine(prompt));
    return static_cast<bool>(in >> out);
}

static void showBestSet(LiftTree& log) {
    std::string name = askLine("Exercise:");
    SetEntry best;
    if (!log.bestSet(name, best)) {
        std::cout << "No sets logged for " << name << std::endl;
        return;
    }
    std::cout << best.date << "  " << best.weight << " x " << best.reps << std::endl;
}

static void showOneRepMax(LiftTree& log) {
    std::string name = askLine("Exercise:");
    double estimate = log.estimateOneRepMax(name);
    if (estimate == 0.0) {
        std::cout << "No sets logged for " << name << std::endl;
        return;
    }
    std::cout << "Estimated one-rep max: " << estimate << std::endl;
}

static void showVolume(LiftTree& log) {
    std::string name = askLine("Exercise:");
    std::cout << "Total volume: " << log.totalVolume(name) << std::endl;
}

static void doAddSet(LiftTree& log) {
    std::string name = askLine("Exercise:");
    SetEntry set;
    set.date = askLine("Date (YYYY-MM-DD):");
    if (!askNumber("Weight:", set.weight) || !askNumber("Reps:", set.reps)) {
        std::cout << "Invalid number." << std::endl;
        return;
    }
    std::cout << (log.addSet(name, set) ? "Set added."
                 : "Rejected: weight must be above 0 and reps at least 1.") << std::endl;
}

static void doDeleteSet(LiftTree& log) {
    std::string name = askLine("Exercise:");
    std::string date = askLine("Date (YYYY-MM-DD):");
    std::cout << (log.deleteSet(name, date) ? "Set removed." : "Set not found.") << std::endl;
}

static void handleChoice(LiftTree& log, const std::string& choice) {
    if      (choice == "1") log.displayAll(std::cout);
    else if (choice == "2") log.displayExercise(askLine("Exercise:"), std::cout);
    else if (choice == "3") showBestSet(log);
    else if (choice == "4") showOneRepMax(log);
    else if (choice == "5") showVolume(log);
    else if (choice == "6") doAddSet(log);
    else if (choice == "7") doDeleteSet(log);
    else std::cout << "Enter a number from 1 to 8." << std::endl;
}

static void runMenu(LiftTree& log) {
    std::string choice;
    printMenu();
    while (std::getline(std::cin, choice) && choice != "8") {
        handleChoice(log, choice);
        printMenu();
    }
}

int main() {
    LiftTree log;
    int rows = log.loadFromCSV(DATA_PATH);
    std::cout << "Loaded " << rows << " sets across "
              << log.exerciseCount() << " exercises." << std::endl;
    runMenu(log);
    std::cout << "Goodbye!" << std::endl;
    return 0;
}
