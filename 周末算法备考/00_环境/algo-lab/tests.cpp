#include <gtest/gtest.h>
#include <sstream>
#include <string>

void solve(std::istream& in, std::ostream& out);

static std::string run(const std::string& data) {
    std::istringstream in(data);
    std::ostringstream out;
    solve(in, out);
    return out.str();
}

TEST(LongestSum, StartsInMiddle) {
    EXPECT_EQ("3\n", run("4 2\n1 -1 1 2\n"));
}

TEST(LongestSum, KeepsFirstPrefix) {
    EXPECT_EQ("2\n", run("2 0\n0 0\n"));
}

TEST(LongestSum, AtElementLimit) {
    EXPECT_EQ("3\n", run("3 300\n100 100 100\n"));
}

TEST(LongestSum, NoSolution) {
    EXPECT_EQ("0\n", run("3 0\n1 2 3\n"));
}
