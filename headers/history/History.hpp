#ifndef OOP2_PROJEKAT_HISTORY_HPP
#define OOP2_PROJEKAT_HISTORY_HPP

#include <memory>
#include <ostream>

#include "history/RingBuffer.hpp"

class History {
public:
    explicit History(int capacity);

    void execute(std::unique_ptr<Transformation> item, Image& image);
    void undo(Image& image);
    void redo(Image& image);
    void print(std::ostream& out) const;

private:
    RingBuffer buffer_;
    int undoneCount_ = 0;
};

#endif //OOP2_PROJEKAT_HISTORY_HPP