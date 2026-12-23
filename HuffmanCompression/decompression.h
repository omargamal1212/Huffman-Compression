#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <iosfwd>

struct DecodeNode {
    std::array<std::unique_ptr<DecodeNode>, 2> children{};
    int byteValue = -1;
};

struct CodeFile {
    std::uint64_t originalSize = 0;
    DecodeNode root;
};

bool loadCodeFile(const std::string& path, CodeFile& result, std::string& error);
bool decodeCompressed(std::istream& input, std::ostream& output,
    const CodeFile& codes, std::string& error);