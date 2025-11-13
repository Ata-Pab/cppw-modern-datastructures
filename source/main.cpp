#include "mcds/ring_buffer.hpp"
#include <iostream>

int main()
{
    mcds::RingBuffer<int, 5> rb;

    rb.push_back(1);
    rb.push_back(2);
    rb.push_back(3);

    std::cout << "Front: " << rb.front() << "\n";
    rb.pop_front();
    rb.push_back(4);

    for (auto &v : rb)
        std::cout << v << " ";
}
