#include<iostream>
#include<string>
using namespace std;

class Node
{
private:
	string url;
	string status;
	string reason;
	Node *next;

public:
	Node()
	{
		url="";
		status="";
		reason="";
		next=NULL;
	}
	Node(string url, string status, string reason)
	{
		this->url=url;
		this->status=status;
		this->reason=reason;
		this->next=NULL;
	}
	void setUrl(string url)
	{
		this->url=url;
	}
	void setStatus(string status)
	{
		this->status=status;
	}
	void setReason(string reason)
	{
		this->reason=reason;
	}
	void setNext(Node *next)
	{
		this->next=next;
	}
	string getUrl()
	{
		return url;
	}
	string getStatus()
	{
		return status;
	}
	string getReason()
	{
		return reason;
	}
	Node* getNext()
	{
		return next;
	}
};
