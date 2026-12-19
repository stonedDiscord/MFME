#ifndef xmlwriter_h
#define xmlwriter_h

#include<iostream>
#include<string>
#include<vector>
#include <stack>
using namespace std;
typedef stack<string> StackStrings;


class XMLWriter{
public:
	XMLWriter(string sTmp);
	~XMLWriter();
	void createChild(string sTag,string sValue);
	void createTag(string sTag);
	void closeLastTag();
	void closeAllTags();
	void addAttribute(string sAttrName, string sAttrvalue);
	void addComment(string sComment);
    void addCarriageReturn();
    void indentToCurrentLevel();
    void addRawText(string sRawText);
    // ---
private:
	string sXmlFile;
	vector<string> vectAttrData;
	FILE *fp;
	int iLevel;
	StackStrings sTagStack;
};

#endif // xmlwriter_h


