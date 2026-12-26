//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#ifndef OOP2_PROJEKAT_RINGBUFFER_HPP
#define OOP2_PROJEKAT_RINGBUFFER_HPP
#include <memory>

#include "RingBufferIterator.hpp"
#include "transformation/Transformation.hpp"


class RingBuffer {
public:
    static constexpr int MIN_CAPACITY = 1;
    static constexpr int MAX_CAPACITY = 50;

    explicit RingBuffer(int capacity);

    // nema kopiranja
    RingBuffer(const RingBuffer&) = delete;
    RingBuffer& operator=(const RingBuffer&) = delete;

    void push(std::unique_ptr<Transformation> item);
    void popBack();
    void clear();

    Transformation& operator[](int index);
    const Transformation& operator[](int index) const;

    int size() const;
    int capacity() const;

    RingBufferIterator begin() const;
    RingBufferIterator end() const;

private:
    // Pretvara logicki indeks u fizicku poziciju u vektoru.
    int physical(int index) const;

    std::vector<std::unique_ptr<Transformation>> slots_;
    int head_ = 0;  // najstariji element
    int size_ = 0;
};

#endif //OOP2_PROJEKAT_RINGBUFFER_HPP
