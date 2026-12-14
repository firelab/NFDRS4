#include <ryml.hpp>
#include <ryml_std.hpp> // optional header, provided for std:: interop
//#include <c4/format.hpp> // needed for the examples below
//#include <c4/format_base64.hpp> // needed for the examples below
#include <c4/yml/file.hpp>


int GetNodeAsInt(ryml::NodeRef& parentNode, const char* nodeName);
char GetNodeAsChar(ryml::NodeRef& parentNode, const char* nodeName);
std::string GetNodeAsString(ryml::NodeRef& parentNode, const char* nodeName);
double GetNodeAsDouble(ryml::NodeRef& parentNode, const char* nodeName);
float GetNodeAsFloat(ryml::NodeRef& parentNode, const char* nodeName);
