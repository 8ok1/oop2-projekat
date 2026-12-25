#include "../../headers/image/Image.hpp"

#include <cassert>
#include <stdexcept>

Image::Image(int width, int height)
    :width_(width), height_(height){
    if (width < MIN_DIMENSION or width > MAX_DIMENSION or height < MIN_DIMENSION or height > MAX_DIMENSION)
        throw std::invalid_argument ("Dimenzije moraju biti izmedju 1 i 512");
    pixels_.resize(width_ * height_);

}

int Image::width() const { return width_; }
int Image::height() const { return height_; }

Image::Pixel& Image::operator()(int x, int y) {
    assert(x >= 0 && x < width_ && y >= 0 && y < height_);
    return pixels_[y * width_ + x];
}

Image::Pixel Image::operator()(int x, int y) const {
    assert(x >= 0 && x < width_ && y >= 0 && y < height_);
    return pixels_[y * width_ + x];
}

std::vector<Image::Pixel>& Image::pixels() { return pixels_; }
const std::vector<Image::Pixel>& Image::pixels() const { return pixels_; }

