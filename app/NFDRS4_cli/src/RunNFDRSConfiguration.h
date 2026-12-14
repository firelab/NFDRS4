#pragma once
#include <string>

class RunNFDRSConfigurationException
{
public:
	RunNFDRSConfigurationException(const char *str);
	RunNFDRSConfigurationException(const RunNFDRSConfigurationException& other);
	~RunNFDRSConfigurationException();

	const char *c_str() const;//Accessor

private:
	char *m_str;

	//--------
	// Not implemented
	//--------
	RunNFDRSConfigurationException();
	RunNFDRSConfigurationException operator=(const RunNFDRSConfigurationException &);
};

class RunNFDRSConfiguration
{
public:
	RunNFDRSConfiguration(bool wantDiagnostics = false);
	~RunNFDRSConfiguration();

#ifdef USE_CONFIG4CPP
	void parse(
		const char* cfgInput,
		const char* cfgScope = "");// throw (RunNFDRSConfigurationException);
#endif
#ifdef USE_RAPIDYAML
	int parseYAML(const char* configFile);
#endif
	//--------
	// Acccessors for configuration variables.
	//--------
	std::string getStationID() { return m_stationID; }
	std::string getInitFile() { return m_initFile; }
	std::string	getWxFile() { return m_wxFile; }
	std::string	getLoadStateFile() { return m_loadStateFile; }
	std::string	getSaveStateFile() { return m_saveStateFile; }
	std::string	getAllOutputsFile() { return m_allOutputsFile; }
	std::string	getIndexOutputFile() { return m_indexOutputFile; }
	std::string	getFuelMoisturesOutputsFile() { return m_fuelMoisturesOutputsFile; }
	int getOutputInterval() { return m_outputInterval; }
	int getUseStoredOutputs() { return m_bUseStoredOutputs; }
private:
	void * m_cfg;
	bool m_wantDiagnostics;

	//instance variables
	std::string m_stationID;
	std::string m_initFile;
	std::string m_wxFile;
	std::string m_loadStateFile;
	std::string m_saveStateFile;
	std::string m_allOutputsFile;
	std::string m_indexOutputFile;
	std::string m_fuelMoisturesOutputsFile;
	int m_outputInterval;//0 = hourly(each record), 1 = daily
	int m_bUseStoredOutputs; //non-zero value causes NFDRS4_cli to bypass Nelson and GSI models
	//--------
	// Not implemented
	//--------
	RunNFDRSConfiguration & operator=(const RunNFDRSConfiguration &);
	RunNFDRSConfiguration(const RunNFDRSConfiguration &);
};

