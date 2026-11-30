#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

TEST(Structure, NewTreeIsEmpty) {
    LiftTree log;
    EXPECT_TRUE(log.isEmpty());
}

TEST(Structure, NewTreeHasNoExercises) {
    LiftTree log;
    EXPECT_EQ(0, log.exerciseCount());
}
