#pragma once

#include <string>








void parseCommandLineArgs(int argc, char **argv);


bool cli_shouldStart();
int cli_getEndGenerations();
bool cli_shouldReturnEndMap();
bool cli_shouldNoGui();


struct CliOptions {
	bool start = false;
	int end = 0;
	bool returnEnd = false;
	bool hasMap = false;
	std::string map;
	bool noGui = false;
};

const CliOptions& cli_getOptions();


