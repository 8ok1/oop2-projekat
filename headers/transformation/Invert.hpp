//
// Created by Bogdan Markovic on 25. 12. 2026..
//

#ifndef OOP2_PROJEKAT_INVERT_HPP
#define OOP2_PROJEKAT_INVERT_HPP


#include "../transformation/Transformation.hpp"

// Negativ p postaje 255-p
class Invert : public Transformation {
public:
    static constexpr int MAX_PIXEL = 255;

    void apply(Image& image) override;
    void undo(Image& image) override;
    void redo(Image& image) override;
    std::string describe() const override;
};


#endif //OOP2_PROJEKAT_INVERT_HPP
