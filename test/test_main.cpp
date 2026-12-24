#include "Image.hpp"

#include <iostream>
#include <stdexcept>

void check(bool ok, const char* name) {
    std::cout << (ok ? "OK    " : "GRESKA ") << name << '\n';
}

bool rejects(int width, int height) {
    try {
        Image img(width, height);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

int main() {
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