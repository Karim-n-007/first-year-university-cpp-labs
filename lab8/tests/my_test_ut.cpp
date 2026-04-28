#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sstream>
#include <vector>
#include "processing.h"

TEST(SplitTest, ConsecutiveDelimiters) {
    std::vector<std::stringstream> files(1);
    files[0] << "hello||world|||done";

    auto result = AsDataFlow(files)
        | Split("|")
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello", "", "world", "", "done"));
}

TEST(SplitTest, EmptyInput) {
    std::vector<std::stringstream> files(0);

    auto result = AsDataFlow(files)
        | Split("|")
        | AsVector();

    ASSERT_TRUE(result.empty());
}

TEST(SplitTest, NoDelimiterInText) {
    std::vector<std::stringstream> files(1);

    files[0] << "hello world done";
    auto result = AsDataFlow(files)
        | Split("|")
        | AsVector();
    ASSERT_THAT(result, testing::ElementsAre("hello world done"));
}

TEST(SplitTest, MultipleFilesWithDelimiters) {
    std::vector<std::stringstream> files(2);
    files[0] << "token1|token2";
    files[1] << "|token3|";


    auto result = AsDataFlow(files)
        | Split("|")
        | AsVector();

    ASSERT_THAT(result, testing::ElementsAre("token1", "token2", "", "token3", ""));
}
