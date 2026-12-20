#include "linkedlist.h"

Node* createNode(unsigned char character, int frequency) {


	Node* newNode = new Node;

	newNode->character = character;
	newNode->frequency = frequency;
	newNode->next = nullptr;
	newNode->left = nullptr;
	newNode->right = nullptr;

	return newNode;
}
void insertsorted(Node*& head, Node* newNode) {

	if (head == nullptr) {

		head = newNode;
		return;

	}
	if (newNode->frequency < head->frequency) {

		newNode->next = head;
		head = newNode;
			return;
	}

	Node* current = head;

	while (current->next != nullptr && current->next->frequency <= newNode->frequency) {

		current = current->next;
	}


	newNode->next = current->next ; 
	current->next = newNode;

	
	
}
Node* removeFirst(Node*& head) {
	if (head == nullptr) {
		return nullptr;
	}
	Node* temp = head;
	head = head->next;
	temp->next = nullptr;

	return temp;
}