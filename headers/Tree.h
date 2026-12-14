#include"TreeNode.h"

class Tree
{
private:
	TreeNode *root;
	string normalizeDomain(string);

public:
	Tree();
	bool isEmpty();
	void insert(string,string);
	TreeNode* search(string);
	void removeNode(string);
	void inorder(TreeNode*);
	void display();
};
