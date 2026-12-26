#include "history/RingBuffer.hpp"

#include <cassert>
#include <stdexcept>
#include <utility>

RingBuffer::RingBuffer(int capacity) {
    if (capacity < MIN_CAPACITY || capacity > MAX_CAPACITY) {
        throw std::invalid_argument("Kapacitet bafera mora biti od 1 do 50.");
    }
    slots_.resize(capacity);
}

void RingBuffer::push(std::unique_ptr<Transformation> item) {
    assert(item != nullptr);
    if (size_ == capacity()) {
        // Novi element dolazi na mesto najstarijeg, unique_ptr brise stari
        slots_[head_] = std::move(item);
        head_ = physical(1);
    } else {
        slots_[physical(size_)] = std::move(item);
        ++size_;
    }
}

void RingBuffer::popBack() {
    if (size_ == 0) {
        return;
    }
    slots_[physical(size_ - 1)].reset();
    --size_;
}

void RingBuffer::clear() {
    while (size_ > 0) {
        popBack();
    }
    head_ = 0;
}

Transformation& RingBuffer::operator[](int index) {
    assert(index >= 0 && index < size_);
    return *slots_[physical(index)];
}

const Transformation& RingBuffer::operator[](int index) const {
    assert(index >= 0 && index < size_);
    return *slots_[physical(index)];
}

int RingBuffer::size() const {
    return size_;
}

int RingBuffer::capacity() const {
    return static_cast<int>(slots_.size());
}

RingBufferIterator RingBuffer::begin() const {
    return RingBufferIterator(*this, 0);
}

RingBufferIterator RingBuffer::end() const {
    return RingBufferIterator(*this, size_);
}

int RingBuffer::physical(int index) const {
    return (head_ + index) % capacity();
}