#include "yaml_util.h"
#include <iostream>

using namespace std;

int GetNodeAsInt(ryml::NodeRef& parentNode, const char* nodeName)
{
	int ret = -999;
	ryml::NodeRef node = parentNode[nodeName];
	if (node.invalid())
	{
		cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
		return -1;
	}
	else
		node >> ret;
	return ret;
}

char GetNodeAsChar(ryml::NodeRef& parentNode, const char* nodeName)
{
	char ret = 0;
	ryml::NodeRef node = parentNode[nodeName];
	if (node.invalid())
	{
		cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
		return -1;
	}
	else
		node >> ret;
	return ret;
}

string GetNodeAsString(ryml::NodeRef& parentNode, const char* nodeName)
{
	string ret = "";
	ryml::NodeRef node = parentNode[nodeName];
	if (node.invalid())
	{
		cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
	}
	else
		node >> ret;
	return ret;
}

double GetNodeAsDouble(ryml::NodeRef& parentNode, const char* nodeName)
{
	double ret = -999.0;
	ryml::NodeRef node = parentNode[nodeName];
	if (node.invalid())
	{
		cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
		return -1;
	}
	else
		node >> ret;
	return ret;
}

float GetNodeAsFloat(ryml::NodeRef& parentNode, const char* nodeName)
{
	float ret = -999.0;
	ryml::NodeRef node = parentNode[nodeName];
	if (node.invalid())
	{
		cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
		return -1;
	}
	else
		node >> ret;
	return ret;
}
