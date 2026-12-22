#include "compression.h"
#include<fstream>
#include<cstdio>
#include<filesystem>
using namespace std;
bool compressFile(string filename, string codes[]) {
	ifstream in(filename, ios::binary);

	if (!in.is_open()) {
		return false;
	}

	ofstream out(filename + ".com", ios::binary);

	if (!out.is_open()) {
		return false;
	}
	
	char ch; 
	unsigned char buffer = 0;
	int bitcount = 0;

	while (in.get(ch)) {
		string code = codes[static_cast<unsigned char>(ch)];
		if (code.empty()) {
			in.close();
			out.close();
			std::remove((filename + ".com").c_str());
			return false;
		}
		for (char bit : code) {
			buffer = (buffer << 1) | (bit - '0'); 
			bitcount++;

			if (bitcount == 8) {
				out.put(static_cast<char>(buffer));
				buffer = 0;
				bitcount = 0;
			}

		}
	}
	if (bitcount > 0) {
		buffer = buffer << (8 - bitcount);
		out.put(static_cast<char>(buffer));
	}
	if (in.bad() || !in.eof()) {
		in.close();
		out.close();
		std::remove((filename + ".com").c_str());
		return false;
	}
	in.close();
	out.close();
	if (out.fail()) {
		std::remove((filename + ".com").c_str());
		return false;
	}

	std::error_code ec;
	auto originalSize = std::filesystem::file_size(filename, ec);
	if (ec) {
		std::remove((filename + ".com").c_str());
		return false;
	}
	auto compressedSize = std::filesystem::file_size(filename + ".com", ec);

	if (ec || compressedSize > originalSize) {
		std::remove((filename + ".com").c_str());
		return false;

	}

	return true;
}