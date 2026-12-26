//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#include "../headers/transformation/Invert.hpp"
#include <algorithm>

void Invert::apply(Image& image) {
    auto& pixels = image.pixels();
    std::transform(pixels.begin(), pixels.end(), pixels.begin(),
        [](Image::Pixel p) {
            return static_cast<Image::Pixel>(MAX_PIXEL - p);
        });
}


// Negativ negativa je pocetna slika
void Invert::undo(Image& image) {
    apply((image));
}

void Invert::redo(Image& image) {
    apply((image));
}

std::string Invert::describe() const {
    return "INVERT";
}