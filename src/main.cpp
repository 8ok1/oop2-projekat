#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "command/CommandParser.hpp"
#include "history/History.hpp"
#include "image/PgmIO.hpp"

namespace {
    constexpr int ARGUMENT_COUNT = 5;  // ime programa i cetiri argumenta

    // Kapacitet mora biti ceo broj iz opsega bafera.
    int parseCapacity(const std::string& text) {
        std::istringstream stream(text);
        int value = 0;
        if (!(stream >> value) || !stream.eof() ||
            value < RingBuffer::MIN_CAPACITY || value > RingBuffer::MAX_CAPACITY) {
            throw std::invalid_argument("N mora biti ceo broj od 1 do 50.");
            }
        return value;
    }

}  // namespace

int main(int argc, char* argv[]) {
    if (argc != ARGUMENT_COUNT) {
        std::cerr << "Upotreba: editor ulaz.pgm komande.txt izlaz.pgm N\n";
        return 1;
    }

    try {
        History history(parseCapacity(argv[4]));
        Image image = PgmIO::read(argv[1]);
        // Sve komande se proveravaju pre izvrsavanja prve.
        auto commands = CommandParser().parse(argv[2]);

        for (auto& command : commands) {
            switch (command.type) {
                case CommandParser::Type::TRANSFORM:
                    history.execute(std::move(command.transformation), image);
                    break;
                case CommandParser::Type::UNDO:
                    history.undo(image);
                    break;
                case CommandParser::Type::REDO:
                    history.redo(image);
                    break;
                case CommandParser::Type::HISTORY:
                    history.print(std::cout);
                    break;
            }
        }

        PgmIO::write(image, argv[3]);
    } catch (const std::exception& error) {
        std::cerr << "Greska: " << error.what() << '\n';
        return 1;
    }
    return 0;
}