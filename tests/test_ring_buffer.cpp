#include <gtest/gtest.h>
#include "mcds/ring_buffer.hpp"

using namespace mcds;

TEST(RingBufferTest, InitiallyEmpty)
{
    RingBuffer<int, 4> rb;
    EXPECT_TRUE(rb.empty());
    EXPECT_FALSE(rb.full());
    EXPECT_EQ(rb.size(), 0);
    EXPECT_EQ(rb.capacity(), 4);
}

TEST(RingBufferTest, PushAndPop)
{
    RingBuffer<int, 4> rb;
    rb.push_back(10);
    rb.push_back(20);
    EXPECT_EQ(rb.size(), 2);
    EXPECT_EQ(rb.front(), 10);
    EXPECT_EQ(rb.back(), 20);

    rb.pop_front();
    EXPECT_EQ(rb.front(), 20);
    EXPECT_EQ(rb.size(), 1);
}

TEST(RingBufferTest, OverfillThrows)
{
    RingBuffer<int, 2> rb;
    rb.push_back(1);
    rb.push_back(2);
    EXPECT_THROW(rb.push_back(3), std::overflow_error);
}

TEST(RingBufferTest, UnderflowThrows)
{
    RingBuffer<int, 3> rb;
    EXPECT_THROW(rb.pop_front(), std::underflow_error);
}

TEST(RingBufferTest, WrapAroundWorks)
{
    RingBuffer<int, 3> rb;
    rb.push_back(1);
    rb.push_back(2);
    rb.push_back(3);
    rb.pop_front();  // remove 1
    rb.push_back(4); // wrap around

    EXPECT_EQ(rb.front(), 2);
    EXPECT_EQ(rb.back(), 4);
    EXPECT_EQ(rb.size(), 3);

    std::vector<int> values;
    for (auto v : rb)
        values.push_back(v);
    EXPECT_EQ(values, (std::vector<int>{2, 3, 4}));
}

TEST(RingBufferTest, ClearResetsState)
{
    RingBuffer<int, 4> rb;
    rb.push_back(42);
    rb.push_back(43);
    rb.clear();
    EXPECT_TRUE(rb.empty());
    EXPECT_EQ(rb.size(), 0);
    EXPECT_THROW(rb.front(), std::underflow_error);
}

TEST(RingBufferTest, IteratorTraversal)
{
    RingBuffer<int, 5> rb;
    rb.push_back(1);
    rb.push_back(2);
    rb.push_back(3);

    int sum = 0;
    for (auto val : rb)
        sum += val;

    EXPECT_EQ(sum, 6);
}

TEST(RingBufferTest, SupportsMoveSemantics)
{
    RingBuffer<std::string, 3> rb;
    std::string hello = "hello";
    rb.push_back(std::move(hello));
    EXPECT_TRUE(hello.empty());
    EXPECT_EQ(rb.front(), "hello");
}
