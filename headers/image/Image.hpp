#ifndef OOP2_PROJEKAT_IMAGE_HPP
#define OOP2_PROJEKAT_IMAGE_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

class Image {
public:
    using Pixel = std::uint8_t;

    static constexpr int MIN_DIMENSION = 1;
    static constexpr int MAX_DIMENSION = 512;

    Image(int width, int height);

    int width() const;
    int height() const;

    Pixel& operator()(int x, int y);
    Pixel operator()(int x, int y) const;

    // Izlozeno zbog STL algoritama i blok citanja/upisa.
    // Velicina vektora mora ostati width * height.
    std::vector<Pixel>& pixels();
    const std::vector<Pixel>& pixels() const;
private:
    int width_;
    int height_;
    std::vector<Pixel> pixels_;
};

#endif //OOP2_PROJEKAT_IMAGE_HPP
