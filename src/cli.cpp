#include "cli.h"
#include "game.h"
#include <cstring>
#include <cstdlib>



namespace {
    CliOptions g_opts;
}

static void applyMapIfPresent() {
    if (g_opts.hasMap) {
        loadMapFromString(g_opts.map.c_str());
    }
}

void parseCommandLineArgs(int argc, char **argv) {
    
    g_opts = CliOptions{};

    for (int ai = 1; ai < argc; ++ai) {
        const char *arg = argv[ai];
        const char *val = nullptr;

        if (std::strcmp(arg, "--start") == 0) {
            g_opts.start = true;
            continue;
        }

        if (std::strcmp(arg, "--return-end-map") == 0) {
            g_opts.returnEnd = true;
            continue;
        }

        if (std::strcmp(arg, "--no-gui") == 0) {
            g_opts.noGui = true;
            continue;
        }

        
        
        if (std::strcmp(arg, "--map") == 0) {
            if (ai + 1 < argc && argv[ai+1][0] != '\0' && argv[ai+1][0] != '-') {
                val = argv[++ai];
            } else {
                
                continue;
            }
        }

        if (std::strcmp(arg, "--end") == 0) {
            if (ai + 1 < argc) {
                
                char *endptr = nullptr;
                long v = std::strtol(argv[ai+1], &endptr, 10);
                if (endptr != argv[ai+1] && *endptr == '\0') {
                    g_opts.end = static_cast<int>(v);
                    ++ai; 
                }
                
            }
            continue;
        }

        if (val) {
            g_opts.hasMap = true;
            g_opts.map.assign(val);
            
            applyMapIfPresent();
            break;
        }
    }
}


bool cli_shouldStart() { return g_opts.start; }
int cli_getEndGenerations() { return g_opts.end; }
bool cli_shouldReturnEndMap() { return g_opts.returnEnd; }
bool cli_shouldNoGui() { return g_opts.noGui; }

const CliOptions& cli_getOptions() { return g_opts; }


