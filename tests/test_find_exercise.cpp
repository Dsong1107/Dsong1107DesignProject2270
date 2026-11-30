#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

TEST(FindExercise, ReturnsNullOnEmptyTree) {
    LiftTree log;
    EXPECT_EQ(nullptr, log.findExercise("Squat"));
}

TEST(FindExercise, FindsTheRootExercise) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_NE(nullptr, log.findExercise("Squat"));
}

TEST(FindExercise, ReturnsTheMatchingName) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_EQ("Squat", log.findExercise("Squat")->name);
}

TEST(FindExercise, ReturnsNullForMissingExercise) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_EQ(nullptr, log.findExercise("Deadlift"));
}

TEST(FindExercise, FindsExerciseInLeftSubtree) {
    LiftTree log;
    log.addExercise("Squat");
    log.addExercise("Bench Press");
    EXPECT_NE(nullptr, log.findExercise("Bench Press"));
}

TEST(FindExercise, FindsExerciseInRightSubtree) {
    LiftTree log;
    log.addExercise("Bench Press");
    log.addExercise("Squat");
    EXPECT_NE(nullptr, log.findExercise("Squat"));
}
