#include "cli.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>
#include <windows.h>

#include "compression.h"
#include "decompression.h"
#include "frequency.h"
#include "huffman.h"
#include "linkedlist.h"

static bool compressInput(const std::string& inputPath) {
    int frequency[256];
    if (!CalculateFrequency(inputPath, frequency)) {
        std::cerr << "Could not read input file: " << inputPath << '\n';
        return false;
    }

    Node* head = nullptr;
    long long originalSize = 0;

    for (int byte = 0; byte < 256; ++byte) {
        if (frequency[byte] == 0) {
            continue;
        }

        Node* node = createNode(static_cast<unsigned char>(byte), frequency[byte]);
        insertsorted(head, node);
        originalSize += frequency[byte];
    }

    Node* root = buildHuffmanTree(head);
    std::string codes[256];
    gencode(root, "", codes);
    freeTree(root);

    if (!saveCodes(inputPath, codes, originalSize)) {
        std::cerr << "Could not save code file: " << inputPath << ".cod\n";
        return false;
    }

    if (!compressFile(inputPath, codes)) {
        std::cerr << "Compression failed for: " << inputPath << '\n';
        return false;
    }

    return true;
}

static bool decompressInput(const std::filesystem::path& inputPath,
                            const std::filesystem::path& outputPath) {
    namespace fs = std::filesystem;

    if (inputPath.extension() != ".com") {
        std::cerr << "Expected a .com input file\n";
        return false;
    }

    fs::path codePath = inputPath;
    codePath.replace_extension(".cod");

    CodeFile codes;
    std::string error;
    if (!loadCodeFile(codePath.string(), codes, error)) {
        std::cerr << error << '\n';
        return false;
    }

    std::ifstream input(inputPath, std::ios::binary);
    if (!input) {
        std::cerr << "Could not open compressed input: " << inputPath << '\n';
        return false;
    }

    std::error_code fileError;
    const bool outputExists = fs::exists(outputPath, fileError);
    if (outputExists || fileError || outputPath.filename().empty()) {
        std::cerr << "Output must be a new file: " << outputPath << '\n';
        return false;
    }

    fs::path tempDirectory = outputPath;
    tempDirectory += ".huffman-tmp";
    if (!fs::create_directory(tempDirectory, fileError)) {
        std::cerr << "Could not create temporary directory: " << tempDirectory << '\n';
        return false;
    }

    const fs::path tempPath = tempDirectory / "restored";
    std::ofstream output(tempPath, std::ios::binary);
    bool restored = false;

    if (!output) {
        error = "Could not open temporary output";
    } else {
        restored = decodeCompressed(input, output, codes, error);
        output.close();
        if (restored && !output) {
            error = "Could not close temporary output";
            restored = false;
        }
    }

    if (restored && !MoveFileW(tempPath.c_str(), outputPath.c_str())) {
        const std::error_code moveError(static_cast<int>(GetLastError()),
                                        std::system_category());
        error = "Could not save restored file: " + moveError.message();
        restored = false;
    }

    fs::remove(tempPath, fileError);
    fs::remove(tempDirectory, fileError);
    if (fileError) {
        std::cerr << "Could not clean up temporary directory: " << tempDirectory << '\n';
    }

    if (!restored) {
        std::cerr << error << '\n';
    }
    return restored;
}

int runCli(int argc, char* argv[], int (*runDemo)()) {
    if (argc == 2 && std::string(argv[1]) == "demo") {
        return runDemo();
    }

    if (argc == 3 && std::string(argv[1]) == "compress") {
        const std::string inputPath = argv[2];
        if (!compressInput(inputPath)) {
            return 1;
        }

        std::cout << "Created " << inputPath << ".cod and "
                  << inputPath << ".com\n";
        return 0;
    }

    if (argc == 4 && std::string(argv[1]) == "decompress") {
        if (!decompressInput(argv[2], argv[3])) {
            return 1;
        }

        std::cout << "Restored " << argv[3] << '\n';
        return 0;
    }

    std::cerr << "Usage:\n"
              << "  Project1.exe demo\n"
              << "  Project1.exe compress <input-file>\n"
              << "  Project1.exe decompress <input.com> <output-file>\n";
    return 1;
}