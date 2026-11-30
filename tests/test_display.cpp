#include <gtest/gtest.h>
#include <sstream>
#include "../code/LiftTree.hpp"

static SetEntry makeSet(const std::string& date, double weight, int reps) {
    SetEntry s;
    s.date = date;
    s.weight = weight;
    s.reps = reps;
    return s;
}

TEST(DisplayAll, EmptyTreeReportsNoExercises) {
    LiftTree log;
    std::stringstream out;
    log.displayAll(out);
    EXPECT_EQ("No exercises logged.\n", out.str());
}

TEST(DisplayAll, ListsExercisesAlphabetically) {
    LiftTree log;
    log.addExercise("Squat");
    log.addExercise("Bench Press");
    std::stringstream out;
    log.displayAll(out);
    EXPECT_LT(out.str().find("Bench Press"), out.str().find("Squat"));
}

TEST(DisplayAll, IncludesEveryExercise) {
    LiftTree log;
    log.addExercise("Squat");
    log.addExercise("Deadlift");
    std::stringstream out;
    log.displayAll(out);
    EXPECT_NE(std::string::npos, out.str().find("Deadlift"));
}

TEST(DisplayAll, PrintsASetUnderItsExercise) {
    LiftTree log;
    log.addSet("Squat", makeSet("2026-09-11", 265, 5));
    std::stringstream out;
    log.displayAll(out);
    EXPECT_NE(std::string::npos, out.str().find("265 x 5"));
}

TEST(DisplayExercise, ReportsMissingExercise) {
    LiftTree log;
    std::stringstream out;
    log.displayExercise("Squat", out);
    EXPECT_EQ("Exercise not found: Squat\n", out.str());
}

TEST(DisplayExercise, PrintsOnlyTheRequestedExercise) {
    LiftTree log;
    log.addExercise("Squat");
    log.addExercise("Deadlift");
    std::stringstream out;
    log.displayExercise("Squat", out);
    EXPECT_EQ(std::string::npos, out.str().find("Deadlift"));
}
