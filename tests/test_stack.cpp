// Copyright 2025 Marina U.

#include <gtest/gtest.h>
#include "../lib_stack/stack.h"

TEST(TestStackLib, can_create_with_init_constructor) {
    // Arrange & Act & Assert
    ASSERT_NO_THROW(Stack<int> s(10));
}
