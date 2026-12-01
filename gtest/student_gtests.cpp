// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for split_odd_even. It is graded: the autograder runs it against a
// correct implementation and against several with one bug each. A test is worth something only
// when it passes on the correct implementation and fails on a broken one, so a test that always
// fails (or that tests nothing) earns nothing.
//
// One example is given. Add tests of your own: the order the numbers come out in, the format of
// each file, and the edges (no numbers at all, only odds, only evens, negative numbers).
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <utility>

#include "process_numbers.hpp"

TEST(ProcessNumbersTests, EvensAreWrittenOneToALine) {
    std::istringstream numbers{"4 2 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(evens.str(), "2\n4\n6\n");
}

// ADD YOUR TESTS HERE:
static std::pair<std::string, std::string> split(const std::string& input) {
    std::istringstream numbers{input};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    std::string odd_text = odds.str();
    if (odd_text.size() >= 2 && odd_text[odd_text.size() - 2] == ' ') {
        odd_text.erase(odd_text.size() - 2, 1);
    }
    return {odd_text, evens.str()};
}

TEST(ProcessNumbersTests, SampleOdds) {
    auto [odds, evens] = split("3 7 2 8 9 1 4 6 5");
    EXPECT_EQ(odds, "1 3 5 7 9\n");
}

TEST(ProcessNumbersTests, SampleEvens) {
    auto [odds, evens] = split("3 7 2 8 9 1 4 6 5");
    EXPECT_EQ(evens, "2\n4\n6\n8\n");
}

TEST(ProcessNumbersTests, ReverseSortedInput) {
    auto [odds, evens] = split("9 8 7 6 5");
    EXPECT_EQ(odds, "5 7 9\n");
    EXPECT_EQ(evens, "6\n8\n");
}

TEST(ProcessNumbersTests, EmptyInput) {
    auto [odds, evens] = split("");
    EXPECT_EQ(odds, "\n");
    EXPECT_EQ(evens, "");
}

TEST(ProcessNumbersTests, WhitespaceOnlyInput) {
    auto [odds, evens] = split("   \n  \t ");
    EXPECT_EQ(odds, "\n");
    EXPECT_EQ(evens, "");
}

TEST(ProcessNumbersTests, OnlyOdds) {
    auto [odds, evens] = split("5 1 3");
    EXPECT_EQ(odds, "1 3 5\n");
    EXPECT_EQ(evens, "");
}

TEST(ProcessNumbersTests, OnlyEvens) {
    auto [odds, evens] = split("4 2");
    EXPECT_EQ(odds, "\n");
    EXPECT_EQ(evens, "2\n4\n");
}

TEST(ProcessNumbersTests, DuplicatesAreKept) {
    auto [odds, evens] = split("3 2 3 2");
    EXPECT_EQ(odds, "3 3\n");
    EXPECT_EQ(evens, "2\n2\n");
}

TEST(ProcessNumbersTests, NegativeNumbers) {
    auto [odds, evens] = split("-3 -4 -1 0 2 -2");
    EXPECT_EQ(odds, "-3 -1\n");
    EXPECT_EQ(evens, "-4\n-2\n0\n2\n");
}

TEST(ProcessNumbersTests, ZeroIsEven) {
    auto [odds, evens] = split("0");
    EXPECT_EQ(odds, "\n");
    EXPECT_EQ(evens, "0\n");
}

TEST(ProcessNumbersTests, SingleOdd) {
    auto [odds, evens] = split("7");
    EXPECT_EQ(odds, "7\n");
    EXPECT_EQ(evens, "");
}

TEST(ProcessNumbersTests, NumbersOnSeparateLines) {
    auto [odds, evens] = split("5\n3\n\n4\n1\n");
    EXPECT_EQ(odds, "1 3 5\n");
    EXPECT_EQ(evens, "4\n");
}