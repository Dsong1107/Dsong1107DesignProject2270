#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

static SetEntry makeSet(double weight, int reps) {
    SetEntry s;
    s.date = "2026-09-07";
    s.weight = weight;
    s.reps = reps;
    return s;
}

TEST(BestSet, ReturnsFalseForMissingExercise) {
    LiftTree log;
    SetEntry out;
    EXPECT_FALSE(log.bestSet("Squat", out));
}

TEST(BestSet, ReturnsFalseForExerciseWithNoSets) {
    LiftTree log;
    log.addExercise("Squat");
    SetEntry out;
    EXPECT_FALSE(log.bestSet("Squat", out));
}

TEST(BestSet, ReturnsTrueWhenSetsExist) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    SetEntry out;
    EXPECT_TRUE(log.bestSet("Squat", out));
}

TEST(BestSet, ReturnsTheOnlySet) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    SetEntry out;
    log.bestSet("Squat", out);
    EXPECT_DOUBLE_EQ(265.0, out.weight);
}

TEST(BestSet, PicksTheHeaviestSet) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    log.addSet("Squat", makeSet(280, 3));
    SetEntry out;
    log.bestSet("Squat", out);
    EXPECT_DOUBLE_EQ(280.0, out.weight);
}

TEST(BestSet, BreaksWeightTieWithMoreReps) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    log.addSet("Squat", makeSet(265, 8));
    SetEntry out;
    log.bestSet("Squat", out);
    EXPECT_EQ(8, out.reps);
}
