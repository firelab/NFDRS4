#include "RunNFDRSConfiguration.h"
#ifdef USE_CONFIG4CPP
#include "config4cpp/Configuration.h"
#include "config4cpp/SchemaValidator.h"
#endif
//#include <stdio.h>
//#include <string.h>

#ifdef USE_CONFIG4CPP
using CONFIG4CPP_NAMESPACE::Configuration;
using CONFIG4CPP_NAMESPACE::ConfigurationException;
using CONFIG4CPP_NAMESPACE::SchemaValidator;
#endif
//class RunNFDRSConfigurationException
RunNFDRSConfigurationException::RunNFDRSConfigurationException(const char *str)
{
	m_str = new char[strlen(str) + 1];
	strcpy(m_str, str);

}

RunNFDRSConfigurationException::RunNFDRSConfigurationException(const RunNFDRSConfigurationException& other)
{
	m_str = new char[strlen(other.m_str) + 1];
	strcpy(m_str, other.m_str);
}

RunNFDRSConfigurationException::~RunNFDRSConfigurationException()
{
	if (m_str)
		delete[] m_str;
}

const char *RunNFDRSConfigurationException::c_str() const
{
	return m_str;
}

//class RunNFDRSConfiguration

RunNFDRSConfiguration::RunNFDRSConfiguration(bool wantDiagnostics/* = false*/)
{
	m_wantDiagnostics = wantDiagnostics;
#ifdef USE_CONFIG4CPP
	m_cfg = Configuration::create();
#endif
	m_stationID = "";
	m_initFile = "";
	m_wxFile = "";
	m_loadStateFile = "";
	m_saveStateFile = "";
	m_allOutputsFile = "";
	m_indexOutputFile = "";
	m_fuelMoisturesOutputsFile = "";
	m_outputInterval = 0;//default to hourly
	m_bUseStoredOutputs = 0;
}

RunNFDRSConfiguration::~RunNFDRSConfiguration()
{
#ifdef USE_CONFIG4CPP
	((Configuration *)m_cfg)->destroy();
#endif
	m_stationID = "";
	m_initFile = "";
	m_wxFile = "";
	m_loadStateFile = "";
	m_saveStateFile = "";
	m_allOutputsFile = "";
	m_indexOutputFile = "";
	m_fuelMoisturesOutputsFile = "";
	m_outputInterval = 0;//default to hourly
	m_bUseStoredOutputs = 0;
}

#ifdef USE_CONFIG4CPP
void RunNFDRSConfiguration::parse(
	const char *	cfgInput,
	const char *	cfgScope/* = ""*/)// throw (RunNFDRSConfigurationException)
{
	Configuration *		cfg = (Configuration*)m_cfg;
	SchemaValidator		sv;

	try 
	{
		if (strcmp(cfgInput, "") != 0) 
		{
			cfg->parse(cfgInput);
		}

		//--------
		// Perform schema validation.
		//--------
		sv.wantDiagnostics(m_wantDiagnostics);
		//sv.parseSchema(RunNFDRSConfiguration::getSchema());
		//sv.validate(cfg->getFallbackConfiguration(), "", "",
		//	SchemaValidator::FORCE_REQUIRED);
		//sv.validate(cfg, cfgScope, "");
		m_stationID = cfg->lookupString(cfgScope, "stationID");
		m_initFile = cfg->lookupString(cfgScope, "initFile");
		m_wxFile = cfg->lookupString(cfgScope, "wxFile");
		m_loadStateFile = cfg->lookupString(cfgScope, "loadFromStateFile");
		m_saveStateFile = cfg->lookupString(cfgScope, "saveToStateFile");
		m_allOutputsFile = cfg->lookupString(cfgScope, "allOutputsFile");
		m_indexOutputFile = cfg->lookupString(cfgScope, "indexOutputFile");
		m_fuelMoisturesOutputsFile = cfg->lookupString(cfgScope, "fuelMoisturesOutputFile");
		m_outputInterval = cfg->lookupInt(cfgScope, "outputInterval");
		m_bUseStoredOutputs = cfg->lookupInt(cfgScope, "useStoredOutputs");
	}
	catch (const ConfigurationException & ex) {
		//do nothing but print the message
		throw RunNFDRSConfigurationException(ex.c_str());
		printf("%s\n", ex.c_str());
	}

}
#endif

#ifdef USE_RAPIDYAML
#include <string>
//#include <ryml.hpp>
//#include <ryml_std.hpp>
#include <c4/yml/file.hpp>
#include "yaml_util.h"
#include <iostream>

using namespace std;

int RunNFDRSConfiguration::parseYAML(const char* configFile)
{
	static ryml::Callbacks callbacks = make_exception_callbacks(); // use default callback members
	std::string contents = ryml::file_get_contents<std::string>(configFile);
	ryml::Tree tree = ryml::parse_in_arena(ryml::to_csubstr(contents)); // immutable (csubstr) overload
	tree.callbacks(callbacks);
	ryml::NodeRef node = tree["NFDRS4_cli_init"];
	if (!node.valid() || !node.readable())
	{
		cout << "Expected \"NFDRS4_cli_init\" header node, yaml file is not a valid NFDRS4_cli_init yaml file" << endl;
		return -1;
	}

	string initFile = GetNodeAsString(node, "NFDRS4InitFile");
	if (initFile.length() <= 0)
	{
		cout << "Error, no 'NFDRS4InitFile' in " << configFile << endl;
		return -1;
	}
	string wxFile = GetNodeAsString(node, "wxFile");
	if (wxFile.length() <= 0)
	{
		cout << "Error, no 'wxFile' in " << configFile << endl;
		return -1;
	}
	string loadFromStateFile = GetNodeAsString(node, "loadFromStateFile");
	string saveToStateFile = GetNodeAsString(node, "saveToStateFile");
	string allOutputsFile = GetNodeAsString(node, "allOutputsFile");
	string indexOutputsFile = GetNodeAsString(node, "indexOutputFile");
	string fuelMoisturesOutputFile = GetNodeAsString(node, "fuelMoisturesOutputFile");
	int outputInterval = GetNodeAsInt(node, "outputInterval");
	if (outputInterval < 0)
		outputInterval = 0;
	int useStoredOutputs = GetNodeAsInt(node, "useStoredOutputs");
	if (useStoredOutputs < 0)
		useStoredOutputs = 0;
	string stnID = GetNodeAsString(node, "stationID");
	if(stnID.length() <= 0)
	{
		cout << "Error, 'stationID' either missing or blank" << endl;
		return -1;
	}

	m_stationID = stnID.c_str();
	m_initFile = initFile.c_str();
	m_wxFile = wxFile.c_str();
	m_loadStateFile = loadFromStateFile.c_str();
	m_saveStateFile = saveToStateFile.c_str();
	m_allOutputsFile = allOutputsFile.c_str();
	m_indexOutputFile = indexOutputsFile.c_str();
	m_fuelMoisturesOutputsFile = fuelMoisturesOutputFile.c_str();
	m_outputInterval = outputInterval;
	m_bUseStoredOutputs = useStoredOutputs;
	return 0;
}
#endif