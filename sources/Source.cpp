#include"../headers/Tree.h"
#include"../headers/HistoryList.h"
#include<iostream>
#include<string>
#include<conio.h>
using namespace std;

int main()
{
	Tree blacklist;
	HistoryList history;

	// Pre-load sample blacklisted domains into the BST
	blacklist.insert("malware-site.com","Malware Distribution");
	blacklist.insert("phishing-bank.net","Phishing Attack");
	blacklist.insert("free-virus.org","Trojan / Virus");
	blacklist.insert("scam-login.xyz","Credential Theft");
	blacklist.insert("fake-update.io","Ransomware Dropper");
	blacklist.insert("bad-ads.com","Malicious Adware");

	int choice=0;
	string url="";
	string reason="";

	while(choice!=9)
	{
		cout<<"\n================================================"<<endl;
		cout<<"        URL BLACKLISTING SYSTEM (BST)           "<<endl;
		cout<<"================================================"<<endl;
		cout<<"1. Visit / Access a URL"<<endl;
		cout<<"2. Add Domain to Blacklist"<<endl;
		cout<<"3. Remove Domain from Blacklist"<<endl;
		cout<<"4. Search Domain in Blacklist"<<endl;
		cout<<"5. Display All Blacklisted Domains"<<endl;
		cout<<"6. View Browsing History"<<endl;
		cout<<"7. View Blocked Attempts Log"<<endl;
		cout<<"8. Clear Browsing History"<<endl;
		cout<<"9. Exit"<<endl;
		cout<<"================================================"<<endl;
		cout<<"Enter your choice: ";

		if(!(cin>>choice))
		{
			cin.clear();
			cin.ignore(1000,'\n');
			cout<<"Invalid input! Please enter a number (1-9)."<<endl;
			continue;
		}

		if(choice==1)
		{
			cout<<"Enter URL to visit (e.g. https://www.example.com): ";
			cin>>url;

			TreeNode *result=blacklist.search(url);
			if(result!=NULL)
			{
				cout<<"\n************************************************"<<endl;
				cout<<"  WARNING! ACCESS BLOCKED - MALICIOUS URL!      "<<endl;
				cout<<"  Blocked Domain : "<<result->getDomain()<<endl;
				cout<<"  Threat Reason  : "<<result->getReason()<<endl;
				cout<<"  This attempt has been logged in history.      "<<endl;
				cout<<"************************************************"<<endl;
				history.addRecord(url,"BLOCKED",result->getReason());
			}
			else
			{
				cout<<"\n[SAFE] Access granted to: "<<url<<endl;
				history.addRecord(url,"ALLOWED","Safe");
			}
		}
		else if(choice==2)
		{
			cout<<"Enter domain to blacklist (e.g. evil-site.com): ";
			cin>>url;
			cin.ignore();
			cout<<"Enter reason (e.g. Phishing / Malware): ";
			getline(cin,reason);

			if(blacklist.search(url)!=NULL)
			{
				cout<<"Domain is already in the blacklist"<<endl;
			}
			else
			{
				blacklist.insert(url,reason);
				cout<<"Domain added to blacklist successfully"<<endl;
			}
		}
		else if(choice==3)
		{
			cout<<"Enter domain to remove from blacklist: ";
			cin>>url;
			blacklist.removeNode(url);
		}
		else if(choice==4)
		{
			cout<<"Enter domain or URL to search: ";
			cin>>url;

			TreeNode *result=blacklist.search(url);
			if(result!=NULL)
			{
				cout<<"[FOUND] Domain '"<<result->getDomain()<<"' is BLACKLISTED (Reason: "<<result->getReason()<<")"<<endl;
			}
			else
			{
				cout<<"[NOT FOUND] Domain is not in the blacklist (Safe)"<<endl;
			}
		}
		else if(choice==5)
		{
			blacklist.display();
		}
		else if(choice==6)
		{
			history.printHistory();
		}
		else if(choice==7)
		{
			history.printBlockedLog();
		}
		else if(choice==8)
		{
			history.clearHistory();
		}
		else if(choice==9)
		{
			cout<<"Exiting URL Blacklisting System..."<<endl;
		}
		else
		{
			cout<<"Invalid choice! Please select between 1 and 9."<<endl;
		}
	}

	_getch();
	return 0;
}
