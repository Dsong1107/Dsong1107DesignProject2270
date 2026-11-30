#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

static SetEntry makeSet(const std::string& date, double weight, int reps) {
    SetEntry s;
    s.date = date;
    s.weight = weight;
    s.reps = reps;
    return s;
}

TEST(DeleteSet, ReturnsFalseForMissingExercise) {
    LiftTree log;
    EXPECT_FALSE(log.deleteSet("Squat", "2026-09-11"));
}

TEST(DeleteSet, ReturnsFalseForMissingDate) {
    LiftTree log;
    log.addSet("Squat", makeSet("2026-09-11", 265, 5));
    EXPECT_FALSE(log.deleteSet("Squat", "2026-01-01"));
}

TEST(DeleteSet, ReturnsTrueWhenRemoved) {
    LiftTree log;
    log.addSet("Squat", makeSet("2026-09-11", 265, 5));
    EXPECT_TRUE(log.deleteSet("Squat", "2026-09-11"));
}

TEST(DeleteSet, RemovesTheSetFromTheList) {
    LiftTree log;
    log.addSet("Squat", makeSet("2026-09-11", 265, 5));
    log.deleteSet("Squat", "2026-09-11");
    EXPECT_EQ(0u, log.findExercise("Squat")->sets.size());
}

TEST(DeleteSet, KeepsTheExerciseNodeWhenItsLastSetGoes) {
    LiftTree log;
    log.addSet("Squat", makeSet("2026-09-11", 265, 5));
    log.deleteSet("Squat", "2026-09-11");
    EXPECT_NE(nullptr, log.findExercise("Squat"));
}

TEST(DeleteSet, RemovesOnlyTheMatchingSet) {
    LiftTree log;
    log.addSet("Squat", makeSet("2026-09-11", 265, 5));
    log.addSet("Squat", makeSet("2026-09-18", 270, 5));
    log.deleteSet("Squat", "2026-09-11");
    EXPECT_EQ(1u, log.findExercise("Squat")->sets.size());
}

TEST(DeleteSet, LeavesTheSurvivingSetIntact) {
    LiftTree log;
    log.addSet("Squat", makeSet("2026-09-11", 265, 5));
    log.addSet("Squat", makeSet("2026-09-18", 270, 5));
    log.deleteSet("Squat", "2026-09-11");
    EXPECT_DOUBLE_EQ(270.0, log.findExercise("Squat")->sets[0].weight);
}
