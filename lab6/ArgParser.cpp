#include "ArgParser.h"

void ArgParser(int argc, char **argv, Arguments& args) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp("--date", argv[i]) == 0 || strcmp("-d", argv[i]) == 0) {
            if (i + 1 < argc) {
                args.date = argv[i + 1];
            }
        } else if (strcmp("--gui", argv[i]) == 0 || strcmp("-g", argv[i]) == 0) {
            args.gui = true;
        }

        else if (strcmp("--from", argv[i]) == 0 || strcmp("-f", argv[i]) == 0) {
            if (i + 1 < argc) {
                args.from = argv[i + 1];
            }
        } else if (strcmp("--to", argv[i]) == 0 || strcmp("-t", argv[i]) == 0) {
            if (i + 1 < argc) {
                args.to = argv[i + 1];
            }
        }
    }
}

