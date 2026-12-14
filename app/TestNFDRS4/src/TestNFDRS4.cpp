#include "nfdrs4.h"
#include "fw21.h"
#include <chrono>

void Usage()
{
	std::cout << "TestNFDRS4 takes 12 parameters" << std::endl;
	std::cout << "TestNFDRS4 [latitude] [fuelModel] [slopeClass] [avgAnnualPrecip] [useLoadTransfer] [useCuring] [isAnnual] [kbdiThreshold] [stationID] [tzOffset] [inputFW21] [outFileName]" << std::endl;
	std::cout << "Where:" << std::endl;
	std::cout << "[latitude] is a floating point number representing the site latitude" << std::endl;
	std::cout << "[fuelModel] is the single character NFDRS4 fuel model" << std::endl;
	std::cout << "[slopeClass] is an integer representing the site NFDRS slope class" << std::endl;
	std::cout << "[avgAnnualPrecip] is a floating point number representing the site average annual precipitation" << std::endl;
	std::cout << "[useLoadTransfer] is a boolean integer representing whether to use load transfer" << std::endl;
	std::cout << "[useCuring] is a boolean integer representing whether to use curing" << std::endl;
	std::cout << "[isAnnual] is a boolean integer representing whether herbs are annuals" << std::endl;
	std::cout << "[kbdiThreshold] is an integer representing the site KBDI threshold" << std::endl;
	std::cout << "[StationID] is character string representing the stationID to process from the [inputFW21] file" << std::endl;
	std::cout << "[tzOffset] is an integer representing the site timezone offeset in hours from GMT" << std::endl;
	std::cout << "[inputFW21] is the input FW21 weather file" << std::endl;
	std::cout << "[outFileName] is the name of the results output file. Any directories in [outFileName] must exist!" << std::endl;
}

int main(int argc, char* argv[])
{
	if (argc < 12)
	{
		Usage();
		return -1;
	}

	double latitude = atof(argv[1]);
	char fuelModel = argv[2][0];
	int slopeClass = atoi(argv[3]);
	double avgPcp = atof(argv[4]);
	bool useLT = atoi(argv[5]) == 0 ? false : true;
	bool useCuring = atoi(argv[6]) == 0 ? false : true;
	bool isAnnual = atoi(argv[7]) == 0 ? false : true;
	int kbdiThreshold = atoi(argv[8]);
	std::string staID = argv[9];
	int tzOffset = atoi(argv[10]);
	std::string inputName = argv[11];
	std::string outputName = argv[12];

	CFW21Data FW21data;
	int status = FW21data.LoadFile(inputName.c_str(), staID, tzOffset, false);
	if (status != 0)
	{
		printf("Error loading %s as FW21 file\n", inputName.c_str());
		return 2;
	}
	NFDRS4 fw21Calc;
	fw21Calc.Init(latitude, fuelModel, slopeClass, avgPcp, useLT, useCuring, isAnnual, kbdiThreshold);
	FILE* allOut = fopen(outputName.c_str(), "wt");
	if (!allOut)
	{
		std::cout << "Error opening " << outputName << std::endl;
		return -2;
	}
	for (int fieldNum = CFW21Data::FW21_STATION; fieldNum < CFW21Data::FW21_TEMPC; fieldNum++)
	{
		if (fieldNum == 0)
			fprintf(allOut, "%s", CFW21Data::GetFieldName((CFW21Data::FW21FIELDS)fieldNum).c_str());
		else
			fprintf(allOut, ",%s", CFW21Data::GetFieldName((CFW21Data::FW21FIELDS)fieldNum).c_str());
	}
	fprintf(allOut, "\n");

	auto clockStart = std::chrono::high_resolution_clock::now();
	for (size_t r = 0; r < FW21data.GetNumRecs(); r++)
	{
		FW21Record fw21Rec = FW21data.GetRec(r);
		if (fw21Rec.GetStation() != staID)
			continue;
		fw21Calc.Update(fw21Rec.GetYear(), fw21Rec.GetMonth(), fw21Rec.GetDay(), fw21Rec.GetHour(), fw21Rec.GetTemp(), fw21Rec.GetRH(), fw21Rec.GetPrecip(),
			fw21Rec.GetSolarRadiation(), fw21Rec.GetWindSpeed(), fw21Rec.GetSnowFlag());
		fprintf(allOut, "%s,%s,%.1lf,%.1lf,%.3lf,%.1lf,%d,%.1lf,%d,%.1lf,%d,%.10lf,"
			"%.10lf,%.10lf,%.10lf,%.10lf,%.10lf,%.10lf,%.2lf,%.2lf,%.2lf,%.2lf,%.10lf,%d\n",
			fw21Rec.GetStation().c_str(),
			FW21data.DateToOriginal(fw21Rec.GetDateTime(), fw21Rec.GetTimeZoneOffset()).c_str(),
			fw21Rec.GetTemp(), fw21Rec.GetRH(), fw21Rec.GetPrecip(), fw21Rec.GetWindSpeed(), fw21Rec.GetWindAzimuth(), fw21Rec.GetSolarRadiation(),
			fw21Rec.GetSnowFlag(), fw21Rec.GetGustSpeed(), fw21Rec.GetGustAzimuth(),
			fw21Calc.MC1, fw21Calc.MC10, fw21Calc.MC100, fw21Calc.MC1000, fw21Calc.MCHERB, fw21Calc.MCWOOD, fw21Calc.GetFuelTemperature(),
			fw21Calc.BI, fw21Calc.ERC, fw21Calc.SC, fw21Calc.IC, fw21Calc.m_GSI, fw21Calc.KBDI);

	}
	auto clockEnd = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double> runTime = clockEnd - clockStart;

	std::cout << "Total run time: " << runTime.count() << std::endl;






	fclose(allOut);
	return 0;
}

