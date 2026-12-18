#include<iostream>
#include "frequency.h"
using namespace std;

int main() {

	int Frequency[256];
	if (!CalculateFrequency("input.txt", Frequency)) {
		cout << "Erorr opening file" << endl;
		return 1;
	}
	for (int i=0;i < 256;i++) {
		if (Frequency[i] > 0) {
			cout << static_cast<char>(i) << ":" << Frequency[i] << endl;
		}
	}

	return 0;
}