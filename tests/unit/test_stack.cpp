#include <gtest/gtest.h>
#include "stack/Stack.h"

TEST(StackUnit, PushTop) {
    Stack<int> s;   // ← Stack<int> specify केला
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.top(), 2);
}

TEST(StackUnit, EmptyThrows) {
    Stack<int> s;   // ← Stack<int> specify केला
    EXPECT_THROW(s.top(), std::runtime_error);
    EXPECT_THROW(s.pop(), std::runtime_error);
}