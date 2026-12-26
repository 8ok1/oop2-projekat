#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

#include "image/PgmIO.hpp"
#include "image/Image.hpp"
#include "transformation/Brightness.hpp"
#include "transformation/Invert.hpp"
#include "transformation/Rotate.hpp"

// Putanju do test/data zadaje CMake.
static const std::string DATA_DIR = TEST_DATA_DIR;

void check(bool ok, const char* name) {
    std::cout << (ok ? "OK     " : "GRESKA ") << name << '\n';
}

// Da li konstruktor odbija zadate dimenzije?
bool rejects(int width, int height) {
    try {
        Image img(width, height);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

void writeFile(const std::string& path, const std::string& content) {
    std::ofstream file(path, std::ios::binary);
    file << content;
}

// Da li citanje odbija fajl sa zadatim sadrzajem?
bool rejectsFile(const std::string& content) {
    const std::string path = DATA_DIR + "lose.pgm";
    writeFile(path, content);
    try {
        PgmIO::read(path);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

void testImage() {
    Image a(3, 2);
    check(a.width() == 3 && a.height() == 2, "dimenzije");
    check(a.pixels().size() == 6, "broj piksela");
    check(a(0, 0) == 0 && a(2, 1) == 0, "pocetna slika je crna");

    a(2, 0) = 50;
    a(0, 1) = 60;
    check(a.pixels()[2] == 50 && a.pixels()[3] == 60, "raspored red po red");

    Image b = a;
    b(2, 0) = 7;
    check(a(2, 0) == 50 && b(2, 0) == 7, "kopija je nezavisna");

    Image c(1, 1);
    c = a;
    c(0, 1) = 9;
    check(c.width() == 3 && a(0, 1) == 60, "dodela je nezavisna");

    const Image& view = a;
    check(view(0, 1) == 60, "citanje konstantne slike");

    check(!rejects(1, 1) && !rejects(512, 512), "granice se prihvataju");
    check(rejects(0, 5) && rejects(5, 0), "nula se odbija");
    check(rejects(513, 5) && rejects(5, 513), "513 se odbija");
    check(rejects(-1, 5), "negativna vrednost se odbija");
}

void testPgm() {
    Image a(3, 2);
    a.pixels() = {0, 9, 10, 13, 32, 255};  // ukljucuje "razmake"
    PgmIO::write(a, DATA_DIR + "test.pgm");

    Image b = PgmIO::read(DATA_DIR + "test.pgm");
    check(b.width() == 3 && b.height() == 2, "PGM dimenzije");
    check(b.pixels() == a.pixels(), "PGM pikseli isti");

    check(rejectsFile("P2\n1 1\n255\nA"), "pogresan format");
    check(rejectsFile("P5\n01 1\n255\nA"), "vodeca nula");
    check(rejectsFile("P5\n1  1\n255\nA"), "dva razmaka");
    check(rejectsFile("P5\n513 1\n255\nA"), "prevelika sirina");
    check(rejectsFile("P5\n1 1\n100\nA"), "max nije 255");
    check(rejectsFile("P5\n2 1\n255\nA"), "fali piksel");
    check(rejectsFile("P5\n1 1\n255\nAB"), "visak bajtova");
}

void testInvert() {
    Image image(3, 1);
    image.pixels() = {0, 100, 255};
    const Image original = image;

    Invert invert;
    invert.apply(image);
    check(image(0, 0) == 255 && image(1, 0) == 155 && image(2, 0) == 0, "invert");

    invert.undo(image);
    check(image.pixels() == original.pixels(), "invert undo");

    invert.redo(image);
    check(image(1, 0) == 155, "invert redo");
}

void testBrightness() {
    Image image(3, 1);
    image.pixels() = {0, 240, 250};
    const Image original = image;

    Brightness brightness(20);
    brightness.apply(image);
    check(image(0, 0) == 20 && image(1, 0) == 255 && image(2, 0) == 255, "brightness");

    brightness.undo(image);
    check(image.pixels() == original.pixels(), "brightness undo");

    brightness.redo(image);
    check(image(0, 0) == 20 && image(2, 0) == 255, "brightness redo");
}

void testRotate() {
    Image image(3, 2);
    image.pixels() = {1, 2, 3,
                      4, 5, 6};
    const Image original = image;

    Rotate cw(Rotate::Direction::CW);
    cw.apply(image);
    check(image.width() == 2 && image.height() == 3, "CW dimenzije");
    check(image.pixels() == std::vector<Image::Pixel>{4, 1, 5, 2, 6, 3}, "CW pikseli");
    cw.undo(image);
    check(image.width() == 3 && image.pixels() == original.pixels(), "CW undo");

    Rotate ccw(Rotate::Direction::CCW);
    ccw.apply(image);
    check(image.pixels() == std::vector<Image::Pixel>{3, 6, 2, 5, 1, 4}, "CCW pikseli");
}

int main() {
    std::filesystem::create_directories(DATA_DIR);
    testImage();
    testPgm();
    testInvert();
    testBrightness();
    testRotate();
}