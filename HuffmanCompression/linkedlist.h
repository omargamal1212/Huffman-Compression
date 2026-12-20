#pragma once

struct Node {
	
	unsigned char character;
	int frequency;
	Node* next;
	Node* left;
	Node* right;


};

Node*createNode(unsigned char character, int frequency);

void insertsorted(Node*& head, Node* newNode);
Node* removeFirst(Node*& head);


