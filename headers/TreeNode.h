#include<string>
using namespace std;

class TreeNode
{
private:
	string domain;
	string reason;
	TreeNode *right;
	TreeNode *left;

public:
	TreeNode();
	TreeNode(string,string);
	void setDomain(string);
	void setReason(string);
	string getDomain();
	string getReason();
	void setRight(TreeNode*);
	void setLeft(TreeNode*);
	TreeNode* getRight();
	TreeNode* getLeft();
};
