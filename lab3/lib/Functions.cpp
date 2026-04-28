#include <DynamicArray.cpp>

#include <cstring>
#include <cstdlib>


int32_t Max(int32_t a, int32_t b) {
    if (a > b) {
        return a;
    }
    
    return b;
}

int32_t Min(int32_t a, int32_t b) {
    if (a < b) {
        return a;
    }

    return b;
}

struct Arguments {
    const char* inputFilePath;
    const char* outputDirPath;
    int32_t maxIterations = 0;
    int32_t frequency = 0;
};

struct coord {
    int32_t x;
    int32_t y;
    uint64_t sand;
};

void Crumble(int32_t**& arr, size_t i, size_t j) {
    arr[i][j-1] += arr[i][j] / 4;
    arr[i-1][j] += arr[i][j] / 4;
    arr[i][j+1] += arr[i][j] / 4;
    arr[i+1][j] += arr[i][j] / 4;

    arr[i][j] %= 4;
}

void Sandpile(int32_t**& arr, int32_t& rows, int32_t& cols, Arguments& arg) {
    bool unstable = true;
    bool zero_max_iteration = (arg.maxIterations == 0);
    bool zero_freq = (arg.frequency == 0);
    uint32_t count = 0;
    int count2 = 0;
    while (unstable) {
        unstable = false;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (arr[i][j] >= 4) {
                    if ((i == 0) && (j == 0)) {
                        unstable = true;
                        ResizeArr(arr,rows,cols,Direction::Left);
                        ResizeArr(arr,rows,cols,Direction::Up);

                        i += kEXTEND_SIZE;
                        j += kEXTEND_SIZE;

                        Crumble(arr, i, j);
                    } else if ((i == 0) && (j != 0)) {
                        unstable = true;
                        ResizeArr(arr,rows,cols,Direction::Up);

                        i += kEXTEND_SIZE;

                        Crumble(arr, i, j);
                    } else if ((i == 0) && (j == (cols - 1))) {
                        unstable = true;
                        ResizeArr(arr,rows,cols,Direction::Up);
                        ResizeArr(arr,rows,cols,Direction::Right);
                        
                        i += kEXTEND_SIZE;

                        Crumble(arr, i, j);
                    } else if ((i != 0) && (j == 0)) {
                        unstable = true;
                        ResizeArr(arr,rows,cols,Direction::Left);

                        j += kEXTEND_SIZE;

                        Crumble(arr, i, j);
                    } else if ((i != 0) && (j == (cols - 1)) ) {
                        unstable = true;
                        ResizeArr(arr,rows,cols,Direction::Right);

                        Crumble(arr, i, j);
                    } else if (i == (rows - 1)) {
                        unstable = true;
                        ResizeArr(arr,rows,cols,Direction::Down);

                        Crumble(arr, i, j);
                    }
                    else {
                        unstable = true;
                        Crumble(arr, i, j);
                    }
                }
            }
        }
        if (zero_max_iteration == false) {
            count++;

            if (count == arg.maxIterations) {
                break;
            }
        }

        if (zero_freq == false) {
            count2++;

            if (count2 % arg.frequency == 0) {
                size_t path_len = strlen(arg.outputDirPath) + strlen("/Photo") + 20 + strlen(".bmp") + 1;
                char* path_to_bmp = (char*)malloc(path_len * sizeof(char));

                char iteration[20];
                sprintf(iteration, "%d", count2);

                strcpy(path_to_bmp, arg.outputDirPath);
                strcat(path_to_bmp, "/Photo");
                strcat(path_to_bmp, iteration);
                strcat(path_to_bmp, ".bmp");


                ConvertToBmp(path_to_bmp,arr,rows,cols);
            }
            
        }
    }
}

inline int32_t GetSizeCoords(const char* path_to_file) {
    std::ifstream read;
    read.open(path_to_file);
    int32_t count = 0;

    if (read.is_open()) {
        char* s = new char[255];

        while (!read.eof()) {
            read.getline(s, 255, '\n');
            count++;
        }
    } else {
        std::cerr << "Wrong path to input file\n";
        exit(EXIT_FAILURE);
    }

    return count;
}

coord* GetCoord(const char* path_to_file) {
    int32_t count = GetSizeCoords(path_to_file);
    coord* all_value = new coord[count];

    std::ifstream read;
    read.open(path_to_file);
    if (read.is_open()) {
        size_t i = 0;
        while (!read.eof()) {
            int32_t x;
            int32_t y;
            uint64_t sand;

            read >> x >> y >> sand;
            all_value[i].x = x;
            all_value[i].y = y;
            all_value[i].sand = sand;

            ++i;
        }
    } else {
        std::cerr << "Wrong path to input file\n";
        exit(EXIT_FAILURE);
    }

    return all_value;
}

Arguments parseArguments(int argc, char* argv[]) {
    Arguments args;

    for (size_t i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--input") == 0) {
            if (i + 1 < argc) {
                args.inputFilePath = argv[++i];
            } else {
                std::cerr << "Mistake: Option" << argv[i] << " needed argument.\n";
                exit(EXIT_FAILURE);
            }
        }
        else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
            if (i + 1 < argc) {
                args.outputDirPath = argv[++i];
            } else {
                std::cerr << "Mistake: Option" << argv[i] << " needed argument.\n";
                exit(EXIT_FAILURE);
            }
        }
        else if (strcmp(argv[i], "-m") == 0 || strcmp(argv[i], "--max-iter") == 0) {
            if (i + 1 < argc) {
                args.maxIterations = std::atoi(argv[++i]);
                if (args.maxIterations < 0) {
                    std::cerr << "Mistake: max-iter should be >= 0.\n";
                    exit(EXIT_FAILURE);
                }
            } else {
                std::cerr << "Mistake: Option" << argv[i] << " needed argument.\n";
                exit(EXIT_FAILURE);
            }
        }
        else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--freq") == 0) {
            if (i + 1 < argc) {
                args.frequency = std::atoi(argv[++i]);
                if (args.frequency < 0) {
                    std::cerr << "Mistake: freq should be >= 0.\n";
                    exit(EXIT_FAILURE);
                }
            } else {
               std::cerr << "Mistake: Option" << argv[i] << " needed argument.\n";
                exit(EXIT_FAILURE);
            }
        }
        else {
            std::cerr << "unknown option: " << argv[i] << "\n";
            exit(EXIT_FAILURE);
        }
    }

    if (!args.inputFilePath) {
        std::cerr << "mistake: no path to input file\n";
        exit(EXIT_FAILURE);
    }
    if (!args.outputDirPath) {
        std::cerr << "Mistake: no path to dir\n";
        exit(EXIT_FAILURE);
    }

    return args;
}
