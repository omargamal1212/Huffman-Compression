#include "cli.h"

#include <iostream>
#include <string>

#include "compression.h"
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

    std::cerr << "Usage:\n"
        << "  Project1.exe demo\n"
        << "  Project1.exe compress <input-file>\n";
    return 1;
}