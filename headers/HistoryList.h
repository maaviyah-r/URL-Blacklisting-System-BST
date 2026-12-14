#include"Node.h"

class HistoryList
{
private:
	Node *head;
	int count;

public:
	HistoryList();
	bool isEmpty();
	void addRecord(string,string,string);
	void printHistory();
	void printBlockedLog();
	void clearHistory();
	int getCount();
};
