//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#ifndef OOP2_PROJEKAT_RINGBUFFERITERATOR_HPP
#define OOP2_PROJEKAT_RINGBUFFERITERATOR_HPP
#include "transformation/Transformation.hpp"

class RingBuffer;  // unapred deklarisano, da zaglavlja ne ukljucuju jedno drugo

class RingBufferIterator {
public:
    RingBufferIterator(const RingBuffer& buffer, int index);

    const Transformation& operator*() const;
    RingBufferIterator& operator++();    // prefiksni
    RingBufferIterator operator++(int);  // postfiksni
    bool operator==(const RingBufferIterator& other) const;
    bool operator!=(const RingBufferIterator& other) const;

private:
    const RingBuffer* buffer_;
    int index_;
};


#endif //OOP2_PROJEKAT_RINGBUFFERITERATOR_HPP
