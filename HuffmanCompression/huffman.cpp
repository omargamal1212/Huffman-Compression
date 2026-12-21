#include "huffman.h"
using namespace std ;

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
void gencode(Node* root, string code, string codes[]) {


	if (root == nullptr)
		return;
	if (root->left == nullptr && root->right == nullptr) {
		

		if (code.empty()) {
			code = "0";
		}
		codes[root->character] = code;
		return;
	}
	gencode(root->left, code + "0", codes);
	gencode(root->right, code + "1", codes);
}