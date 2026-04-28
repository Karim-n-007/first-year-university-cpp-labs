#pragma once

#include <iostream>
#include <fstream>

const int32_t kEXTEND_SIZE = 1;

enum class Direction {
    Left,
    Right,
    Up,
    Down
};

int32_t** increaseArray(int32_t** arr, int32_t rows, int32_t cols, Direction dir, int32_t& newRows, int32_t& newCols) {
    
    newRows = rows;
    newCols = cols;

    switch(dir) {
        case Direction::Left:
        case Direction::Right:
            newCols += kEXTEND_SIZE;
            break;
        case Direction::Up:
        case Direction::Down:
            newRows += kEXTEND_SIZE;
            break;
    }

    int32_t** newArr = new int32_t*[newRows];
    for(int32_t i = 0; i < newRows; ++i){
        newArr[i] = new int32_t[newCols];
    }

    for(int32_t i = 0; i < newRows; ++i){
        for(int32_t j = 0; j < newCols; ++j){
            newArr[i][j] = 0; 
        }
    }

    for(int32_t i = 0; i < rows; ++i){
        for(int32_t j = 0; j < cols; ++j){
            switch(dir) {
                case Direction::Left:
                    newArr[i][j + kEXTEND_SIZE] = arr[i][j];
                    break;
                case Direction::Right:
                    newArr[i][j] = arr[i][j];
                    break;
                case Direction::Up:
                    newArr[i + kEXTEND_SIZE][j] = arr[i][j];
                    break;
                case Direction::Down:
                    newArr[i][j] = arr[i][j];
                    break;
            }
        }
    }

    for(int32_t i = 0; i < rows; ++i){
        delete[] arr[i];
    }
    delete[] arr;

    return newArr;
}

void ResizeArr(int32_t**& arr, int32_t& rows, int32_t& cols, Direction dir) {
    int32_t newRows, newCols;
    arr = increaseArray(arr, rows, cols, dir, newRows, newCols);
    rows = newRows;
    cols = newCols;
}

#pragma pack(push, 1)
struct Header {
    uint16_t signature = 0x4D42; // "BM"
    uint32_t file_size = 0;
    uint16_t reserved1 = 0;
    uint16_t reserved2 = 0;
    uint32_t file_offset = 20 + 54;
};

struct DIBHeader {
    uint32_t size = 40;
    uint32_t imagine_width = 0;
    uint32_t imagine_height = 0;
    uint16_t planes = 1;
    uint16_t bits_per_pixel = 4;
    uint32_t compression = 0;
    uint32_t imagine_size = 0;
    uint32_t x_pixels_per_meter = 0;
    uint32_t y_pixels_per_meter = 0;
    uint32_t colors_in_color_table = 5;
    uint32_t important_color_count = 0;
};

uint8_t ColorTable[20] = {
    255, 255, 255, 0,
    0, 255, 0, 0,
    255, 0, 255, 0,
    0, 255, 255, 0,
    0, 0, 0, 0
};
#pragma pack(pop)

void ConvertToBmp(const char* path_to_bmp, int32_t**& arr, uint32_t rows, uint32_t cols) {
    Header photo_header;
    DIBHeader photo_dibheader;
    photo_dibheader.imagine_width = cols; 
    photo_dibheader.imagine_height = rows;

    int byte_row = (photo_dibheader.imagine_width + 1) / 2;
    byte_row = ((byte_row + 3) / 4) * 4;

    photo_dibheader.imagine_size = byte_row * rows;
    photo_header.file_size = photo_header.file_offset + photo_dibheader.imagine_size;

    std::ofstream photo_bmp(path_to_bmp, std::ios::binary | std::ios::trunc);

    photo_bmp.write(reinterpret_cast<const char*>(&photo_header), sizeof(photo_header));
    photo_bmp.write(reinterpret_cast<const char*>(&photo_dibheader), sizeof(photo_dibheader));
    photo_bmp.write(reinterpret_cast<const char*>(&ColorTable), sizeof(ColorTable));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; j += 2) {
            uint8_t byte = arr[i][j] << 4;
            if (j + 1 < cols) {
                byte |= arr[i][j + 1];
            }
            photo_bmp.write(reinterpret_cast<const char*>(&byte), 1);
        }
        uint8_t padding = 0;

        for (int j = 0; j < byte_row - ((photo_dibheader.imagine_width + 1) / 2); ++j) {
            photo_bmp.write(reinterpret_cast<const char*>(&padding), 1);
        }
    }
    
    photo_bmp.close();
}
