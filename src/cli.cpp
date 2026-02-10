#include "cli.h"
#include "game.h"
#include <cstring>
#include <cstdlib>

// Encapsulated CLI state. We keep the original C-style API for callers
// but store parsed options in a small struct here.
namespace {
    CliOptions g_opts;
}

static void applyMapIfPresent() {
    if (g_opts.hasMap) {
        loadMapFromString(g_opts.map.c_str());
    }
}

void parseCommandLineArgs(int argc, char **argv) {
    // reset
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

        // Accept only the space-separated forms: "--map <value>" and
        // "--end <N>". Do NOT accept "--map=" or "--end=" forms.
        if (std::strcmp(arg, "--map") == 0) {
            if (ai + 1 < argc && argv[ai+1][0] != '\0' && argv[ai+1][0] != '-') {
                val = argv[++ai];
            } else {
                // missing or looks like another flag: ignore this --map
                continue;
            }
        }

        if (std::strcmp(arg, "--end") == 0) {
            if (ai + 1 < argc) {
                // validate that next argument is a valid integer (no extra chars)
                char *endptr = nullptr;
                long v = std::strtol(argv[ai+1], &endptr, 10);
                if (endptr != argv[ai+1] && *endptr == '\0') {
                    g_opts.end = static_cast<int>(v);
                    ++ai; // consume the numeric argument
                }
                // otherwise ignore invalid number
            }
            continue;
        }

        if (val) {
            g_opts.hasMap = true;
            g_opts.map.assign(val);
            // apply immediately and stop (original behavior expected one map)
            applyMapIfPresent();
            break;
        }
    }
}

// Backwards-compatible accessors
bool cli_shouldStart() { return g_opts.start; }
int cli_getEndGenerations() { return g_opts.end; }
bool cli_shouldReturnEndMap() { return g_opts.returnEnd; }
bool cli_shouldNoGui() { return g_opts.noGui; }

const CliOptions& cli_getOptions() { return g_opts; }

