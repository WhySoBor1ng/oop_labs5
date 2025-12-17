#include <gtest/gtest.h>
#include "dynamic_array.h"
#include "allocator.h"
#include <stdexcept>
#include <string>
#include <vector>

// ============================================================================
// DynamicArray Basic Operations Tests
// ============================================================================

class DynamicArrayTest : public ::testing::Test {
protected:
    DynamicBlockResource resource;
    DynamicArray<int> array;

    DynamicArrayTest()
        : resource(65536),
          array(&resource)
    {}

    ~DynamicArrayTest() = default;
};

TEST_F(DynamicArrayTest, EmptyArrayInitialization) {
    EXPECT_TRUE(array.empty());
    EXPECT_EQ(array.size(), 0u);
    EXPECT_EQ(array.capacity(), 0u);
}

TEST_F(DynamicArrayTest, ResizeDefaultValues) {
    array.resize(5);

    EXPECT_FALSE(array.empty());
    EXPECT_EQ(array.size(), 5u);
    EXPECT_GE(array.capacity(), 5u);

    for (size_t i = 0; i < array.size(); ++i) {
        (void)array[i];
    }
}

TEST_F(DynamicArrayTest, ResizeWithValue) {
    array.resize(4, 42);

    EXPECT_EQ(array.size(), 4u);
    for (size_t i = 0; i < array.size(); ++i) {
        EXPECT_EQ(array[i], 42);
    }
}

TEST_F(DynamicArrayTest, PushBackSingleElement) {
    array.push_back(10);

    EXPECT_FALSE(array.empty());
    EXPECT_EQ(array.size(), 1u);
    EXPECT_GE(array.capacity(), 1u);
    EXPECT_EQ(array[0], 10);
    EXPECT_EQ(array.front(), 10);
    EXPECT_EQ(array.back(), 10);
}

TEST_F(DynamicArrayTest, PushBackMultipleElements) {
    for (int i = 0; i < 5; ++i) {
        array.push_back(i * 10);
    }

    EXPECT_EQ(array.size(), 5u);
    EXPECT_GE(array.capacity(), 5u);
    EXPECT_EQ(array.front(), 0);
    EXPECT_EQ(array.back(), 40);

    for (size_t i = 0; i < array.size(); ++i) {
        EXPECT_EQ(array[i], static_cast<int>(i * 10));
    }
}

TEST_F(DynamicArrayTest, PopBackSingleElement) {
    array.push_back(42);
    array.pop_back();

    EXPECT_TRUE(array.empty());
    EXPECT_EQ(array.size(), 0u);
}

TEST_F(DynamicArrayTest, PopBackMultipleElements) {
    array.push_back(1);
    array.push_back(2);
    array.push_back(3);

    EXPECT_EQ(array.size(), 3u);
    EXPECT_EQ(array.back(), 3);

    array.pop_back();
    EXPECT_EQ(array.size(), 2u);
    EXPECT_EQ(array.back(), 2);

    array.pop_back();
    EXPECT_EQ(array.size(), 1u);
    EXPECT_EQ(array.back(), 1);

    array.pop_back();
    EXPECT_TRUE(array.empty());
}

TEST_F(DynamicArrayTest, PopBackOnEmptyThrows) {
    EXPECT_THROW(array.pop_back(), std::out_of_range);
}

TEST_F(DynamicArrayTest, ClearArray) {
    for (int i = 0; i < 5; ++i) {
        array.push_back(i);
    }

    array.clear();
    EXPECT_TRUE(array.empty());
    EXPECT_EQ(array.size(), 0u);
    EXPECT_EQ(array.capacity(), 0u);
}

// ============================================================================
// Element Access Tests
// ============================================================================

TEST_F(DynamicArrayTest, OperatorIndexAccess) {
    for (int i = 0; i < 5; ++i) {
        array.push_back(i * 2);
    }

    for (size_t i = 0; i < array.size(); ++i) {
        EXPECT_EQ(array[i], static_cast<int>(i * 2));
    }

    array[0] = 100;
    EXPECT_EQ(array[0], 100);
}

TEST_F(DynamicArrayTest, AtBoundsChecking) {
    array.resize(3, 5);

    EXPECT_NO_THROW(array.at(0));
    EXPECT_NO_THROW(array.at(2));
    EXPECT_THROW(array.at(3), std::out_of_range);
}

TEST_F(DynamicArrayTest, FrontBackAccess) {
    array.push_back(5);
    array.push_back(10);
    array.push_back(15);

    EXPECT_EQ(array.front(), 5);
    EXPECT_EQ(array.back(), 15);

    array.front() = 100;
    array.back() = 200;

    EXPECT_EQ(array.front(), 100);
    EXPECT_EQ(array.back(), 200);
}

TEST_F(DynamicArrayTest, FrontBackOnEmptyThrows) {
    EXPECT_THROW(array.front(), std::out_of_range);
    EXPECT_THROW(array.back(), std::out_of_range);
}

// ============================================================================
// Iterator Tests
// ============================================================================

TEST_F(DynamicArrayTest, IteratorBeginEndOnEmpty) {
    auto begin = array.begin();
    auto end = array.end();
    EXPECT_EQ(begin.m_ptr, end.m_ptr);
}

TEST_F(DynamicArrayTest, IteratorTraversal) {
    array.push_back(1);
    array.push_back(2);
    array.push_back(3);

    std::vector<int> values;
    for (auto it = array.begin(); it != array.end(); ++it) {
        values.push_back(*it);
    }

    std::vector<int> expected = {1, 2, 3};
    EXPECT_EQ(values, expected);
}

TEST_F(DynamicArrayTest, RangeBasedForLoop) {
    array.push_back(1);
    array.push_back(2);
    array.push_back(3);

    std::vector<int> values;
    for (int v : array) {
        values.push_back(v);
    }

    std::vector<int> expected = {1, 2, 3};
    EXPECT_EQ(values, expected);
}

TEST_F(DynamicArrayTest, IteratorRandomAccessOperations) {
    for (int i = 0; i < 5; ++i) {
        array.push_back(i);
    }

    auto it = array.begin();
    EXPECT_EQ(*it, 0);
    EXPECT_EQ(it[0], 0);
    EXPECT_EQ(it[1], 1);

    it += 2;
    EXPECT_EQ(*it, 2);

    auto it2 = it + 2;
    EXPECT_EQ(*it2, 4);
    EXPECT_EQ(it2 - it, 2);

    --it2;
    EXPECT_EQ(*it2, 3);
}

TEST_F(DynamicArrayTest, IteratorComparison) {
    array.push_back(10);
    array.push_back(20);

    auto it1 = array.begin();
    auto it2 = array.begin();
    EXPECT_TRUE(it1 == it2);

    ++it2;
    EXPECT_TRUE(it1 != it2);
    EXPECT_TRUE(it1 < it2);
    EXPECT_TRUE(it2 > it1);
}

// ============================================================================
// Different Data Types Tests
// ============================================================================

TEST_F(DynamicArrayTest, DoubleValues) {
    DynamicArray<double> arr(&resource);

    arr.push_back(1.1);
    arr.push_back(2.2);
    arr.push_back(3.3);

    EXPECT_EQ(arr.size(), 3u);
    EXPECT_DOUBLE_EQ(arr.front(), 1.1);
    EXPECT_DOUBLE_EQ(arr.back(), 3.3);

    arr.pop_back();
    EXPECT_DOUBLE_EQ(arr.back(), 2.2);
}

TEST_F(DynamicArrayTest, StringValues) {
    DynamicArray<std::string> arr(&resource);

    arr.push_back("hello");
    arr.push_back("world");

    EXPECT_EQ(arr.size(), 2u);
    EXPECT_EQ(arr.front(), "hello");
    EXPECT_EQ(arr.back(), "world");
}

// ============================================================================
// Integration / Stress Tests
// ============================================================================

TEST_F(DynamicArrayTest, PushPopSequence) {
    for (int i = 0; i < 100; ++i) {
        array.push_back(i);
    }

    EXPECT_EQ(array.size(), 100u);

    for (int i = 99; i >= 0; --i) {
        EXPECT_EQ(array.back(), i);
        array.pop_back();
    }

    EXPECT_TRUE(array.empty());
}

TEST_F(DynamicArrayTest, MixedOperations) {
    array.push_back(1);
    EXPECT_EQ(array.size(), 1u);

    array.push_back(2);
    EXPECT_EQ(array.size(), 2u);

    array.pop_back();
    EXPECT_EQ(array.back(), 1);
    EXPECT_EQ(array.size(), 1u);

    array.push_back(3);
    array.push_back(4);
    EXPECT_EQ(array.size(), 3u);

    array.clear();
    EXPECT_TRUE(array.empty());
}

// ============================================================================
// Memory Resource Interaction Tests
// ============================================================================

class DynamicArrayMemoryTest : public ::testing::Test {
protected:
    DynamicBlockResource resource;

    DynamicArrayMemoryTest()
        : resource(1024)
    {}
};

TEST_F(DynamicArrayMemoryTest, MultipleArraysWithSameResource) {
    DynamicArray<int> arr1(&resource);
    DynamicArray<std::string> arr2(&resource);

    arr1.push_back(10);
    arr1.push_back(20);

    arr2.push_back("hello");
    arr2.push_back("world");

    EXPECT_EQ(arr1.size(), 2u);
    EXPECT_EQ(arr2.size(), 2u);
    EXPECT_EQ(arr1.front(), 10);
    EXPECT_EQ(arr2.front(), "hello");
}

// ============================================================================
// Edge Case Tests
// ============================================================================

TEST_F(DynamicArrayTest, SingleElementOperations) {
    array.push_back(42);
    EXPECT_EQ(array.front(), 42);
    EXPECT_EQ(array.back(), 42);
    EXPECT_EQ(array.size(), 1u);
    EXPECT_FALSE(array.empty());

    array.pop_back();
    EXPECT_TRUE(array.empty());
}

TEST_F(DynamicArrayTest, RepeatedValues) {
    for (int i = 0; i < 10; ++i) {
        array.push_back(42);
    }

    EXPECT_EQ(array.size(), 10u);
    for (int v : array) {
        EXPECT_EQ(v, 42);
    }
}

TEST_F(DynamicArrayTest, NegativeAndZeroValues) {
    array.push_back(0);
    array.push_back(-100);
    array.push_back(-1);

    EXPECT_EQ(array[0], 0);
    EXPECT_EQ(array[1], -100);
    EXPECT_EQ(array[2], -1);
}

// ============================================================================
// Exception Safety Tests
// ============================================================================

class ThrowingObject {
public:
    static bool should_throw;

    ThrowingObject() {
        if (should_throw) {
            throw std::runtime_error("ThrowingObject default ctor");
        }
    }

    ThrowingObject(const ThrowingObject&) {
        if (should_throw) {
            throw std::runtime_error("ThrowingObject copy ctor");
        }
    }

    ~ThrowingObject() noexcept = default;
};

bool ThrowingObject::should_throw = false;

TEST_F(DynamicArrayTest, ExceptionSafetyOnPushBack) {
    DynamicArray<ThrowingObject> arr(&resource);

    ThrowingObject::should_throw = true;
    EXPECT_THROW(arr.push_back(ThrowingObject()), std::runtime_error);
    EXPECT_TRUE(arr.empty());

    ThrowingObject::should_throw = false;
}
