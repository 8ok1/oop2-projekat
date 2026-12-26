#ifndef OOP2_PROJEKAT_COMMANDPARSER_HPP
#define OOP2_PROJEKAT_COMMANDPARSER_HPP

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "transformation/Transformation.hpp"

// Cita fajl sa komandama i proverava ga pre izvrsavanja.
class CommandParser {
public:
    enum class Type { TRANSFORM, UNDO, REDO, HISTORY };

    struct Command {
        Type type;
        std::unique_ptr<Transformation> transformation;  // samo za TRANSFORM
    };

    CommandParser();

    // Baca runtime error, za neispravnu komandu navodi broj reda.
    std::vector<Command> parse(const std::string& path) const;

private:
    // pravi komandu od argumenta
    using Factory = std::function<Command(const std::string&)>;

    std::map<std::string, Factory> factories_;
};

#endif //OOP2_PROJEKAT_COMMANDPARSER_HPP