//
// Created by Bogdan Markovic on 25. 12. 2026..
//
#include <algorithm>
#include "../headers/transformation/Brightness.hpp"

Brightness::Brightness(int delta): delta_(delta) {
    if (delta < MIN_DELTA || delta > MAX_DELTA) {
        throw std::invalid_argument("BRIGHTNESS mora biti od -255 do 255.");
    }
}

void Brightness::apply(Image& image) {
    auto& pixels = image.pixels();
    prevoius_ = pixels;
    std::transform(pixels.begin(), pixels.end(), pixels.begin(),
                  [this](Image::Pixel p) {
                      return static_cast<Image::Pixel>(
                          std::clamp(p + delta_, MIN_PIXEL, MAX_PIXEL));
                  });
}

void Brightness::undo(Image& image) {
    image.pixels() = prevoius_;
}

void Brightness::redo(Image& image) {
    apply(image);
}

std::string Brightness::describe() const {
    return "BRIGHTNESS " + std::to_string(delta_);
}