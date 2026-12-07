#pragma once
#include "GameMemento.h"
#include <iosfwd>
#include <string_view>

class GameFacade;

class FileValidator {
public:
    static constexpr const char* kSignature = "GAME_SAVE_V1";
    static constexpr std::size_t kMaxBodySize = 16 * 1024 * 1024;
    static std::uint32_t crc32(std::string_view bytes);
    static void validateSignature(std::istream& input);
    static void validateVersion(std::istream& input);
    static std::pair<std::uint32_t, std::string> validateChecksum(std::istream& input);
    static std::pair<std::uint32_t, std::string> validate(std::istream& input);
    static bool validate(const std::string& filename);
};

class GameSaver {
public:
    static void save(const GameFacade& game, const std::string& filename);
};

class GameLoader {
public:
    static GameMemento load(const std::string& filename);
};

std::string serializeMemento(const GameMemento& memento);
