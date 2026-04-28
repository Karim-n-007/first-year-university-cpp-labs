#pragma once

#include "cache.h"

#ifndef ARGPARSER_H
#define ARGPARSER_H


void ArgParser(int argc, char **argv, Arguments& args);

void PrintWays(Path& path, NamesCache& files);

int run(int argc, char **argv);



#endif //ARGPARSER_H
