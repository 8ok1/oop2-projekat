//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#ifndef OOP2_PROJEKAT_ROTATE_HPP
#define OOP2_PROJEKAT_ROTATE_HPP
#include <string>
#include <sys/types.h>

#include "Transformation.hpp"
#include "image/Image.hpp"


class Rotate : public Transformation {
public:
    enum class Direction { CW, CCW };

    explicit Rotate(Direction direction);

    void apply(Image& image) override;
    void undo(Image& image) override;
    void redo(Image& image) override;
    std::string describe() const override;

private:
    static void rotate(Image& image, Direction direction);

    Direction direction_;
};

#endif //OOP2_PROJEKAT_ROTATE_HPP