#include <gtest/gtest.h>
#include "../code/LiftTree.hpp"

TEST(LoadFromCSV, MissingFileLoadsNothing) {
    LiftTree log;
    EXPECT_EQ(0, log.loadFromCSV("../tests/fixtures/does_not_exist.csv"));
}

TEST(LoadFromCSV, MissingFileLeavesTreeEmpty) {
    LiftTree log;
    log.loadFromCSV("../tests/fixtures/does_not_exist.csv");
    EXPECT_TRUE(log.isEmpty());
}

TEST(LoadFromCSV, ReturnsNumberOfRowsLoaded) {
    LiftTree log;
    EXPECT_EQ(3, log.loadFromCSV("../tests/fixtures/small.csv"));
}

TEST(LoadFromCSV, SkipsTheHeaderRow) {
    LiftTree log;
    log.loadFromCSV("../tests/fixtures/small.csv");
    EXPECT_EQ(nullptr, log.findExercise("exercise"));
}

TEST(LoadFromCSV, GroupsRowsByExercise) {
    LiftTree log;
    log.loadFromCSV("../tests/fixtures/small.csv");
    EXPECT_EQ(2, log.exerciseCount());
}

TEST(LoadFromCSV, CollectsRepeatedExerciseIntoOneNode) {
    LiftTree log;
    log.loadFromCSV("../tests/fixtures/small.csv");
    EXPECT_EQ(2u, log.findExercise("Squat")->sets.size());
}

TEST(LoadFromCSV, SkipsRowWithNonNumericWeight) {
    LiftTree log;
    log.loadFromCSV("../tests/fixtures/malformed.csv");
    EXPECT_EQ(1u, log.findExercise("Squat")->sets.size());
}

TEST(LoadFromCSV, SkipsRowWithTooFewFields) {
    LiftTree log;
    EXPECT_EQ(2, log.loadFromCSV("../tests/fixtures/malformed.csv"));
}

TEST(LoadFromCSV, KeepsLoadingAfterABadRow) {
    LiftTree log;
    log.loadFromCSV("../tests/fixtures/malformed.csv");
    EXPECT_NE(nullptr, log.findExercise("Bench Press"));
}

TEST(LoadFromCSV, LoadsTheSuppliedDataSet) {
    LiftTree log;
    EXPECT_EQ(39, log.loadFromCSV("../data/lifting_log.csv"));
}

TEST(LoadFromCSV, SuppliedDataSetHasNineExercises) {
    LiftTree log;
    log.loadFromCSV("../data/lifting_log.csv");
    EXPECT_EQ(9, log.exerciseCount());
}
