#include "command/CommandParser.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

#include "transformation/Brightness.hpp"
#include "transformation/Invert.hpp"
#include "transformation/Rotate.hpp"

namespace {
    void requireNoArgument(const std::string& argument) {
        if (!argument.empty()) {
            throw std::invalid_argument("Komanda ne prima argument.");
        }
    }

    int parseInteger(const std::string& text) {
        std::istringstream stream(text);
        int value = 0;
        if (!(stream >> value) || !stream.eof()) {
            throw std::invalid_argument("Argument mora biti ceo broj.");
        }
        return value;
    }
}

CommandParser::CommandParser() {
    factories_["INVERT"] = [](const std::string& argument) {
        requireNoArgument(argument);
        return Command{Type::TRANSFORM, std::make_unique<Invert>()};
    };
    factories_["BRIGHTNESS"] = [](const std::string& argument) {
        return Command{Type::TRANSFORM,
                       std::make_unique<Brightness>(parseInteger(argument))};
    };
    factories_["ROTATE_CW"] = [](const std::string& argument) {
        requireNoArgument(argument);
        return Command{Type::TRANSFORM,
                       std::make_unique<Rotate>(Rotate::Direction::CW)};
    };
    factories_["ROTATE_CCW"] = [](const std::string& argument) {
        requireNoArgument(argument);
        return Command{Type::TRANSFORM,
                       std::make_unique<Rotate>(Rotate::Direction::CCW)};
    };
    factories_["UNDO"] = [](const std::string& argument) {
        requireNoArgument(argument);
        return Command{Type::UNDO, nullptr};
    };
    factories_["REDO"] = [](const std::string& argument) {
        requireNoArgument(argument);
        return Command{Type::REDO, nullptr};
    };
    factories_["HISTORY"] = [](const std::string& argument) {
        requireNoArgument(argument);
        return Command{Type::HISTORY, nullptr};
    };
}

std::vector<CommandParser::Command> CommandParser::parse(const std::string& path) const {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Ne mogu da otvorim fajl sa komandama: " + path);
    }

    std::vector<Command> commands;
    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        std::istringstream words(line);
        std::string name;
        if (!(words >> name)) {
            continue;  // prazan red
        }
        std::string argument;
        std::string extra;
        words >> argument >> extra;

        try {
            const auto found = factories_.find(name);
            if (found == factories_.end())
                throw std::invalid_argument("Nepoznata komanda: " + name);
            if (!extra.empty())
                throw std::invalid_argument("Visak argumenata.");

            commands.push_back(found->second(argument));
        } catch (const std::invalid_argument& error) {
            throw std::runtime_error("Red " + std::to_string(lineNumber) + ": " +
                                     error.what());
        }
    }
    if (file.bad())
        throw std::runtime_error("Greska pri citanju komandi: " + path);

    return commands;
}