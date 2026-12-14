#include "NFDRSConfiguration.h"
#ifdef USE_CONFIG4CPP
#include <config4cpp/Configuration.h>
#include <config4cpp/SchemaValidator.h>
#include "NFDRSInitConfig.h"

using CONFIG4CPP_NAMESPACE::Configuration;
using CONFIG4CPP_NAMESPACE::ConfigurationException;
using CONFIG4CPP_NAMESPACE::SchemaValidator;
#endif

NFDRSConfigurationException::NFDRSConfigurationException(const char *str)
{
	m_str = new char[strlen(str) + 2];
	strcpy(m_str, str);

}

NFDRSConfigurationException::NFDRSConfigurationException(const NFDRSConfigurationException& other)
{
	m_str = new char[strlen(other.m_str) + 2];
	strcpy(m_str, other.m_str);
}

NFDRSConfigurationException::~NFDRSConfigurationException()
{
	if (m_str)
		delete[] m_str;
}

const char *NFDRSConfigurationException::c_str() const
{
	return m_str;
}

NFDRSConfiguration::NFDRSConfiguration()
{
	m_wantDiagnostics = false;
#ifdef USE_CONFIG4CPP
	m_cfg = Configuration::create();
#endif
}

NFDRSConfiguration::~NFDRSConfiguration()
{
#ifdef USE_CONFIG4CPP
	((Configuration *)m_cfg)->destroy();
#endif
}

#ifdef USE_CONFIG4CPP
void NFDRSConfiguration::parse(
	const char* cfgInput,
	const char* cfgScope/* = ""*/)// throw (NFDRSConfigurationException)
{
	Configuration *		cfg = (Configuration*)m_cfg;
	SchemaValidator		sv;

	try
	{
		if (strcmp(cfgInput, "") != 0)
		{
			cfg->parse(cfgInput);
		}
		cfg->setFallbackConfiguration(Configuration::INPUT_STRING,
			NFDRSInitConfig::getString());

		//--------
		// Perform schema validation.
		//--------
		sv.wantDiagnostics(m_wantDiagnostics);
		sv.parseSchema(NFDRSInitConfig::getSchema());
		sv.validate(cfg->getFallbackConfiguration(), "", "",
			SchemaValidator::FORCE_REQUIRED);
		sv.validate(cfg, cfgScope, "");
		//m_nfdrsParams.setStationID(cfg->lookupString(cfgScope, "stationID"));
		m_nfdrsParams.setAvgAnnualPrecip(cfg->lookupFloat(cfgScope, "avgAnnualPrecip"));
		const char *fm = cfg->lookupString(cfgScope, "fuelModel");
		if(strlen(fm) > 0)
			m_nfdrsParams.setFuelModel(fm[0]);
		m_nfdrsParams.setIsAnnual(cfg->lookupInt(cfgScope, "isAnnuals"));
		m_nfdrsParams.setMXD(cfg->lookupInt(cfgScope, "MXD"));
		m_nfdrsParams.setKbdiThreshold(cfg->lookupInt(cfgScope, "kbdiThreshold"));
		m_nfdrsParams.setLatitude(cfg->lookupFloat(cfgScope, "latitude"));
		//m_nfdrsParams.setLongitude(cfg->lookupFloat(cfgScope, "longitude"));
		m_nfdrsParams.setMaxSC(cfg->lookupInt(cfgScope, "maxSC"));
		m_nfdrsParams.setObsHour(cfg->lookupInt(cfgScope, "obsHour"));
		m_nfdrsParams.setSlopeClass(cfg->lookupInt(cfgScope, "slopeClass"));
		m_nfdrsParams.setStartKbdi(cfg->lookupInt(cfgScope, "startKBDI"));
		m_nfdrsParams.setUseCure(cfg->lookupInt(cfgScope, "useCure"));
		m_nfdrsParams.setUseLoadTransfer(cfg->lookupInt(cfgScope, "useLoadTransfer"));
		m_nfdrsParams.setTimeZoneOffsetHours(cfg->lookupInt(cfgScope, "timeZoneOffset"));

		CGSIParams gsiParams;
		gsiParams.setGsiAveragingPeriod(cfg->lookupInt(cfgScope, "gsi_opts.gsiAveragingDays"));
		gsiParams.setGsiDaylenMax(cfg->lookupFloat(cfgScope, "gsi_opts.gsiDayLenMax"));
		gsiParams.setGsiDaylenMin(cfg->lookupFloat(cfgScope, "gsi_opts.gsiDayLenMin"));
		gsiParams.setGsiHerbGreenup(cfg->lookupFloat(cfgScope, "gsi_opts.gsiHerbGreenup"));
		gsiParams.setGsiMax(cfg->lookupFloat(cfgScope, "gsi_opts.gsiMax"));
		gsiParams.setGsiTminMax(cfg->lookupFloat(cfgScope, "gsi_opts.gsiTminMax"));
		gsiParams.setGsiTminMin(cfg->lookupFloat(cfgScope, "gsi_opts.gsiTminMin"));
		gsiParams.setGsiVpdMax(cfg->lookupFloat(cfgScope, "gsi_opts.gsiVpdMax"));
		gsiParams.setGsiVpdMin(cfg->lookupFloat(cfgScope, "gsi_opts.gsiVpdMin"));
		gsiParams.setLiveFuelMoistureMax(cfg->lookupFloat(cfgScope, "gsi_opts.fuelMoistureMax"));
		gsiParams.setLiveFuelMoistureMin(cfg->lookupFloat(cfgScope, "gsi_opts.fuelMoistureMin"));
		gsiParams.setNumPrecipDays(cfg->lookupInt(cfgScope, "gsi_opts.gsiNumPrecipDays"));
		gsiParams.setRunningTotalPrecipMax(cfg->lookupFloat(cfgScope, "gsi_opts.gsiRTPrecipMax"));
		gsiParams.setRunningTotalPrecipMin(cfg->lookupFloat(cfgScope, "gsi_opts.gsiRTPrecipMin"));
		gsiParams.setUseVpdAverage(cfg->lookupInt(cfgScope, "gsi_opts.gsiUseVpdAvg"));
		gsiParams.setUseRTPrecip(cfg->lookupInt(cfgScope, "gsi_opts.gsiUseRTPrecip"));
		m_nfdrsParams.setGsiParams(gsiParams);
		CGSIParams herbParams;
		herbParams.setGsiAveragingPeriod(cfg->lookupInt(cfgScope, "herb_opts.gsiAveragingDays"));
		herbParams.setGsiDaylenMax(cfg->lookupFloat(cfgScope, "herb_opts.gsiDayLenMax"));
		herbParams.setGsiDaylenMin(cfg->lookupFloat(cfgScope, "herb_opts.gsiDayLenMin"));
		herbParams.setGsiHerbGreenup(cfg->lookupFloat(cfgScope, "herb_opts.gsiHerbGreenup"));
		herbParams.setGsiMax(cfg->lookupFloat(cfgScope, "herb_opts.gsiMax"));
		herbParams.setGsiTminMax(cfg->lookupFloat(cfgScope, "herb_opts.gsiTminMax"));
		herbParams.setGsiTminMin(cfg->lookupFloat(cfgScope, "herb_opts.gsiTminMin"));
		herbParams.setGsiVpdMax(cfg->lookupFloat(cfgScope, "herb_opts.gsiVpdMax"));
		herbParams.setGsiVpdMin(cfg->lookupFloat(cfgScope, "herb_opts.gsiVpdMin"));
		herbParams.setLiveFuelMoistureMax(cfg->lookupFloat(cfgScope, "herb_opts.fuelMoistureMax"));
		herbParams.setLiveFuelMoistureMin(cfg->lookupFloat(cfgScope, "herb_opts.fuelMoistureMin"));
		herbParams.setNumPrecipDays(cfg->lookupInt(cfgScope, "herb_opts.gsiNumPrecipDays"));
		herbParams.setRunningTotalPrecipMax(cfg->lookupFloat(cfgScope, "herb_opts.gsiRTPrecipMax"));
		herbParams.setRunningTotalPrecipMin(cfg->lookupFloat(cfgScope, "herb_opts.gsiRTPrecipMin"));
		herbParams.setUseVpdAverage(cfg->lookupInt(cfgScope, "herb_opts.gsiUseVpdAvg"));
		herbParams.setUseRTPrecip(cfg->lookupInt(cfgScope, "herb_opts.gsiUseRTPrecip"));
		m_nfdrsParams.setHerbParams(herbParams);
		CGSIParams woodyParams;
		woodyParams.setGsiAveragingPeriod(cfg->lookupInt(cfgScope, "woody_opts.gsiAveragingDays"));
		woodyParams.setGsiDaylenMax(cfg->lookupFloat(cfgScope, "woody_opts.gsiDayLenMax"));
		woodyParams.setGsiDaylenMin(cfg->lookupFloat(cfgScope, "woody_opts.gsiDayLenMin"));
		woodyParams.setGsiHerbGreenup(cfg->lookupFloat(cfgScope, "woody_opts.gsiHerbGreenup"));
		woodyParams.setGsiMax(cfg->lookupFloat(cfgScope, "woody_opts.gsiMax"));
		woodyParams.setGsiTminMax(cfg->lookupFloat(cfgScope, "woody_opts.gsiTminMax"));
		woodyParams.setGsiTminMin(cfg->lookupFloat(cfgScope, "woody_opts.gsiTminMin"));
		woodyParams.setGsiVpdMax(cfg->lookupFloat(cfgScope, "woody_opts.gsiVpdMax"));
		woodyParams.setGsiVpdMin(cfg->lookupFloat(cfgScope, "woody_opts.gsiVpdMin"));
		woodyParams.setLiveFuelMoistureMax(cfg->lookupFloat(cfgScope, "woody_opts.fuelMoistureMax"));
		woodyParams.setLiveFuelMoistureMin(cfg->lookupFloat(cfgScope, "woody_opts.fuelMoistureMin"));
		woodyParams.setNumPrecipDays(cfg->lookupInt(cfgScope, "woody_opts.gsiNumPrecipDays"));
		woodyParams.setRunningTotalPrecipMax(cfg->lookupFloat(cfgScope, "woody_opts.gsiRTPrecipMax"));
		woodyParams.setRunningTotalPrecipMin(cfg->lookupFloat(cfgScope, "woody_opts.gsiRTPrecipMin"));
		woodyParams.setUseVpdAverage(cfg->lookupInt(cfgScope, "woody_opts.gsiUseVpdAvg"));
		woodyParams.setUseRTPrecip(cfg->lookupInt(cfgScope, "woody_opts.gsiUseRTPrecip"));
		m_nfdrsParams.setWoodyParams(woodyParams);

		CDeadFuelMoistureParams oneHourParams;
		oneHourParams.setRadius(cfg->lookupFloat(cfgScope, "1hr_opts.radius"));
		oneHourParams.setAdsorptionRate(cfg->lookupFloat(cfgScope, "1hr_opts.adsorptionRate"));
		oneHourParams.setStickDensity(cfg->lookupFloat(cfgScope, "1hr_opts.stickDensity"));
		oneHourParams.setMaxLocalMoisture(cfg->lookupFloat(cfgScope, "1hr_opts.maxLocalMoisture"));
		oneHourParams.setDesortionRate(cfg->lookupFloat(cfgScope, "1hr_opts.desorptionRate"));
		oneHourParams.setMoistureSteps(cfg->lookupInt(cfgScope, "1hr_opts.moistureSteps"));
		oneHourParams.setStickNodes(cfg->lookupInt(cfgScope, "1hr_opts.stickNodes"));
		m_nfdrsParams.set1HourParams(oneHourParams);
		CDeadFuelMoistureParams tenHourParams;
		tenHourParams.setRadius(cfg->lookupFloat(cfgScope, "10hr_opts.radius"));
		tenHourParams.setAdsorptionRate(cfg->lookupFloat(cfgScope, "10hr_opts.adsorptionRate"));
		tenHourParams.setStickDensity(cfg->lookupFloat(cfgScope, "10hr_opts.stickDensity"));
		tenHourParams.setMaxLocalMoisture(cfg->lookupFloat(cfgScope, "10hr_opts.maxLocalMoisture"));
		tenHourParams.setDesortionRate(cfg->lookupFloat(cfgScope, "10hr_opts.desorptionRate"));
		tenHourParams.setMoistureSteps(cfg->lookupInt(cfgScope, "10hr_opts.moistureSteps"));
		tenHourParams.setStickNodes(cfg->lookupInt(cfgScope, "10hr_opts.stickNodes"));
		m_nfdrsParams.set10HourParams(tenHourParams);
		CDeadFuelMoistureParams hundredHourParams;
		hundredHourParams.setRadius(cfg->lookupFloat(cfgScope, "100hr_opts.radius"));
		hundredHourParams.setAdsorptionRate(cfg->lookupFloat(cfgScope, "100hr_opts.adsorptionRate"));
		hundredHourParams.setStickDensity(cfg->lookupFloat(cfgScope, "100hr_opts.stickDensity"));
		hundredHourParams.setMaxLocalMoisture(cfg->lookupFloat(cfgScope, "100hr_opts.maxLocalMoisture"));
		hundredHourParams.setDesortionRate(cfg->lookupFloat(cfgScope, "100hr_opts.desorptionRate"));
		hundredHourParams.setMoistureSteps(cfg->lookupInt(cfgScope, "100hr_opts.moistureSteps"));
		hundredHourParams.setStickNodes(cfg->lookupInt(cfgScope, "100hr_opts.stickNodes"));
		m_nfdrsParams.set100HourParams(hundredHourParams);
		CDeadFuelMoistureParams thousandHourParams;
		thousandHourParams.setRadius(cfg->lookupFloat(cfgScope, "1000hr_opts.radius"));
		thousandHourParams.setAdsorptionRate(cfg->lookupFloat(cfgScope, "1000hr_opts.adsorptionRate"));
		thousandHourParams.setStickDensity(cfg->lookupFloat(cfgScope, "1000hr_opts.stickDensity"));
		thousandHourParams.setMaxLocalMoisture(cfg->lookupFloat(cfgScope, "1000hr_opts.maxLocalMoisture"));
		thousandHourParams.setDesortionRate(cfg->lookupFloat(cfgScope, "1000hr_opts.desorptionRate"));
		thousandHourParams.setMoistureSteps(cfg->lookupInt(cfgScope, "1000hr_opts.moistureSteps"));
		thousandHourParams.setStickNodes(cfg->lookupInt(cfgScope, "1000hr_opts.stickNodes"));
		m_nfdrsParams.set1000HourParams(thousandHourParams);
		if (m_nfdrsParams.getFuelModel() == 'C' || m_nfdrsParams.getFuelModel() == 'c')//custom fuel model expected
		{
			CFuelModelParams fmParams;
			fmParams.setFuelModel(cfg->lookupString(cfgScope, "customFuelModel.FuelModel")[0]);
			fmParams.setDescription(cfg->lookupString(cfgScope, "customFuelModel.Description"));
			fmParams.setSG1(cfg->lookupInt(cfgScope, "customFuelModel.SG1"));
			fmParams.setSG10(cfg->lookupInt(cfgScope, "customFuelModel.SG10"));
			fmParams.setSG100(cfg->lookupInt(cfgScope, "customFuelModel.SG100"));
			fmParams.setSG1000(cfg->lookupInt(cfgScope, "customFuelModel.SG1000"));
			fmParams.setSGHerb(cfg->lookupInt(cfgScope, "customFuelModel.SGHERB"));
			fmParams.setSGWood(cfg->lookupInt(cfgScope, "customFuelModel.SGWOOD"));
			fmParams.setL1(cfg->lookupFloat(cfgScope, "customFuelModel.L1"));
			fmParams.setL10(cfg->lookupFloat(cfgScope, "customFuelModel.L10"));
			fmParams.setL100(cfg->lookupFloat(cfgScope, "customFuelModel.L100"));
			fmParams.setL1000(cfg->lookupFloat(cfgScope, "customFuelModel.L1000"));
			fmParams.setLHerb(cfg->lookupFloat(cfgScope, "customFuelModel.LHERB"));
			fmParams.setLWood(cfg->lookupFloat(cfgScope, "customFuelModel.LWOOD"));
			fmParams.setHD(cfg->lookupInt(cfgScope, "customFuelModel.HD"));
			fmParams.setDepth(cfg->lookupFloat(cfgScope, "customFuelModel.DEPTH"));
			fmParams.setLDrought(cfg->lookupFloat(cfgScope, "customFuelModel.LDROUGHT"));
			fmParams.setMXD(cfg->lookupInt(cfgScope, "customFuelModel.MXD"));
			fmParams.setSCM(cfg->lookupInt(cfgScope, "customFuelModel.SCM"));
			fmParams.setWNDFC(cfg->lookupFloat(cfgScope, "customFuelModel.WNDFC"));
			m_nfdrsParams.setFuelModelParams(fmParams);
		}
		//let's try dump to see what we get!
		//saveAs("Dummyfile.cfg");
	}
	catch (const ConfigurationException & ex) {
		throw NFDRSConfigurationException(ex.c_str());
		//throw ConfigurationException(ex.c_str());
		printf("%s\n", ex.c_str());
	}
}
#endif

void NFDRSConfiguration::saveAs(const char *fileName)
{
#ifdef USE_CONFIG4CPP
	CONFIG4CPP_NAMESPACE::StringBuffer strBuf;
	Configuration *		cfg = (Configuration*)m_cfg;
	cfg->dump(strBuf, false);
#endif	
}

#ifdef USE_RAPIDYAML
#include <string>
//#include <ryml.hpp>
//#include <ryml_std.hpp>
#include <c4/yml/file.hpp>
#include "yaml_util.h"
#include <iostream>

using namespace std;

int NFDRSConfiguration::parseYAML(const char* cfgName)
{
	std::string contents = ryml::file_get_contents<std::string>(cfgName);
	ryml::Tree tree = ryml::parse_in_arena(ryml::to_csubstr(contents)); // immutable (csubstr) overload
	ryml::NodeRef nfdrsInit = tree["NFDRS4Init"];
	if (nfdrsInit.invalid())
	{
		cout << "Expected \"NFDRS4Init\" header node, yaml file is not a valid NFDRS4Init yaml file" << endl;
		return -1;
	}
	double latitude = GetNodeAsDouble(nfdrsInit, "latitude");
	char fmVal = GetNodeAsChar(nfdrsInit, "fuelModel");
	int slopeClass = GetNodeAsInt(nfdrsInit, "slopeClass");
	double avgAnnualPrecip = GetNodeAsDouble(nfdrsInit, "avgAnnualPrecip");
	int isAnnuals = GetNodeAsInt(nfdrsInit, "isAnnuals");
	int kbdiThreshold = GetNodeAsInt(nfdrsInit, "kbdiThreshold");
	int startKBDI = GetNodeAsInt(nfdrsInit, "startKBDI");
	int MXD = GetNodeAsInt(nfdrsInit, "MXD");
	int obsHour = GetNodeAsInt(nfdrsInit, "obsHour");
	int timeZoneOffset = GetNodeAsInt(nfdrsInit, "timeZoneOffset");
	int maxSC = GetNodeAsInt(nfdrsInit, "maxSC");
	ryml::NodeRef gsiNode = nfdrsInit["gsiDefaults"];
	if (gsiNode.invalid())
	{
		cout << "Expected \"gsiDefaults\" node, yaml file is not a valid NFDRS4Init yaml file" << endl;
		return -1;
	}
	double GsiMax = GetNodeAsDouble(gsiNode, "gsiMax");
	double gsiGreenup = GetNodeAsDouble(gsiNode, "gisHerbGreenup");
	double gsiTminMin = GetNodeAsDouble(gsiNode, "gsiTminMin");
	double gsiTminMax = GetNodeAsDouble(gsiNode, "gsiTminMax");
	double gsiVpdMin = GetNodeAsDouble(gsiNode, "gsiVpdMin");
	double gsiVpdMax = GetNodeAsDouble(gsiNode, "gsiVpdMax");
	double gsiDayLenMin = GetNodeAsDouble(gsiNode, "gsiDayLenMin");
	double gsiDayLenMax = GetNodeAsDouble(gsiNode, "gsiDayLenMax");
	int gsiUseVpdAvg = GetNodeAsInt(gsiNode, "gsiUseVpdAvg");
	int gsiAveragingDays = GetNodeAsInt(gsiNode, "gsiAveragingDays");
	int gsiNumPrecipDays = GetNodeAsInt(gsiNode, "gsiNumPrecipDays");
	double gsiRTPrecipMin = GetNodeAsDouble(gsiNode, "gsiRTPrecipMin");
	double gsiRTPrecipMax = GetNodeAsDouble(gsiNode, "gsiRTPrecipMax");

	ryml::NodeRef herbNode = nfdrsInit["herbLiveFuelMoisture"];
	if (herbNode.invalid())
	{
		cout << "Expected \"herbLiveFuelMoisture\" node, yaml file is not a valid NFDRSInit yaml file" << endl;
		return -1;
	}
	double herbGsiMax = GetNodeAsDouble(herbNode, "gsiMax");
	double gisHerbGreenup = GetNodeAsDouble(herbNode, "gisHerbGreenup");
	double herbTminMin = GetNodeAsDouble(herbNode, "gsiTminMin");
	double herbTminMax = GetNodeAsDouble(herbNode, "gsiTminMax");
	double herbgsiVpdMin = GetNodeAsDouble(herbNode, "gsiVpdMin");
	double herbgsiVpdMax = GetNodeAsDouble(herbNode, "gsiVpdMax");
	double herbgsiDayLenMin = GetNodeAsDouble(herbNode, "gsiDayLenMin");
	double herbgsiDayLenMax = GetNodeAsDouble(herbNode, "gsiDayLenMax");
	int herbgsiUseVpdAvg = GetNodeAsInt(herbNode, "gsiUseVpdAvg");
	int herbgsiAveragingDays = GetNodeAsInt(herbNode, "gsiAveragingDays");
	int herbgsiNumPrecipDays = GetNodeAsInt(herbNode, "gsiNumPrecipDays");
	double herbgsiRTPrecipMin = GetNodeAsDouble(herbNode, "gsiRTPrecipMin");
	double herbgsiRTPrecipMax = GetNodeAsDouble(herbNode, "gsiRTPrecipMax");
	double herbfuelMoistureMin = GetNodeAsDouble(herbNode, "fuelMoistureMin");
	double herbfuelMoistureMax = GetNodeAsDouble(herbNode, "fuelMoistureMax");

	ryml::NodeRef woodyNode = nfdrsInit["woodyLiveFuelMoisture"];
	if (woodyNode.invalid())
	{
		cout << "Expected \"woodyLiveFuelMoisture\" node, yaml file is not a valid NFDRSInit yaml file" << endl;
		return -1;
	}
	double woody_GsiMax = GetNodeAsDouble(woodyNode, "gsiMax");
	double woody_gisHerbGreenup = GetNodeAsDouble(woodyNode, "gisHerbGreenup");
	double woody_TminMin = GetNodeAsDouble(woodyNode, "gsiTminMin");
	double woody_TminMax = GetNodeAsDouble(woodyNode, "gsiTminMax");
	double woody_gsiVpdMin = GetNodeAsDouble(woodyNode, "gsiVpdMin");
	double woody_gsiVpdMax = GetNodeAsDouble(woodyNode, "gsiVpdMax");
	double woody_gsiDayLenMin = GetNodeAsDouble(woodyNode, "gsiDayLenMin");
	double woody_gsiDayLenMax = GetNodeAsDouble(woodyNode, "gsiDayLenMax");
	int woody_gsiUseVpdAvg = GetNodeAsInt(woodyNode, "gsiUseVpdAvg");
	int woody_gsiAveragingDays = GetNodeAsInt(woodyNode, "gsiAveragingDays");
	int woody_gsiNumPrecipDays = GetNodeAsInt(woodyNode, "gsiNumPrecipDays");
	double woody_siRTPrecipMin = GetNodeAsDouble(woodyNode, "gsiRTPrecipMin");
	double woody_gsiRTPrecipMax = GetNodeAsDouble(woodyNode, "gsiRTPrecipMax");
	double woody_fuelMoistureMin = GetNodeAsDouble(woodyNode, "fuelMoistureMin");
	double woody_fuelMoistureMax = GetNodeAsDouble(woodyNode, "fuelMoistureMax");

	//dead fuel moistures
	ryml::NodeRef fmNode = nfdrsInit["oneHourDeadFuelMoisture"];
	if (fmNode.invalid())
	{
		cout << "Expected \"oneHourDeadFuelMoisture\" node, yaml file is not a valid NFDRSInit yaml file" << endl;
		return -1;
	}
	double radius = GetNodeAsDouble(fmNode, "radius");
	double adsorptionRate = GetNodeAsDouble(fmNode, "adsorptionRate");
	double stickDensity = GetNodeAsDouble(fmNode, "stickDensity");
	double maxLocalMoisture = GetNodeAsDouble(fmNode, "maxLocalMoisture");
	double desorptionRate = GetNodeAsDouble(fmNode, "desorptionRate");
	int moistureSteps = GetNodeAsInt(fmNode, "moistureSteps");
	int stickNodes = GetNodeAsInt(fmNode, "stickNodes");
	CDeadFuelMoistureParams oneHourParams;
	oneHourParams.setRadius(radius);
	oneHourParams.setAdsorptionRate(adsorptionRate);
	oneHourParams.setStickDensity(stickDensity);
	oneHourParams.setMaxLocalMoisture(maxLocalMoisture);
	oneHourParams.setDesortionRate(desorptionRate);
	oneHourParams.setMoistureSteps(moistureSteps);
	oneHourParams.setStickNodes(stickNodes);
	m_nfdrsParams.set1HourParams(oneHourParams);

	fmNode = nfdrsInit["tenHourDeadFuelMoisture"];
	if (fmNode.invalid())
	{
		cout << "Expected \"tenHourDeadFuelMoisture\" node, yaml file is not a valid NFDRSInit yaml file" << endl;
		return -1;
	}
	radius = GetNodeAsDouble(fmNode, "radius");
	adsorptionRate = GetNodeAsDouble(fmNode, "adsorptionRate");
	stickDensity = GetNodeAsDouble(fmNode, "stickDensity");
	maxLocalMoisture = GetNodeAsDouble(fmNode, "maxLocalMoisture");
	desorptionRate = GetNodeAsDouble(fmNode, "desorptionRate");
	moistureSteps = GetNodeAsInt(fmNode, "moistureSteps");
	stickNodes = GetNodeAsInt(fmNode, "stickNodes");
	CDeadFuelMoistureParams tenHourParams;
	tenHourParams.setRadius(radius);
	tenHourParams.setAdsorptionRate(adsorptionRate);
	tenHourParams.setStickDensity(stickDensity);
	tenHourParams.setMaxLocalMoisture(maxLocalMoisture);
	tenHourParams.setDesortionRate(desorptionRate);
	tenHourParams.setMoistureSteps(moistureSteps);
	tenHourParams.setStickNodes(stickNodes);
	m_nfdrsParams.set10HourParams(tenHourParams);

	fmNode = nfdrsInit["hundredHourDeadFuelMoisture"];
	if (fmNode.invalid())
	{
		cout << "Expected \"hundredHourDeadFuelMoisture\" node, yaml file is not a valid NFDRSInit yaml file" << endl;
		return -1;
	}
	radius = GetNodeAsDouble(fmNode, "radius");
	adsorptionRate = GetNodeAsDouble(fmNode, "adsorptionRate");
	stickDensity = GetNodeAsDouble(fmNode, "stickDensity");
	maxLocalMoisture = GetNodeAsDouble(fmNode, "maxLocalMoisture");
	desorptionRate = GetNodeAsDouble(fmNode, "desorptionRate");
	moistureSteps = GetNodeAsInt(fmNode, "moistureSteps");
	stickNodes = GetNodeAsInt(fmNode, "stickNodes");
	CDeadFuelMoistureParams hundredHourParams;
	hundredHourParams.setRadius(radius);
	hundredHourParams.setAdsorptionRate(adsorptionRate);
	hundredHourParams.setStickDensity(stickDensity);
	hundredHourParams.setMaxLocalMoisture(maxLocalMoisture);
	hundredHourParams.setDesortionRate(desorptionRate);
	hundredHourParams.setMoistureSteps(moistureSteps);
	hundredHourParams.setStickNodes(stickNodes);
	m_nfdrsParams.set100HourParams(hundredHourParams);

	fmNode = nfdrsInit["thousandHourDeadFuelMoisture"];
	if (fmNode.invalid())
	{
		cout << "Expected \"thousandHourDeadFuelMoisture\" node, yaml file is not a valid NFDRSInit yaml file" << endl;
		return -1;
	}
	radius = GetNodeAsDouble(fmNode, "radius");
	adsorptionRate = GetNodeAsDouble(fmNode, "adsorptionRate");
	stickDensity = GetNodeAsDouble(fmNode, "stickDensity");
	maxLocalMoisture = GetNodeAsDouble(fmNode, "maxLocalMoisture");
	desorptionRate = GetNodeAsDouble(fmNode, "desorptionRate");
	moistureSteps = GetNodeAsInt(fmNode, "moistureSteps");
	stickNodes = GetNodeAsInt(fmNode, "stickNodes");
	CDeadFuelMoistureParams thousandHourParams;
	thousandHourParams.setRadius(radius);
	thousandHourParams.setAdsorptionRate(adsorptionRate);
	thousandHourParams.setStickDensity(stickDensity);
	thousandHourParams.setMaxLocalMoisture(maxLocalMoisture);
	thousandHourParams.setDesortionRate(desorptionRate);
	thousandHourParams.setMoistureSteps(moistureSteps);
	thousandHourParams.setStickNodes(stickNodes);
	m_nfdrsParams.set1000HourParams(thousandHourParams);

	if (fmVal == 'C')
	{
		ryml::NodeRef fmNode = nfdrsInit["customFuelModel"];
		if (fmNode.invalid())
		{
			cout << "Error, fuelModel was listed as C but no \"customFuelModel\" entry found" << endl;
			return -2;
		}
		char fm = GetNodeAsChar(fmNode, "FuelModel");
		string desc = GetNodeAsString(fmNode, "Description");
		int sg1 = GetNodeAsInt(fmNode, "SG1");
		int sg10 = GetNodeAsInt(fmNode, "SG10");
		int sg100 = GetNodeAsInt(fmNode, "SG100");
		int sg1000 = GetNodeAsInt(fmNode, "SG1000");
		int sgHerb = GetNodeAsInt(fmNode, "SGHERB");
		int sgWood = GetNodeAsInt(fmNode, "SGWOOD");
		double l1 = GetNodeAsDouble(fmNode, "L1");
		double l10 = GetNodeAsDouble(fmNode, "L10");
		double l100 = GetNodeAsDouble(fmNode, "L100");
		double l1000 = GetNodeAsDouble(fmNode, "L1000");
		double lWood = GetNodeAsDouble(fmNode, "LWOOD");
		double lHerb = GetNodeAsDouble(fmNode, "LHERB");
		double depth = GetNodeAsDouble(fmNode, "DEPTH");
		int mxd = GetNodeAsInt(fmNode, "MXD");
		int hd = GetNodeAsInt(fmNode, "HD");
		int scm = GetNodeAsInt(fmNode, "SCM");
		double ldrought = GetNodeAsDouble(fmNode, "LDROUGHT");
		double wndfc = GetNodeAsDouble(fmNode, "WNDFC");

		CFuelModelParams fmParams;
		fmParams.setFuelModel(fm);
		fmParams.setDescription(desc.c_str());
		fmParams.setSG1(sg1);
		fmParams.setSG10(sg10);
		fmParams.setSG100(sg100);
		fmParams.setSG1000(sg1000);
		fmParams.setSGHerb(sgHerb);
		fmParams.setSGWood(sgWood);
		fmParams.setL1(l1);
		fmParams.setL10(l10);
		fmParams.setL100(l100);
		fmParams.setL1000(l1000);
		fmParams.setLHerb(lHerb);
		fmParams.setLWood(lWood);
		fmParams.setDepth(depth);
		fmParams.setMXD(mxd);
		fmParams.setHD(hd);
		fmParams.setSCM(scm);
		fmParams.setLDrought(ldrought);
		fmParams.setWNDFC(wndfc);
		m_nfdrsParams.setFuelModelParams(fmParams);
	}

	m_nfdrsParams.setLatitude(latitude);
	m_nfdrsParams.setFuelModel(fmVal);
	m_nfdrsParams.setSlopeClass(slopeClass);
	m_nfdrsParams.setAvgAnnualPrecip(avgAnnualPrecip);
	m_nfdrsParams.setIsAnnual(isAnnuals);
	m_nfdrsParams.setKbdiThreshold(kbdiThreshold);
	m_nfdrsParams.setStartKbdi(startKBDI);
	m_nfdrsParams.setMXD(MXD);
	m_nfdrsParams.setObsHour(obsHour);
	m_nfdrsParams.setTimeZoneOffsetHours(timeZoneOffset);
	m_nfdrsParams.setMaxSC(maxSC);
	CGSIParams gsi;
	gsi.setGsiMax(GsiMax);
	gsi.setGsiHerbGreenup(gsiGreenup);
	gsi.setGsiTminMin(gsiTminMin);
	gsi.setGsiTminMax(gsiTminMax);
	gsi.setGsiVpdMin(gsiVpdMin);
	gsi.setGsiVpdMax(gsiVpdMax);
	gsi.setGsiDaylenMin(gsiDayLenMin);
	gsi.setGsiDaylenMax(gsiDayLenMax);
	gsi.setUseVpdAverage(gsiUseVpdAvg);
	gsi.setGsiAveragingPeriod(gsiAveragingDays);
	gsi.setNumPrecipDays(gsiNumPrecipDays);
	gsi.setRunningTotalPrecipMin(gsiRTPrecipMin);
	gsi.setRunningTotalPrecipMax(gsiRTPrecipMax);
	m_nfdrsParams.setGsiParams(gsi);
	CGSIParams herb;
	herb.setGsiMax(herbGsiMax);
	herb.setGsiHerbGreenup(gisHerbGreenup);
	herb.setGsiTminMin(herbTminMin);
	herb.setGsiTminMax(herbTminMax);
	herb.setGsiVpdMin(herbgsiVpdMin);
	herb.setGsiVpdMax(herbgsiVpdMax);
	herb.setGsiDaylenMin(herbgsiDayLenMin);
	herb.setGsiDaylenMax(herbgsiDayLenMax);
	herb.setUseVpdAverage(herbgsiUseVpdAvg);
	herb.setGsiAveragingPeriod(herbgsiAveragingDays);
	herb.setNumPrecipDays(herbgsiNumPrecipDays);
	herb.setRunningTotalPrecipMin(herbgsiRTPrecipMin);
	herb.setRunningTotalPrecipMax(herbgsiRTPrecipMax);
	herb.setLiveFuelMoistureMin(herbfuelMoistureMin);
	herb.setLiveFuelMoistureMax(herbfuelMoistureMax);
	m_nfdrsParams.setHerbParams(herb);
	CGSIParams woody;
	woody.setGsiMax(woody_GsiMax);
	woody.setGsiHerbGreenup(woody_gisHerbGreenup);
	woody.setGsiTminMin(woody_TminMin);
	woody.setGsiTminMax(woody_TminMax);
	woody.setGsiVpdMin(woody_gsiVpdMin);
	woody.setGsiVpdMax(woody_gsiVpdMax);
	woody.setGsiDaylenMin(woody_gsiDayLenMin);
	woody.setGsiDaylenMax(woody_gsiDayLenMax);
	woody.setUseVpdAverage(woody_gsiUseVpdAvg);
	woody.setGsiAveragingPeriod(woody_gsiAveragingDays);
	woody.setNumPrecipDays(woody_gsiNumPrecipDays);
	woody.setRunningTotalPrecipMin(woody_siRTPrecipMin);
	woody.setRunningTotalPrecipMax(woody_gsiRTPrecipMax);
	woody.setLiveFuelMoistureMin(woody_fuelMoistureMin);
	woody.setLiveFuelMoistureMax(woody_fuelMoistureMax);
	m_nfdrsParams.setWoodyParams(woody);

	return 0;
}
#endif // USE_RAPIDYAML
