//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#include "../headers/history/History.hpp"


History::History(int capacity): buffer_(capacity) {}

void History::execute(std::unique_ptr<Transformation> item, Image &image) {
    item -> apply(image);

    while (undoneCount_ > 0){
        buffer_.popBack();
        undoneCount_--;
    }
    buffer_.push(std::move(item));
}

void History::undo(Image &image) {
    if (undoneCount_ == buffer_.size()) {
        return;  // nema sta da se ponisti
    }
    buffer_[buffer_.size() - 1 - undoneCount_].undo(image);
    ++undoneCount_;
}

void History::redo(Image& image) {
    if (undoneCount_ == 0) {
        return;  // nema sta da se ponovi
    }
    buffer_[buffer_.size() - undoneCount_].redo(image);
    --undoneCount_;
}

void History::print(std::ostream& out) const {
    if (buffer_.size() == 0) {
        out << "HISTORY EMPTY\n";
        return;
    }

    // Ponistene izmene su poslednjih undoneCount_ elemenata.
    const int firstUndone = buffer_.size() - undoneCount_;
    int index = 0;
    for (const Transformation& item : buffer_) {
        out << index + 1 << ". " << item.describe();
        if (index >= firstUndone) {
            out << " (UNDONE)";
        }
        out << '\n';
        ++index;
    }
}
