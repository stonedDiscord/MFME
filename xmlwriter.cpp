// xmlwriter.cpp : Definiert den Einstiegspunkt für die Konsolenanwendung.
//

#include "xmlwriter.h"
#include <stdarg.h>

XMLWriter::XMLWriter(string sTmp)
{
    sXmlFile = sTmp;
    fp = NULL;
    iLevel = 0;
    fp = fopen(sXmlFile.c_str(),"w");
    if(fp == NULL)
    {
		std::cout<<"Unable to open output file";
		return;
  	}
	else
	{
		fprintf(fp,"<?xml version=\"1.0\" encoding=\"UTF-8\" \?>");
	}
}

XMLWriter::~XMLWriter()
{
    if(fp != NULL)
        fclose(fp);
    vectAttrData.clear();
}


void XMLWriter::createTag(string sTag)
{
    addCarriageReturn();
    indentToCurrentLevel();
	fprintf(fp,"<%s",sTag.c_str());
	//Add Attributes
	while(0 < vectAttrData.size()/2)
	{
		string sTmp = vectAttrData.back();
		fprintf(fp," %s=", sTmp.c_str());
		vectAttrData.pop_back();
		sTmp = vectAttrData.back();
		fprintf(fp,"\"%s\"", sTmp.c_str());
		vectAttrData.pop_back();
	}
	vectAttrData.clear();
	fprintf(fp,">");
	sTagStack.push(sTag);
	iLevel++;

}
void XMLWriter::closeLastTag()
{
    addCarriageReturn();
	iLevel--;
    indentToCurrentLevel();
	fprintf(fp,"</%s>",sTagStack.top().c_str());
	sTagStack.pop();//pop out the last tag
	return;
}

void XMLWriter::closeAllTags()
{
	while(sTagStack.size() != 0)
	{
        addCarriageReturn();
	    iLevel--;
        indentToCurrentLevel();
	    fprintf(fp,"</%s>",sTagStack.top().c_str());
	    sTagStack.pop();//pop out the last tag
    }
	return;
}
void XMLWriter::createChild(string sTag,string sValue)
{
    addCarriageReturn();
    indentToCurrentLevel();
	fprintf(fp,"<%s",sTag.c_str());
	//Add Attributes
	while(0 < vectAttrData.size()/2)
	{
		string sTmp = vectAttrData.back();
		fprintf(fp," %s=", sTmp.c_str());
		vectAttrData.pop_back();
		sTmp = vectAttrData.back();
		fprintf(fp,"\"%s\"", sTmp.c_str());
		vectAttrData.pop_back();
	}
	vectAttrData.clear();
	//add value and close tag
	fprintf(fp,">%s</%s>",sValue.c_str(),sTag.c_str());
}

void XMLWriter::addAttribute(string sKey, string sVal)
{
	vectAttrData.push_back(sVal);
	vectAttrData.push_back(sKey);
}


void XMLWriter::addComment(string sComment)
{
    addCarriageReturn();
    indentToCurrentLevel();
	fprintf(fp,"<!--%s-->",sComment.c_str());
}

void XMLWriter::addCarriageReturn()
{
	fprintf(fp,"\n");
}

void XMLWriter::indentToCurrentLevel()
{
	for(int indent = 0; indent < iLevel; indent++)
    {
		fprintf(fp,"\t");
    }
}

void XMLWriter::addRawText(string sRawText)
{
    addCarriageReturn();
    indentToCurrentLevel();
    fprintf(fp,"%s",sRawText.c_str());
}
