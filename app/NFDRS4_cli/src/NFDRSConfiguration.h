#pragma once
#include "CNFDRSParams.h"

class NFDRSConfigurationException
{
public:
	NFDRSConfigurationException(const char *str);
	NFDRSConfigurationException(const NFDRSConfigurationException& other);
	~NFDRSConfigurationException();

	const char *c_str() const;//Accessor

private:
	char * m_str;

//--------
// Not implemented
//--------
	NFDRSConfigurationException();
	NFDRSConfigurationException operator = (const NFDRSConfigurationException &);
};

class NFDRSConfiguration
{
public:
	NFDRSConfiguration();
	~NFDRSConfiguration();
	void saveAs(const char *fileName);
#ifdef USE_CONFIG4CPP
	void parse(
		const char* cfgInput,
		const char* cfgScope = "");
#endif
#ifdef USE_RAPIDYAML
	int parseYAML(const char *cfgName);
#endif // USE_RAPIDYAML

	const CNFDRSParams getNFDRSParams() { return m_nfdrsParams; }

private:
	void * m_cfg;
	bool m_wantDiagnostics;

	CNFDRSParams m_nfdrsParams;

};

