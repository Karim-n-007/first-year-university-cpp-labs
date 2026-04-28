#include </Users/karim/github-classroom/is-itmo-c-24/labwork3-Karim-n-007/lib/Functions.cpp>

int main(int argc, char* argv[]) {

    Arguments args = parseArguments(argc, argv);
    coord* all_sand_coords = GetCoord(args.inputFilePath);
    int32_t size_coord = GetSizeCoords(args.inputFilePath);
    
    int32_t max_x = 0;
    int32_t max_y = 0;
    for (size_t i = 0; i < size_coord; ++i) {
        max_x = Max(max_x, all_sand_coords[i].x);
        max_y = Max(max_y, all_sand_coords[i].y);
    }
    int32_t rows = (max_y * 2) + 1;
    int32_t cols = (max_x * 2) + 1;

    int32_t newRows;
    int32_t newCols;
    Direction dir;

    int32_t** arr = new int32_t*[rows];
    for (size_t i = 0; i < rows; ++i) {
        arr[i] = new int32_t[cols];
        for (int j = 0; j < cols; ++j) {
            arr[i][j] = 0;
        } 
    }


    for (size_t i = 0; i < size_coord; ++i) {
        arr[all_sand_coords[i].x][all_sand_coords[i].y] = all_sand_coords[i].sand;
    }
    ResizeArr(arr,rows,cols, Direction::Left);
    ResizeArr(arr,rows,cols, Direction::Up);
    ResizeArr(arr,rows,cols, Direction::Right);
    ResizeArr(arr,rows,cols, Direction::Down);

    Sandpile(arr, rows, cols, args);
     
    char* path_to_bmp = new char[strlen(args.outputDirPath) + 11];
    strcpy(path_to_bmp, args.outputDirPath);   
    strcat(path_to_bmp, "/photo.bmp");
    ConvertToBmp(path_to_bmp, arr, rows, cols);


    for(int32_t i = 0; i < rows; ++i){
        delete[] arr[i];
    }
    delete[] arr;

    return 0;
}
