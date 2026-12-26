#ifndef OOP2_PROJEKAT_TRANSFORMATION_HPP
#define OOP2_PROJEKAT_TRANSFORMATION_HPP

#include <string>
#include "../image/Image.hpp"

class Transformation {
public:
    virtual ~Transformation();

    virtual void apply(Image& image) = 0;
    virtual void undo(Image& image) = 0;
    virtual void redo(Image& image) = 0;

    // Naziv i argument za ispis istorije "BRIGHTNESS 20".
    virtual std::string describe() const = 0;
};

#endif //OOP2_PROJEKAT_TRANSFORMATION_HPP
