#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

static SetEntry makeSet(double weight, int reps) {
    SetEntry s;
    s.date = "2026-09-07";
    s.weight = weight;
    s.reps = reps;
    return s;
}

TEST(OneRepMax, ReturnsZeroForMissingExercise) {
    LiftTree log;
    EXPECT_DOUBLE_EQ(0.0, log.estimateOneRepMax("Squat"));
}

TEST(OneRepMax, ReturnsZeroForExerciseWithNoSets) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_DOUBLE_EQ(0.0, log.estimateOneRepMax("Squat"));
}

TEST(OneRepMax, AppliesEpleyToAMultiRepSet) {
    LiftTree log;
    log.addSet("Bench Press", makeSet(185, 5));
    EXPECT_NEAR(215.8333, log.estimateOneRepMax("Bench Press"), 0.001);
}

TEST(OneRepMax, SingleRepSetReturnsItsWeightUnscaled) {
    LiftTree log;
    log.addSet("Deadlift", makeSet(400, 1));
    EXPECT_DOUBLE_EQ(400.0, log.estimateOneRepMax("Deadlift"));
}

TEST(OneRepMax, PicksTheHighestEstimateAcrossSets) {
    LiftTree log;
    log.addSet("Squat", makeSet(265, 5));
    log.addSet("Squat", makeSet(225, 12));
    EXPECT_NEAR(315.0, log.estimateOneRepMax("Squat"), 0.001);
}

TEST(OneRepMax, HeavierIsNotAlwaysTheBestEstimate) {
    LiftTree log;
    log.addSet("Squat", makeSet(300, 1));
    log.addSet("Squat", makeSet(275, 5));
    EXPECT_NEAR(320.8333, log.estimateOneRepMax("Squat"), 0.001);
}
