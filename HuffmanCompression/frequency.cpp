#include "frequency.h"
#include<fstream>
using namespace std;


bool CalculateFrequency(std::string Filename, int Frequency[]) {

	for (int i = 0;i < 256;i++) {
		Frequency[i] = 0;
	}
	ifstream file(Filename, ios::binary);

	if (!file.is_open()) {
		return false;
	}
	char ch;


	while (file.get(ch)) {


		unsigned char index = static_cast<unsigned char>(ch);

			Frequency[index]++;
		
	}

	return file.eof() && !file.bad();

}
