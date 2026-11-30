#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

TEST(AddExercise, ReturnsTrueForNewExercise) {
    LiftTree log;
    EXPECT_TRUE(log.addExercise("Squat"));
}

TEST(AddExercise, TreeIsNotEmptyAfterAdd) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_FALSE(log.isEmpty());
}

TEST(AddExercise, CountIsOneAfterOneAdd) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_EQ(1, log.exerciseCount());
}

TEST(AddExercise, ReturnsFalseForDuplicate) {
    LiftTree log;
    log.addExercise("Squat");
    EXPECT_FALSE(log.addExercise("Squat"));
}

TEST(AddExercise, DuplicateDoesNotIncreaseCount) {
    LiftTree log;
    log.addExercise("Squat");
    log.addExercise("Squat");
    EXPECT_EQ(1, log.exerciseCount());
}

TEST(AddExercise, StoresDistinctExercisesSeparately) {
    LiftTree log;
    log.addExercise("Squat");
    log.addExercise("Bench Press");
    EXPECT_EQ(2, log.exerciseCount());
}
