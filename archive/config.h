#pragma once

#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>

std::string getConfig(const char* configFile,const char* vName)
{
	// std::ifstream is RAII, i.e. no need to call close
    std::ifstream cFile(configFile);
    if (cFile.is_open())
    {
        std::string line;
        while (getline(cFile, line)) 
        {
            line.erase(std::remove_if(line.begin(), line.end(), isspace),line.end());
            if (line[0] == '#' || line.empty()) continue;

            auto delimiterPos = line.find("=");
            auto name = line.substr(0, delimiterPos);
            auto value = line.substr(delimiterPos + 1);

            //Custom coding
            if (name == vName) 
			{
				return value;
			}
        }
    }
    else 
    {
        std::cerr << "Couldn't open config file for reading.\n";
    }
    return 0;
}
