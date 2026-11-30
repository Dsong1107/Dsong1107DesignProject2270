#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

static SetEntry sampleSet() {
    SetEntry s;
    s.date = "2026-09-07";
    s.weight = 185.0;
    s.reps = 5;
    return s;
}

TEST(AddSet, ReturnsTrueForValidSet) {
    LiftTree log;
    EXPECT_TRUE(log.addSet("Bench Press", sampleSet()));
}

TEST(AddSet, CreatesExerciseWhenAbsent) {
    LiftTree log;
    log.addSet("Bench Press", sampleSet());
    EXPECT_EQ(1, log.exerciseCount());
}

TEST(AddSet, StoresOneSet) {
    LiftTree log;
    log.addSet("Bench Press", sampleSet());
    EXPECT_EQ(1u, log.findExercise("Bench Press")->sets.size());
}

TEST(AddSet, StoresTheWeight) {
    LiftTree log;
    log.addSet("Bench Press", sampleSet());
    EXPECT_DOUBLE_EQ(185.0, log.findExercise("Bench Press")->sets[0].weight);
}

TEST(AddSet, StoresTheReps) {
    LiftTree log;
    log.addSet("Bench Press", sampleSet());
    EXPECT_EQ(5, log.findExercise("Bench Press")->sets[0].reps);
}

TEST(AddSet, AppendsSecondSetToSameExercise) {
    LiftTree log;
    log.addSet("Bench Press", sampleSet());
    log.addSet("Bench Press", sampleSet());
    EXPECT_EQ(2u, log.findExercise("Bench Press")->sets.size());
}

TEST(AddSet, DoesNotCreateSecondExerciseNode) {
    LiftTree log;
    log.addSet("Bench Press", sampleSet());
    log.addSet("Bench Press", sampleSet());
    EXPECT_EQ(1, log.exerciseCount());
}

TEST(AddSet, RejectsZeroWeight) {
    LiftTree log;
    SetEntry s = sampleSet();
    s.weight = 0.0;
    EXPECT_FALSE(log.addSet("Bench Press", s));
}

TEST(AddSet, RejectsNegativeWeight) {
    LiftTree log;
    SetEntry s = sampleSet();
    s.weight = -5.0;
    EXPECT_FALSE(log.addSet("Bench Press", s));
}

TEST(AddSet, RejectsZeroReps) {
    LiftTree log;
    SetEntry s = sampleSet();
    s.reps = 0;
    EXPECT_FALSE(log.addSet("Bench Press", s));
}

TEST(AddSet, RejectedSetCreatesNoExercise) {
    LiftTree log;
    SetEntry s = sampleSet();
    s.reps = 0;
    log.addSet("Bench Press", s);
    EXPECT_TRUE(log.isEmpty());
}
