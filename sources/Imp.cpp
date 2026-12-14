#include"../headers/Tree.h"
#include"../headers/HistoryList.h"
#include<iostream>
using namespace std;

//........................ TreeNode implementation........................

TreeNode::TreeNode()
{
	domain="";
	reason="";
	right=NULL;
	left=NULL;
}

TreeNode::TreeNode(string domain, string reason)
{
	this->domain=domain;
	this->reason=reason;
	this->right=NULL;
	this->left=NULL;
}

void TreeNode::setDomain(string domain)
{
	this->domain=domain;
}

void TreeNode::setReason(string reason)
{
	this->reason=reason;
}

string TreeNode::getDomain()
{
	return domain;
}

string TreeNode::getReason()
{
	return reason;
}

void TreeNode::setRight(TreeNode *right)
{
	this->right=right;
}

void TreeNode::setLeft(TreeNode *left)
{
	this->left=left;
}

TreeNode* TreeNode::getRight()
{
	return right;
}

TreeNode* TreeNode::getLeft()
{
	return left;
}

//........................ Tree implementation........................

Tree::Tree()
{
	root=NULL;
}

bool Tree::isEmpty()
{
	if(root==NULL)
	{
		return true;
	}
	else
	{
		return false;
	}
}

string Tree::normalizeDomain(string url)
{
	string clean="";
	int len=(int)url.length();

	// convert uppercase letters to lowercase
	for(int i=0; i<len; i++)
	{
		char ch=url[i];
		if(ch>='A' && ch<='Z')
		{
			ch=ch+32;
		}
		if(ch!=' ' && ch!='\t' && ch!='\r')
		{
			clean=clean+ch;
		}
	}

	// remove http:// or https:// prefix
	if(clean.length()>=7 && clean.substr(0,7)=="http://")
	{
		clean=clean.substr(7);
	}
	else if(clean.length()>=8 && clean.substr(0,8)=="https://")
	{
		clean=clean.substr(8);
	}

	// remove www. prefix
	if(clean.length()>=4 && clean.substr(0,4)=="www.")
	{
		clean=clean.substr(4);
	}

	// keep only the domain part before '/', '?', or ':'
	string domainOnly="";
	for(int i=0; i<(int)clean.length(); i++)
	{
		if(clean[i]=='/' || clean[i]=='?' || clean[i]==':')
		{
			break;
		}
		domainOnly=domainOnly+clean[i];
	}

	return domainOnly;
}

void Tree::insert(string domain, string reason)
{
	domain=normalizeDomain(domain);
	if(domain=="")
	{
		return;
	}

	if(isEmpty())
	{
		TreeNode *temp=new TreeNode(domain,reason);
		root=temp;
	}
	else
	{
		TreeNode *temp=root;
		TreeNode *parent=NULL;
		while(temp!=NULL)
		{
			if(temp->getDomain()==domain)
			{
				return;
			}
			else if(temp->getDomain() > domain)
			{
				parent=temp;
				temp=temp->getLeft();
			}
			else if(temp->getDomain() < domain)
			{
				parent=temp;
				temp=temp->getRight();
			}
		} // end of loop

		TreeNode *newNode=new TreeNode(domain,reason);
		if(parent->getDomain() > domain)
		{
			parent->setLeft(newNode);
		}
		else if(parent->getDomain() < domain)
		{
			parent->setRight(newNode);
		}
	}
}

TreeNode* Tree::search(string url)
{
	string domain=normalizeDomain(url);
	TreeNode *temp=root;
	while(temp!=NULL)
	{
		if(temp->getDomain()==domain)
		{
			return temp;
		}
		else if(temp->getDomain() > domain)
		{
			temp=temp->getLeft();
		}
		else
		{
			temp=temp->getRight();
		}
	} // end of loop

	return NULL;
}

void Tree::removeNode(string domain)
{
	if(isEmpty())
	{
		cout<<"Blacklist is empty"<<endl;
		return;
	}

	domain=normalizeDomain(domain);
	TreeNode *temp=root;
	TreeNode *parent=NULL;
	while(temp!=NULL)
	{
		if(temp->getDomain()==domain)
		{
			break;
		}
		else if(temp->getDomain() > domain)
		{
			parent=temp;
			temp=temp->getLeft();
		}
		else if(temp->getDomain() < domain)
		{
			parent=temp;
			temp=temp->getRight();
		}
	} // end of loop

	if(temp==NULL)
	{
		cout<<"Domain not found in blacklist"<<endl;
		return;
	}

	if(temp->getRight()==NULL && temp->getLeft()==NULL) //no child
	{
		if(temp==root)
		{
			root=NULL;
		}
		else if(parent->getRight()==temp)
		{
			parent->setRight(NULL);
		}
		else
		{
			parent->setLeft(NULL);
		}
		delete temp;
		cout<<"Domain removed from blacklist"<<endl;
	}
	else if(temp->getRight()==NULL || temp->getLeft()==NULL) //one child
	{
		if(temp==root)
		{
			if(temp->getRight()!=NULL)
			{
				root=temp->getRight();
			}
			else
			{
				root=temp->getLeft();
			}
			delete temp;
		}
		else if(parent->getRight()==temp)
		{
			if(temp->getRight()!=NULL)
			{
				parent->setRight(temp->getRight());
			}
			else
			{
				parent->setRight(temp->getLeft());
			}
			delete temp;
		}
		else if(parent->getLeft()==temp)
		{
			if(temp->getLeft()!=NULL)
			{
				parent->setLeft(temp->getLeft());
			}
			else
			{
				parent->setLeft(temp->getRight());
			}
			delete temp;
		}
		cout<<"Domain removed from blacklist"<<endl;
	}
	else //two childs
	{
		TreeNode *succParent=temp;
		TreeNode *succ=temp->getRight();
		//find minimum in right subtree
		while(succ->getLeft()!=NULL)
		{
			succParent=succ;
			succ=succ->getLeft();
		}
		//replace temp
		temp->setDomain(succ->getDomain());
		temp->setReason(succ->getReason());
		//delete successor
		if(succParent->getLeft()==succ)
		{
			succParent->setLeft(succ->getRight());
		}
		else
		{
			succParent->setRight(succ->getRight());
		}
		delete succ;
		cout<<"Domain removed from blacklist"<<endl;
	}
}

void Tree::inorder(TreeNode *n)
{
	if(n!=NULL)
	{
		inorder(n->getLeft());
		cout<<"\t"<<n->getDomain()<<"\t\t[Reason: "<<n->getReason()<<"]"<<endl;
		inorder(n->getRight());
	}
}

void Tree::display()
{
	if(isEmpty())
	{
		cout<<"Blacklist is empty"<<endl;
		return;
	}
	cout<<"\n\t--- Blacklisted Domains (Sorted) ---"<<endl;
	inorder(root);
}

//........................ HistoryList implementation........................

HistoryList::HistoryList()
{
	head=NULL;
	count=0;
}

bool HistoryList::isEmpty()
{
	if(head==NULL)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void HistoryList::addRecord(string url, string status, string reason)
{
	Node *new_Node=new Node(url,status,reason);
	if(isEmpty())
	{
		head=new_Node;
	}
	else
	{
		new_Node->setNext(head);
		head=new_Node;
	}
	count++;
}

void HistoryList::printHistory()
{
	if(isEmpty())
	{
		cout<<"Browsing history is empty"<<endl;
		return;
	}

	Node *temp=head;
	int num=1;
	cout<<"\n\t--- Browsing History (Most Recent First) ---"<<endl;
	cout<<"\tNo.\tStatus\t\tURL\t\t\tDetails"<<endl;
	cout<<"\t----------------------------------------------------------------"<<endl;
	while(temp!=NULL)
	{
		cout<<"\t"<<num<<"\t"<<temp->getStatus()<<"\t\t"<<temp->getUrl()<<"\t\t"<<temp->getReason()<<endl;
		temp=temp->getNext();
		num++;
	}
}

void HistoryList::printBlockedLog()
{
	if(isEmpty())
	{
		cout<<"No blocked attempts logged yet"<<endl;
		return;
	}

	Node *temp=head;
	int num=1;
	bool found=false;
	cout<<"\n\t--- Blocked / Malicious Access Attempts Log ---"<<endl;
	while(temp!=NULL)
	{
		if(temp->getStatus()=="BLOCKED")
		{
			cout<<"\t"<<num<<". [BLOCKED] "<<temp->getUrl()<<"  (Threat: "<<temp->getReason()<<")"<<endl;
			num++;
			found=true;
		}
		temp=temp->getNext();
	}

	if(found==false)
	{
		cout<<"No blocked attempts logged yet"<<endl;
	}
}

void HistoryList::clearHistory()
{
	while(head!=NULL)
	{
		Node *temp=head;
		head=head->getNext();
		delete temp;
	}
	count=0;
	cout<<"Browsing history cleared"<<endl;
}

int HistoryList::getCount()
{
	return count;
}
