#include<iostream>
#include "frequency.h"
#include "linkedlist.h"
using namespace std;

int main() {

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


	Node* removed = removeFirst(head);

	if (removed != nullptr) {
		cout << " removed " << removed->character << " : " << removed->frequency << endl;

		delete removed;
	}

	cout << "List after removel : " << endl;
	Node* test = head;

	while (test != nullptr) {

		cout << test->character << ":" << test->frequency << endl;
		test = test->next ;
	}
	return 0;

}