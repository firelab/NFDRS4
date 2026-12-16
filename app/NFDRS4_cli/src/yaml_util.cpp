#include "yaml_util.h"
#include <stdexcept>
#include <string>
#include <iostream>

using namespace std;

// 2. Build a Callbacks object that formats and throws your exceptions
ryml::Callbacks make_exception_callbacks() {
	ryml::Callbacks cb = ryml::get_callbacks(); // Preserve existing allocators

	// Triggered on general/internal errors
	cb.set_error_basic([](ryml::csubstr msg, ryml::ErrorDataBasic const& errdata, void*) {
		std::string full_msg;
		ryml::err_basic_format([&](ryml::csubstr s) { full_msg.append(s.str, s.len); }, msg, errdata);
		throw YamlException(full_msg, errdata.location);
		});

	// Triggered on malformed YAML syntax (analogous to YAML::ParserException)
	cb.set_error_parse([](ryml::csubstr msg, ryml::ErrorDataParse const& errdata, void*) {
		std::string full_msg;
		ryml::err_parse_format([&](ryml::csubstr s) { full_msg.append(s.str, s.len); }, msg, errdata);
		throw YamlParserException(full_msg, errdata.ymlloc);
		});

	// Triggered on invalid tree lookups/conversions (analogous to YAML::RepresentationException)
	cb.set_error_visit([](ryml::csubstr msg, ryml::ErrorDataVisit const& errdata, void*) {
		std::string full_msg;
		ryml::err_visit_format([&](ryml::csubstr s) { full_msg.append(s.str, s.len); }, msg, errdata);
		throw YamlRepresentationException(full_msg);
		});

	return cb;
}




int GetNodeAsInt(ryml::NodeRef& parentNode, const char* nodeName)
{
	int ret = -999;
	try {
		ryml::NodeRef node = parentNode[nodeName];
		if (!node.valid() || !node.readable())
		{
			cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
			return ret;
		}
		else
			node >> ret;
	}
	catch (const YamlParserException& e) {
		std::cerr << "Parse error at line " << e.line << ", col " << e.col << ":\n"
			<< e.what() << '\n';
	}
	catch (const YamlException& e) {
		std::cerr << "YAML error: " << e.what() << '\n';
	}
	return ret;
}

char GetNodeAsChar(ryml::NodeRef& parentNode, const char* nodeName)
{
	char ret = 0;
	try
	{
		ryml::NodeRef node = parentNode[nodeName];
		if (!node.valid() || !node.readable())
		{
			cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
			return -1;
		}
		else
			node >> ret;
	}
	catch (const YamlParserException& e) {
		std::cerr << "Parse error at line " << e.line << ", col " << e.col << ":\n"
			<< e.what() << '\n';
	}
	catch (const YamlException& e) {
		std::cerr << "YAML error: " << e.what() << '\n';
	}
	return ret;
}

string GetNodeAsString(ryml::NodeRef& parentNode, const char* nodeName)
{
	string ret = "";
	try
	{
		ryml::NodeRef node = parentNode[nodeName];
		if (!node.valid() || !node.readable())
		{
			cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
		}
		else
			node >> ret;
	}
	catch (const YamlParserException& e) {
		std::cerr << "Parse error at line " << e.line << ", col " << e.col << ":\n"
			<< e.what() << '\n';
	}
	catch (const YamlException& e) {
		std::cerr << "YAML error: " << e.what() << '\n';
	}
return ret;
}

double GetNodeAsDouble(ryml::NodeRef& parentNode, const char* nodeName)
{
	double ret = -999.0;
	try
	{
		ryml::NodeRef node = parentNode[nodeName];
		if (!node.valid() || !node.readable())
		{
			cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
			return ret;
		}
		else
			node >> ret;
	}
	catch (const YamlParserException& e) {
		cout << "Parse error at line " << e.line << ", col " << e.col << ":\n"
			<< e.what() << '\n';
	}
	catch (const YamlException& e) {
		cout << "YAML error: " << e.what() << '\n';
	}
	return ret;
}

float GetNodeAsFloat(ryml::NodeRef& parentNode, const char* nodeName)
{
	float ret = -999.0;
	try
	{
		ryml::NodeRef node = parentNode[nodeName];
		if (!node.valid() || !node.readable())
		{
			cout << "Expected \"" << nodeName << "\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
			return ret;
		}
		else
			node >> ret;
	}
	catch (const YamlParserException& e) {
		std::cerr << "Parse error at line " << e.line << ", col " << e.col << ":\n"
			<< e.what() << '\n';
	}
	catch (const YamlException& e) {
		std::cerr << "YAML error: " << e.what() << '\n';
	}
	return ret;
}
