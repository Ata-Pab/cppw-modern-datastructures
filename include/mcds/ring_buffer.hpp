#pragma once /* Compile Performance Optimization – https://en.wikipedia.org/wiki/Pragma_once */
#include <array>
#include <cstddef>
#include <iterator>
#include <stdexcept>

namespace mcds
{
    template <typename T, std::size_t Capacity>
    /* Static RingBuffer – The capacity is compile-time fixed */
    class RingBuffer
    {
        static_assert(Capacity > 0, "Capacity must be greater than zero.");

    public:
        using value_type = T;
        using size_type = std::size_t;
        using reference = value_type &;
        using const_reference = const value_type &;

    private:
        std::array<T, Capacity> buffer_{}; /* Create compile-time-sized storage for up to Capacity elements of type T */
        size_type head_{0};                /* r_head is the index of the next element to read/pop (the front) */
        size_type tail_{0};                /* r_tail is the index where the next push/store will write (the back) */
        size_type size_{0};                /* stores the current number of elements in the buffer */

    public:
        /* Use constexpr for compile-time evaluation and type safety.
        The compiler can compute the result before the program runs.
        Useful for optimization, template parameters, array sizes, and more. */
        constexpr RingBuffer() = default;
        constexpr ~RingBuffer() = default; /* C++20 only. A constexpr destructor in C++17 will cause compilation errors */

        /* Use noexcept to tell the compiler: This function is guaranteed not to throw any exceptions – Optimizaiton */
        constexpr bool empty() const noexcept { return size_ == 0; }
        constexpr bool full() const noexcept { return size_ == Capacity; }
        constexpr size_type size() const noexcept { return size_; }
        constexpr size_type capacity() const noexcept { return Capacity; }

        constexpr void clear() noexcept
        {
            head_ = tail_ = size_ = 0;
        }

        /* Accept lvalue (value with address) or rvalue bound to a const reference */
        constexpr void push_back(const T &item)
        {
            if (full())
                throw std::overflow_error("RingBuffer is full!");

            buffer_[tail_] = item; /* Copy-assigned */
            tail_ = (tail_ + 1) % Capacity;
            /* Note: post-increment (size_++) usually requires making a copy of the
            original object to return the old value, so it can be more expensive.
            Pre-increment avoids that extra copy and is therefore the recommended
            default for non-primitive types.*/
            ++size_;
        }

        /* Accept rvalue */
        constexpr void push_back(T &&item)
        {
            if (full())
                throw std::overflow_error("RingBuffer is full!");

            buffer_[tail_] = std::move(item); /* Move-assigned */
            tail_ = (tail_ + 1) % Capacity;
            ++size_;
        }

        constexpr void pop_front()
        {
            if (empty())
                throw std::underflow_error("RingBuffer is empty!");

            head_ = (head_ + 1) % Capacity;
            --size_;
        }

        /* Called on non-const RingBuffer instances. Returns a mutable reference
        (value_type& or T&) – allowing callers to read and modify the front element
        */
        constexpr reference front()
        {
            if (empty())
                throw std::underflow_error("RingBuffer is empty!");
            return buffer_[head_];
        }

        /* Returns a const_reference (const value_type& or const T&), allowing callers
        only to read the front element */
        constexpr const_reference front() const
        {
            if (empty())
                throw std::underflow_error("RingBuffer is empty!");
            return buffer_[head_];
        }

        constexpr reference back()
        {
            if (empty())
                throw std::underflow_error("RingBuffer is empty!");
            size_type idx = (tail_ + Capacity - 1) % Capacity;
            return buffer_[idx];
        }

        constexpr const_reference back() const
        {
            if (empty())
                throw std::underflow_error("RingBuffer is empty!");
            size_type idx = (tail_ + Capacity - 1) % Capacity;
            return buffer_[idx];
        }

        class Iterator
        {
        private:
            RingBuffer *parent_;
            size_type index_;

        public:
            /* Create aliases for Iterator */
            using iterator_category = std::forward_iterator_tag;
            using value_type = T;
            using difference_type = std::ptrdiff_t;
            using pointer = T *;
            using reference = T &;

            constexpr Iterator(RingBuffer *parent, size_type index) : parent_(parent), index_(index) {}
            constexpr pointer operator->() { return &parent_->buffer_[index_]; } /* Member-access operator->: it->some_field */
            constexpr reference operator*() { return parent_->buffer_[index_]; } /* Dereference operator*: int val = *it; or *it = 42; */

            /* Pre-increment operator operator++
            Returns the updated iterator, not the old one
            */
            constexpr Iterator &operator++()
            {
                index_ = (index_ + 1) % Capacity;
                return *this; /* Return current Iterator object */
            }

            /* Post-increment operator operator++
            Returns a copy of the old iterator before incrementing
            */
            constexpr Iterator operator++(int)
            {
                Iterator old = *this;
                ++(*this);
                return old; // return the old copied value
            }

            /* Equality operator operator== */
            constexpr bool operator==(const Iterator &other) const
            {
                return parent_ == other.parent_ && index_ == other.index_;
            }

            /* Inequality operator operator!= */
            constexpr bool operator!=(const Iterator &other) const
            {
                return !(*this == other);
            }
        };

        constexpr Iterator begin()
        {
            return Iterator(this, head_);
        }

        constexpr Iterator end()
        {
            return Iterator(this, tail_);
            // return Iterator(this, (head_ + size_) % Capacity); /* Alternative way to calculate end index */
        }
    };

} /* namespace mcds */
