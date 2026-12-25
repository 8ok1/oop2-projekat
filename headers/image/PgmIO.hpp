#ifndef EDITOR_PGMIO_HPP
#define EDITOR_PGMIO_HPP

#include <string>
#include "Image.hpp"

class PgmIO {
public:
    static Image read(const std::string& path);
    static void write(const Image& image, const std::string& path);

    static constexpr int MAX_VALUE = 255;
};

#endif //EDITOR_PGMIO_HPP
