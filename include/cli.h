#pragma once

#include <string>

// Simple CLI interface. Keeps the old C-style functions for compatibility
// but encapsulates state in an Options struct internally.
// Supported options:
//--map ...       -> calls loadMapFromString(payload)
//   --start                                -> start simulation immediately (not edit mode)
//   --end <N>                              -> run for N generations then exit
//   --return-end-map                       -> print final map to stdout after exiting
void parseCommandLineArgs(int argc, char **argv);

// Query parsed options (backwards compatible)
bool cli_shouldStart();
int cli_getEndGenerations();
bool cli_shouldReturnEndMap();
bool cli_shouldNoGui();

// Optional: get the parsed CLI options as a struct
struct CliOptions {
	bool start = false;
	int end = 0;
	bool returnEnd = false;
	bool hasMap = false;
	std::string map;
	bool noGui = false;
};

const CliOptions& cli_getOptions();

