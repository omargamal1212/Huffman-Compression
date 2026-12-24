#include<iostream>
#include "frequency.h"
#include "linkedlist.h"
#include "huffman.h"
#include "compression.h"
#include "cli.h"

using namespace std;

int runDemo() {

	int Frequency[256];
	if (!CalculateFrequency("input.txt", Frequency)) {
		cout << "Erorr opening file" << endl;
		return 1;
	}
	for (int i = 0;i < 256;i++) {
		if (Frequency[i] > 0) {
			cout << static_cast<char>(i) << ":" << Frequency[i] << endl;
		}
	}



	Node* head = nullptr;

	for (int i = 0;i < 256;i++) {
		if (Frequency[i] > 0) {
			Node* newNode = createNode(static_cast<unsigned char>(i), Frequency[i]);
			insertsorted(head, newNode);
		}
	}
	Node* current = head;
	while (current != nullptr) {
		cout << current->character << ":" << current->frequency << endl;
		current = current->next;

	}
	Node* root = buildHuffmanTree(head);
	string codes[256];
	gencode(root, "", codes);
	long long originalSize = 0;
	for (int i = 0;i < 256;i++) {
		originalSize += Frequency[i];
	}
	if (saveCodes("input.txt", codes, originalSize)) {
		cout << "Codes saved successfully" << endl;

		if (compressFile("input.txt", codes)) {

			cout << "compression successful" << endl;
		}
		else {
			cout << "compression failed" << endl;
		}


	}
	else
	{
		cout << "Failed to save codes" << endl;
	}
	cout << "Huffman Codes:" << endl;
	for (int i = 0;i < 256;i++) {
		if (!codes[i].empty()) {
			cout << static_cast<char>(i) << " : " << codes[i] << endl;
		}
	}

	if (root != nullptr) {
		cout << "root frequency: " << root->frequency << endl;
	}

	if (root != nullptr && root->left != nullptr && root->right != nullptr) {
		cout << "left frequency: " << root->left->frequency << endl;
		cout << "right frequency: " << root->right->frequency << endl;

	}


	if (root != nullptr && root->right != nullptr && root->right->left != nullptr && root->right->right != nullptr) {
		cout << "right left: " << root->right->left->character << endl;
		cout << "right right :" << root->right->right->character << endl;
	}


	freeTree(root);
	root = nullptr;
	head = nullptr;


	return 0;

}

int main(int argc, char* argv[]) {
	return runCli(argc, argv, runDemo);
}