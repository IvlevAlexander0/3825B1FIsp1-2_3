#include "tstack.h"

#include <gtest/gtest.h>
#include <memory>
#include <string>

TEST(Stack, UsesLastInFirstOutOrder)
{
    TStack<std::string> stack;
    const std::string first = "first";
    EXPECT_TRUE(stack.Empty());
    EXPECT_EQ(stack.Size(), 0u);

    stack.Push(first);
    stack.Push("second");
    EXPECT_EQ(stack.Size(), 2u);
    const auto& view = stack;
    EXPECT_EQ(view.Top(), "second");
    stack.Top() = "changed";
    EXPECT_EQ(view.Top(), "changed");
    EXPECT_EQ(stack.Pop(), "changed");
    EXPECT_EQ(stack.Size(), 1u);
    EXPECT_EQ(view.Top(), first);
    EXPECT_EQ(stack.Pop(), first);
    EXPECT_TRUE(stack.Empty());
}

TEST(Stack, RejectsAccessAndRemovalWhenEmpty)
{
    TStack<int> stack;
    const auto& view = stack;
    EXPECT_THROW(stack.Top(), std::underflow_error);
    EXPECT_THROW(view.Top(), std::underflow_error);
    EXPECT_THROW(stack.Pop(), std::underflow_error);
    stack.Push(42);
    EXPECT_EQ(stack.Top(), 42);
}

TEST(Stack, GrowsAndAcceptsMoveOnlyValues)
{
    TStack<std::unique_ptr<int>> stack;
    for (int i = 0; i < 2048; ++i) {
        stack.Push(std::make_unique<int>(i));
    }
    for (int i = 2047; i >= 0; --i) {
        ASSERT_FALSE(stack.Empty());
        ASSERT_NE(stack.Top(), nullptr);
        ASSERT_EQ(*stack.Top(), i);
        auto value = stack.Pop();
        ASSERT_NE(value, nullptr);
        EXPECT_EQ(*value, i);
    }
    EXPECT_TRUE(stack.Empty());
}
