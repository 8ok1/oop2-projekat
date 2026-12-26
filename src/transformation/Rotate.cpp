//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#include "../headers/transformation/Rotate.hpp"

Rotate::Rotate(Direction direction): direction_(direction) {}

void Rotate::rotate(Image& image, Direction direction) {
    const int width = image.width();
    const int height = image.height();
    Image result(height, width);  // dimenzije se menjaju

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (direction == Direction::CW) {
                result(height - 1 - y, x) = image(x, y);
            } else {
                result(y, width - 1 - x) = image(x, y);
            }
        }
    }
    image = result;
}

void Rotate::apply(Image& image) {
    rotate(image, direction_);
}

void Rotate::undo(Image& image) {
    rotate(image, direction_ == Direction::CW ? Direction::CCW : Direction::CW);
}

void Rotate::redo(Image& image) {
    apply(image);
}

std::string Rotate::describe() const {
    return direction_ == Direction::CW ? "ROTATE_CW" : "ROTATE_CCW";
}