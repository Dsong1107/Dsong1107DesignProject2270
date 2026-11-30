#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

static SetEntry makeSet(double weight, int reps) {
    SetEntry s;
    s.date = "2026-09-07";
    s.weight = weight;
    s.reps = reps;
    return s;
}

TEST(TotalVolume, ReturnsZeroForMissingExercise) {
    LiftTree log;
    EXPECT_DOUBLE_EQ(0.0, log.totalVolume("Squat"));
}

TEST(TotalVolume, ReturnsZeroForExerciseWithNoSets) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_DOUBLE_EQ(0.0, log.totalVolume("Squat"));
}

TEST(TotalVolume, MultipliesWeightByRepsForOneSet) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    EXPECT_DOUBLE_EQ(1325.0, log.totalVolume("Squat"));
}

TEST(TotalVolume, SumsAcrossSets) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    log.addSet("Squat", makeSet(200, 10));
    EXPECT_DOUBLE_EQ(3325.0, log.totalVolume("Squat"));
}

TEST(TotalVolume, CountsOnlyTheNamedExercise) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    log.addSet("Deadlift", makeSet(315, 5));
    EXPECT_DOUBLE_EQ(1325.0, log.totalVolume("Squat"));
}
