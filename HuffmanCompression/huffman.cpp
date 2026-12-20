#include "huffman.h"


Node* buildHuffmanTree(Node*& head) {
	while (head != nullptr && head->next != nullptr) {
		Node* left = removeFirst(head);
		Node* right = removeFirst(head);
		Node* parent = createNode('\0', left->frequency + right->frequency);

		parent->left = left;
		parent->right = right;
		insertsorted(head, parent);
	}
	return head;
}