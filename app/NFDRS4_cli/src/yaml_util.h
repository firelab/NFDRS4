#include <ryml.hpp>
#include <ryml_std.hpp> // optional header, provided for std:: interop
#include <c4/yml/file.hpp>
#include <c4/yml/error.def.hpp>

ryml::Callbacks make_exception_callbacks();

int GetNodeAsInt(ryml::NodeRef& parentNode, const char* nodeName);
char GetNodeAsChar(ryml::NodeRef& parentNode, const char* nodeName);
std::string GetNodeAsString(ryml::NodeRef& parentNode, const char* nodeName);
double GetNodeAsDouble(ryml::NodeRef& parentNode, const char* nodeName);
float GetNodeAsFloat(ryml::NodeRef& parentNode, const char* nodeName);

class YamlException : public std::runtime_error {
public:
	size_t line;
	size_t col;
	size_t offset;

	YamlException(const std::string& formatted_msg, ryml::Location loc = {})
		: std::runtime_error(formatted_msg)
		, line(loc.line)
		, col(loc.col)
		, offset(loc.offset) {
	}
};

class YamlParserException : public YamlException {
	using YamlException::YamlException;
};

class YamlRepresentationException : public YamlException {
	using YamlException::YamlException;
};
