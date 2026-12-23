#include "decompression.h"

#include <charconv>
#include <fstream>
#include <sstream>
#include <utility>

namespace {
    bool parseNumber(const std::string& token, std::uint64_t& value) {
        const char* end = token.data() + token.size();
        const auto parsed = std::from_chars(token.data(), end, value);
        return parsed.ec == std::errc{} && parsed.ptr == end;
    }

    bool insertCode(DecodeNode& root, const std::string& code, int byteValue) {
        DecodeNode* node = &root;

        for (char bit : code) {
            if ((bit != '0' && bit != '1') || node->byteValue != -1) {
                return false;
            }

            auto& child = node->children[bit - '0'];
            if (!child) {
                child = std::make_unique<DecodeNode>();
            }
            node = child.get();
        }

        if (node->byteValue != -1 || node->children[0] || node->children[1]) {
            return false;
        }

        node->byteValue = byteValue;
        return true;
    }
}

bool loadCodeFile(const std::string& path, CodeFile& result, std::string& error) {
    std::ifstream file(path);
    if (!file) {
        error = "Could not open code file: " + path;
        return false;
    }

    CodeFile parsed;
    std::string line;
    if (!std::getline(file, line)) {
        error = "Could not read the original size";
        return false;
    }

    std::istringstream header(line);
    std::string sizeToken;
    std::string extra;
    if (!(header >> sizeToken) || !parseNumber(sizeToken, parsed.originalSize)
        || (header >> extra)) {
        error = "Invalid original size on line 1";
        return false;
    }

    std::array<bool, 256> seen{};
    std::uint64_t symbolCount = 0;
    std::size_t lineNumber = 1;
    while (std::getline(file, line)) {
        ++lineNumber;
        std::istringstream row(line);
        std::string byteToken;
        std::string code;
        std::uint64_t byteValue = 0;

        if (!(row >> byteToken >> code) || (row >> extra)
            || !parseNumber(byteToken, byteValue) || byteValue >= seen.size()
            || code.size() > 255) {
            error = "Invalid code entry on line " + std::to_string(lineNumber);
            return false;
        }

        if (seen[byteValue] || !insertCode(parsed.root, code, static_cast<int>(byteValue))) {
            error = "Invalid or conflicting Huffman code on line " + std::to_string(lineNumber);
            return false;
        }

        seen[byteValue] = true;
        ++symbolCount;
    }

    if (file.bad() || !file.eof()) {
        error = "Could not finish reading code file: " + path;
        return false;
    }

    if ((parsed.originalSize != 0 && symbolCount == 0)
        || symbolCount > parsed.originalSize) {
        error = "Code table does not match the original size";
        return false;
    }

    result = std::move(parsed);
    error.clear();
    return true;
}

bool decodeCompressed(std::istream& input, std::ostream& output,
    const CodeFile& codes, std::string& error) {
    const DecodeNode* node = &codes.root;
    std::uint64_t bytesWritten = 0;

    while (bytesWritten < codes.originalSize) {
        const int packedByte = input.get();
        if (packedByte == std::char_traits<char>::eof()) {
            error = input.bad() ? "Could not read compressed input"
                : "Compressed input ended before the original size";
            return false;
        }

        for (int bitIndex = 7; bitIndex >= 0; --bitIndex) {
            const int bit = (packedByte >> bitIndex) & 1;
            node = node->children[bit].get();
            if (!node) {
                error = "Compressed input contains an unknown Huffman code";
                return false;
            }

            if (node->byteValue == -1) {
                continue;
            }

            output.put(static_cast<char>(node->byteValue));
            if (!output) {
                error = "Could not write restored output";
                return false;
            }

            ++bytesWritten;
            node = &codes.root;

            if (bytesWritten == codes.originalSize) {
                const int paddingMask = (1 << bitIndex) - 1;
                if ((packedByte & paddingMask) != 0) {
                    error = "Compressed input has nonzero padding bits";
                    return false;
                }
                break;
            }
        }
    }

    if (input.peek() != std::char_traits<char>::eof()) {
        error = "Compressed input has extra bytes";
        return false;
    }

    if (input.bad() || !input.eof()) {
        error = "Could not check the end of compressed input";
        return false;
    }

    output.flush();
    if (!output) {
        error = "Could not flush restored output";
        return false;
    }

    error.clear();
    return true;
}