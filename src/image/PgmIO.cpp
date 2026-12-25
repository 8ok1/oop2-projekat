#include "../headers/image/PgmIO.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

Image PgmIO::read(const std::string &path) {
    std::ifstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("Greska pri otvaranju slike: " + path);

    std::string line;
    if (!std::getline(file, line) || line != "P5")
        throw std::runtime_error("Neispravan format slike (MORA P5): " + path);

    // RED DIMENZIJA MORA IMATI TACNO W H
    int width = 0, height = 0;
    std::getline(file, line);
    std::istringstream dimensions(line);
    if (!(dimensions>>width>>height) || line != std::to_string(width) + " " + std::to_string(height))
        throw std::runtime_error("Neispravan zapis dimenzija slike: " + path);
    if (width < Image::MIN_DIMENSION || height < Image::MIN_DIMENSION ||
        width > Image::MAX_DIMENSION || height > Image::MAX_DIMENSION)
        throw std::runtime_error("Neispravne vrednosti dimenzija slike: " + path);

    if (!std::getline(file, line) || line != std::to_string(MAX_VALUE))
        throw std::runtime_error("Maksimalna vrednost piksela mora biti 255: " + path);

    Image image(width, height);

    const auto count = static_cast<std::streamsize>(image.pixels().size());
    // Binarno citanje u jednom bloku: operator >> bi preskocio bajtove 9-13 i 32.
    file.read(reinterpret_cast<char*>(image.pixels().data()), count);

    if (file.gcount() != count)
        throw std::runtime_error("U slici nedostaju pikseli.");

    if (file.peek() != std::ifstream::traits_type::eof())
        throw std::runtime_error("U slici ima viska podataka.");

    return image;
}

void PgmIO::write(const Image& image, const std::string& path) {
    std::ofstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("Greska pri otvaranju izlaznog file-a: " + path);

    file << "P5\n"<< image.width() << ' ' << image.height() << '\n' << MAX_VALUE << '\n';
    file.write(reinterpret_cast<const char*>(image.pixels().data()),
               static_cast<std::streamsize>(image.pixels().size()));

    // Zatvaranje pre provere jer se greska pri praznjenju bafera javlja se tek tada
    file.close();

    if (!file)
        throw std::runtime_error("Upis izlaza nije uspeo: " + path);
}
