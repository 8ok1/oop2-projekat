#ifndef OOP2_PROJEKAT_BRIGHTNESS_HPP
#define OOP2_PROJEKAT_BRIGHTNESS_HPP
#include <string>

#include "Transformation.hpp"
#include "../image/Image.hpp"


class Brightness : public Transformation {
public:
    static constexpr int MIN_DELTA = -255;
    static constexpr int MAX_DELTA = 255;
    static constexpr int MIN_PIXEL = 0;
    static constexpr int MAX_PIXEL = 255;

    // baca invalid argument
    explicit Brightness(int delta);

    void apply(Image& image) override;
    void undo(Image& image) override;
    void redo(Image& image) override;
    std::string describe() const override;
private:
    int delta_;
    std::vector<Image::Pixel> prevoius_;
};


#endif //OOP2_PROJEKAT_BRIGHTNESS_HPP
