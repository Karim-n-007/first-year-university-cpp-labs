#include "number.h"

std::ostream& operator<<(std::ostream& stream, const uint239_t& value) {
    int bits_output = 0;

    for (int i = 0; i < 35 && bits_output < 280; ++i) {
        uint8_t byte = value.data[i];

        for (int j = 7; j >= 0 && bits_output < 280; --j) {
            uint8_t bit = (byte >> j) & 1;
            stream << static_cast<char>('0' + bit);
            bits_output++;
        }
    }

    return stream;
}

void ChangeServiceBit(uint239_t& num, uint32_t shift) {
    uint64_t service_bit_mask = 0b00000001;
    uint32_t byte_n = 0;

    while (byte_n <= 34) {
        if ( ((shift & service_bit_mask) >> byte_n) == 1) {
            num.data[34 - byte_n] = 0b10000000;
        } else {
            num.data[34 - byte_n] = 0b00000000;
        }

        service_bit_mask <<= 1;
        byte_n++;
    }
}

void ChangeAllByte(uint239_t& num, uint32_t shift, uint32_t value) {
    uint64_t number_bit_n = 0;
    uint64_t number_bit_mask = 0b00000001;
    shift = shift % 245;
    while (number_bit_n < 35) {
        if ((value & number_bit_mask) != 0b00000000) {
            uint64_t bit_n = ( (number_bit_n + shift) % 245) % 7;
            uint64_t shift_byte_n = ( (number_bit_n + shift) % 245) / 7;
            uint64_t bit_mask = 1 << bit_n;

            num.data[34 - shift_byte_n] |= bit_mask;
        }
        number_bit_mask <<= 1;
        ++number_bit_n;
    }
}

uint239_t FromInt(uint32_t value, uint32_t shift) {
    uint239_t num{};
    for (size_t i = 0; i < 35; ++i) {
        num.data[i] = 0;
    }
    ChangeServiceBit(num, shift);
    ChangeAllByte(num, shift, value);

    return num;
}

void MultiplyTen(uint239_t& num) {
    uint32_t carry = 0;

    for (int i = 34; i >= 0; --i) {
        uint32_t temp = static_cast<uint32_t>(num.data[i]) * 10 + carry;
        num.data[i] = temp & 0b11111111;
        carry = temp >> 8;
    }
}

void AddDigit(uint239_t& num, uint8_t dight) {
    if (dight > 9) {
        throw std::invalid_argument("Digit not in range 0-9)");
    }
    uint16_t carry = dight;

    for (int32_t i = 34; i >= 0; --i) {
        if (carry == 0) {
            break;
        }
        uint16_t temp = static_cast<uint16_t>(num.data[i]) + carry;
        num.data[i] = static_cast<uint8_t>(temp & 0b11111111);
        carry = temp >> 8;
    }
}

bool GetBit(const uint239_t& num, uint32_t index, uint32_t shift) {
    uint32_t byte_index = ((index + shift) % 245) / 7;
    uint32_t index_bit = ((index + shift)  % 245) % 7;
    bool bit = num.data[34 - byte_index] & (1 << index_bit);

    return bit;
}

void SetBit(uint239_t& num, uint32_t index, uint32_t shift, bool set_bit) {
    uint8_t byte_index = ((index + shift) % 245) / 7;
    uint8_t index_bit = ((index + shift)  % 245) % 7;

    if (set_bit == 1) {
        num.data[34 - byte_index] |= (1 << index_bit);
    } else {
        num.data[34 - byte_index] &= ~(1 << index_bit);
    }
}

uint239_t ConvertToDefaultArray(uint239_t number, uint32_t shift) {
    uint239_t num{};
    for (int32_t i = 0; i < 35; ++i) {
        num.data[i] = 0;
    }

    for (int i = 245; i >= 0; --i) {
        SetBit(num, i, 0, GetBit(number, i, shift));
    }

    return num;
}

int32_t divide_by_128(int32_t* number, int32_t length, int32_t* quotient, int32_t& newLength) {
    int32_t remainder = 0;
    int32_t qIndex = 0;

    for (int32_t i = 0; i < length; ++i) {
        int32_t current = remainder * 10 + number[i];
        quotient[qIndex] = current / 128;
        remainder = current % 128;

        qIndex++;
    }

    while (qIndex > 1 && quotient[0] == 0) {
        for (int32_t i = 0; i < qIndex - 1; ++i) {
            quotient[i] = quotient[i+1];
        }
        qIndex--;
    }
    newLength = qIndex;

    return remainder;
}

void ShiftBit(uint239_t& num, uint32_t shift) {
    uint32_t part_1 = num.data[34] << shift;
    uint32_t part_2 = num.data[34] >> (7 - shift);
    num.data[34] = part_1;

    for (int i = 33; i >= 0; --i) {
        part_1 = num.data[i] << shift;
        uint32_t temp = num.data[i] >> (7 - shift);

        num.data[i] = part_1 | part_2;
        part_2 = temp;
    }

    num.data[34] |= part_2;
}

uint239_t FromString(const char* str, uint32_t shift) {
    uint239_t num{};
    for (int i = 0; i < 35; ++i) {
        num.data[i] = 0;
    }
    int32_t length = strlen(str);
    int32_t* number = new int32_t[length];

    for (int i = 0; i < length; ++i) {
        number[i] = str[i] - '0';
    }

    // (каждый шаг деления уменьшает число примерно на log128(10) ≈ 2.1 цифр)
    int32_t maxSteps = length / 2 + 2;
    int32_t steps = 0;
    int32_t currentLength = length;
    int32_t* remainders = new int32_t[maxSteps];
    int32_t* quotient = new int32_t[length];
    
    while (!(currentLength == 1 && number[0] == 0)) {
        int32_t rem = divide_by_128(number, currentLength, quotient, currentLength);
        remainders[steps] = rem;
        steps++;

        for(int i = 0; i < currentLength; ++i) {
            number[i] = quotient[i];
        }
    }

    int j = 34;
    for(int i = 0; i < steps; ++i) {
        num.data[j] = static_cast<uint8_t>(remainders[i]);
        j--;
    }

    if (shift <= 7) {
        ShiftBit(num, shift);
    } else {
        for (int i = 0; i < (shift / 7); ++i) {
            for (int f = 1; f < 35; ++f) {
                std::swap(num.data[f], num.data[f - 1]);
            }
        }
        ShiftBit(num, shift % 7);
    }

    for (int i = 34; i >= 0; --i) {
        if ( (shift & 0b00000001) == 1) {
            num.data[i] |= 0b10000000;
        } else {
            num.data[i] &= 0b01111111;
        }
        shift >>= 1;
    }

    delete[] number;
    delete[] remainders;
    delete[] quotient;

    return num;
}

uint64_t GetShift(const uint239_t& value) {
    uint64_t result = 0;
    for (int32_t i = 34; i >= 0; --i) {
        if ((value.data[i] & 0b10000000) == 0b10000000) {
            result |= 1 << (34 - i);
        }
    }

    return result;
}

uint64_t GetShiftMinus(uint64_t lhs, uint64_t rhs) {
    uint64_t shift = (lhs - rhs);
    shift %= 0b00001000'00000000'00000000'00000000'00000000;

    return shift;
}

uint64_t GetShiftPlus(uint64_t lhs, uint64_t rhs) {
    uint64_t shift = lhs + rhs;
    shift %= 0b00001000'00000000'00000000'00000000'00000000;
    
    return shift;
}

uint239_t CreateNumberWithShift(uint64_t shift) {
    uint239_t result = {0};

    for (int i = 34; i >= 0; --i) {
        if ( (shift & 0b00000001) == 1) {
            result.data[i] |= 0b10000000;
        } else {
            result.data[i] &= 0b01111111;
        }
        shift >>= 1;
    }

    return result;
}

bool SetBitInAddOperation(bool bit_l, bool bit_r, bool is_transfer) {
     bool bit = false;
        int true_count = 0;
        if (bit_l) {
            true_count++;
        } if (bit_r) {
            true_count++;
        } if (is_transfer) {
            true_count++;
        } 
        
        if (true_count % 2 == 1) {
            bit = true;
        } else if (true_count % 2 == 0 ) { 
            bit = false;
        }

    return bit;
}

bool SetTransferBitInMinusOperation(bool bit_l, bool bit_r, bool is_transfer) {
    if (bit_l == false) {
        if (is_transfer) {
            is_transfer = true;
        } else if (bit_r) {
            is_transfer = true;
        } else {
            is_transfer = false;
        }

    } else if (bit_l == true) {
        if (bit_r && is_transfer) {
            is_transfer = true;
        } else {
            is_transfer = false;
        }
    }

    return is_transfer;
}

uint239_t operator-(const uint239_t& lhs, const uint239_t& rhs) {
    bool is_transfer = 0;
    uint32_t shift_rhs = GetShift(rhs);
    uint32_t shift_lhs = GetShift(lhs);
    uint32_t shift = GetShiftMinus(shift_lhs, shift_rhs);
    uint239_t num = CreateNumberWithShift(shift);


    for (int i = 0; i < 239; ++i) {
        bool bit_r = GetBit(rhs, i, shift_rhs);
        bool bit_l = GetBit(lhs, i, shift_lhs);

        bool bit = SetBitInAddOperation(bit_l, bit_r, is_transfer);
        is_transfer = SetTransferBitInMinusOperation(bit_l, bit_r, is_transfer);       
        
        SetBit(num, i, shift, bit);
    }

    return num;
}

void NumberMultiply2(uint239_t& number) {
    uint32_t shift = GetShift(number);

    bool bit_last = false;
    for (int i = 0; i < 239; ++i) {
        bool bit = GetBit(number, i, shift);
        if (bit != bit_last) {
            SetBit(number, i, shift, bit_last);
        }

        bit_last = bit;
    }
}


void NumberDivide2(uint239_t& number) {
    bool last_bit = false;
    uint32_t index_bit = 238;
    uint64_t shift = GetShift(number);

    while (index_bit > 0 && (!GetBit(number, index_bit, shift))) {
        --index_bit;
    }

    while (index_bit > 0) {
        bool bit = GetBit(number, index_bit, shift);
        if (bit != last_bit) {
            SetBit(number, index_bit, shift, last_bit);
        }
        last_bit = bit;
        --index_bit;
    }

    SetBit(number, 0, shift, last_bit);
}


bool LessEqualCheck(uint239_t& lhs, uint239_t& rhs) {
    bool is_less = false;
    bool is_equal = false;
    uint64_t lhs_shift = GetShift(lhs);
    uint64_t rhs_shift = GetShift(rhs);

    for (int i = 238; i >= 0; --i) {
        bool bit_r = GetBit(rhs, i, rhs_shift);
        bool bit_l = GetBit(lhs, i, lhs_shift);

        if (bit_l != bit_r) {
            is_equal = false;
        } if ((bit_l < bit_r) && is_equal) {
            is_less = true;
        }
    }
    bool check = is_equal || is_less;

    return check;
}


uint239_t operator*(const uint239_t& lhs, const uint239_t& rhs) {
    uint64_t shift_r = GetShift(rhs);
    uint64_t shift_l = GetShift(lhs);
    uint64_t shift = GetShiftPlus(shift_l, shift_r);
    uint239_t result = CreateNumberWithShift(shift);

    uint239_t adding_number = rhs;
    for (int i = 0; i < 245; ++i) {
        bool bit_l = GetBit(lhs, i, shift_l);
        if (bit_l == true) {
            result = result + adding_number;
        }

        NumberMultiply2(adding_number);
    }

    return result;
}


bool SetBitInEqual(bool is_equal, bool bit_l, bool bit_r) {
    is_equal = (is_equal & (bit_r == bit_l));

    return is_equal;
}

bool operator==(const uint239_t& lhs, const uint239_t& rhs) {
    bool is_equal = true;
    uint64_t shift_rhs = GetShift(rhs);
    uint64_t shift_lhs = GetShift(lhs);
    
    for (int i = 0; i < 245; ++i) {
        bool bit_r = GetBit(rhs, i, shift_rhs);
        bool bit_l = GetBit(lhs, i, shift_lhs);

        is_equal = SetBitInEqual(is_equal, bit_l, bit_r);
        if (is_equal == false) {
            break;
        }
    }

    return is_equal;
}

bool operator!=(const uint239_t& lhs, const uint239_t& rhs) {
    if (lhs == rhs) {
        return false;
    } 

    return true;
}


uint239_t operator+(const uint239_t& lhs, const uint239_t& rhs) {
    uint64_t shift_rhs = GetShift(rhs);
    uint64_t shift_lhs = GetShift(lhs);
    uint64_t shift = GetShiftPlus(shift_lhs, shift_rhs);
    uint239_t num = CreateNumberWithShift(shift);

    bool is_transfer = false;
    for (int i = 0; i < 245; ++i) {
        bool bit_l = GetBit(lhs, i, shift_lhs);
        bool bit_r = GetBit(rhs, i, shift_rhs);

        bool bit = SetBitInAddOperation(bit_l, bit_r, is_transfer);

        if (bit_l == bit_r) {
            is_transfer = bit_r;
        } 

        SetBit(num, i, shift, bit);
    }

    return num;
}



bool EquallyLessCheck(const uint239_t& lhs, const uint239_t& rhs) {
    bool is_less = false;
    bool is_equal = true;
    uint64_t shift_l = GetShift(lhs);
    uint64_t shift_r = GetShift(rhs);


    uint8_t i = 238;
    while (i > 0) {
        bool bit_r = GetBit(rhs, i, shift_r);
        bool bit_l = GetBit(lhs, i, shift_l);

        if (is_equal && (bit_l < bit_r)) {
            is_less = true;
        } if (bit_l != bit_r) {
            is_equal = false;
        } 
        
        if (i == 0) {
            break;
        }
        --i;
    }
    bool check = (is_equal || is_less);

    return check;
}


uint239_t GetNumberShiftBit(const uint239_t& origin_number, uint64_t shift = 0) {
    uint239_t result = CreateNumberWithShift(shift);

    uint64_t origin_number_shift = GetShift(origin_number);
    for (uint64_t i = 0; i < 239; ++i) {
        bool origin_number_bit_state = GetBit(origin_number, i, origin_number_shift);

        if (origin_number_bit_state) {
            uint8_t result_number_in_byte_i = ((i + shift) % 245) % 7;
            uint8_t result_number_bit_mask = (1 << result_number_in_byte_i);
            uint8_t result_number_byte_index = ((i + shift) % 245) / 7;

            result.data[34 - result_number_byte_index] += result_number_bit_mask;
        }
    }

    return result;
}


uint239_t GetAnsInDelim(uint239_t& num, uint239_t& num_minus, uint239_t& num_multiply, uint8_t min) {
    uint239_t ans = FromInt(0, 0);
    for (uint8_t i = 238; i >= min && i < 239; i--) {
        if (EquallyLessCheck(num_minus, num)) {
            num = num - num_minus;
            ans = ans + num_multiply;
        }
        NumberDivide2(num_minus);
        NumberDivide2(num_multiply);
    }

    return ans;
}

uint239_t delim(uint239_t& num, const uint239_t& del) {
    uint239_t num_minus = GetNumberShiftBit(del);
    uint239_t num_multiply = FromInt(1, 0);
    uint8_t min = 238;
    while (GetBit(num_minus, 238, 0) == false) {
        NumberMultiply2(num_minus);
        NumberMultiply2(num_multiply);
        --min;
    }
    
    uint239_t ans = GetAnsInDelim(num, num_minus, num_multiply, min);

    return ans;
}


uint239_t operator/(const uint239_t& lhs, const uint239_t& rhs) {
    uint239_t remainder = lhs;
    uint239_t quotient = delim(remainder, rhs);

    uint64_t lhs_number_shift = GetShift(lhs);
    uint64_t rhs_number_shift = GetShift(rhs);
    uint64_t result_number_shift = GetShiftMinus(lhs_number_shift, rhs_number_shift);

    return GetNumberShiftBit(quotient, result_number_shift);
}
