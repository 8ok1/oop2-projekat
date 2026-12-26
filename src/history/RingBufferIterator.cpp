//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#include "../headers/history/RingBufferIterator.hpp"

#include "history/RingBuffer.hpp"

RingBufferIterator::RingBufferIterator(const RingBuffer& buffer, int index)
    : buffer_(&buffer), index_(index) {}

const Transformation& RingBufferIterator::operator*() const {
    return (*buffer_)[index_];
}

RingBufferIterator& RingBufferIterator::operator++() {
    ++index_;
    return *this;
}

RingBufferIterator RingBufferIterator::operator++(int) {
    RingBufferIterator old = *this;
    ++index_;
    return old;
}

bool RingBufferIterator::operator==(const RingBufferIterator& other) const {
    return buffer_ == other.buffer_ && index_ == other.index_;
}

bool RingBufferIterator::operator!=(const RingBufferIterator& other) const {
    return !(*this == other);
}