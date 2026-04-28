#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>


// get argument after =
std::string GetArgument(std::string full_argument) {
    std::string argument = "";
    bool is_symbol = false;

    for (int i = 0; i < full_argument.size(); ++i) {
        if (is_symbol == false) {
            if (full_argument[i] == '=') {
                is_symbol = true;
            }
        } else {
            argument += full_argument[i];
        }
    }

    return argument;
}

bool CheckCorrectArgument(int argc, char* argv[], int i) {
    std::string alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

    if ((i + 1) < argc) {
        for (int j = 0; j < strlen(argv[i + 1]); j++) {
            for (int k = 0; k < alphabet.size(); ++k) {
                if (argv[i + 1][j] == alphabet[k]) {
                    return false;
                }
            }
        }
    } else {
        return false;
    }

    return true;
}

bool CheckCorrectNumberFromString(std::string s) {
    std::string alphabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (int j = 0; j < s.size(); j++) {
        for (int k = 0; k < alphabet.size(); ++k) {
            if (s[j] == alphabet[k]) {
                return false;
            }
        }
    }

    return true;
}

bool CheckArgumentBefore(int argc, char* argv[], int i) {
    if ((i - 1) >= 0) {
        std::string str_arg_before = argv[i - 1];
        if (str_arg_before == "-o" ||
            str_arg_before == "-s" ||
            str_arg_before == "-w" ||
            str_arg_before == "-f" ||
            str_arg_before == "-t") {

            return false;
        }
    }

    return true;
}

struct Argument {
    bool have_path = false;
    bool have_stats = false;
    bool have_print = false;
    bool have_window = false;
    bool have_from_time = false;
    bool have_to_time = false;
    bool have_path_to_file = false;

    char *path_to_out_char;
    char *stats_char;
    char *window_time_char;
    char *from_time_char;
    char *to_time_char;
    char *path_to_file_char;

    std::string path_output = "";
    std::string stats_str = "";
    std::string window_time_str = "";
    std::string from_time_str = "";
    std::string to_time_str = "";
    std::string path_log = "";

    int stats = 10;
    int window_time = 0;

    int from_time = 0;
    int to_time = 0;
};


// Парсинг аргументов командной строки
void GetVariables(Argument& arg, int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-' && argv[i][1] != '-') {
            if (argv[i][1] == 'o') {
                if ((i + 1) < argc) {
                    arg.path_to_out_char = argv[i + 1];
                    arg.path_output = arg.path_to_out_char;

                    if (arg.path_output == "") {
                        arg.have_path = false;
                    } else {
                        arg.have_path = true;
                    }
                }

            } else if (argv[i][1] == 'p') {
                arg.have_print = true;

            } else if (argv[i][1] == 's') {
                if (CheckCorrectArgument(argc, argv, i)) {
                    arg.stats_char = argv[i + 1];
                    arg.stats_str = arg.stats_char;

                    arg.stats = std::stoi(arg.stats_str);
                }
                arg.have_stats = true;

            } else if (argv[i][1] == 'w') {
                if (CheckCorrectArgument(argc, argv, i)) {
                    arg.window_time_char = argv[i + 1];
                    arg.window_time_str = arg.window_time_char;

                    arg.window_time = std::stoi(arg.window_time_str);
                }
                arg.have_window = true;

            } else if (argv[i][1] == 'f') {
                if (CheckCorrectArgument(argc, argv, i)) {
                    arg.from_time_char = argv[i + 1];
                    arg.from_time_str = arg.from_time_char;

                    arg.from_time = std::stoi(arg.from_time_str);
                }
                arg.have_from_time = true;

            } else if (argv[i][1] == 't') {
                // == e ?
                if (CheckCorrectArgument(argc, argv, i)) {
                    arg.to_time_char = argv[i + 1];
                    arg.to_time_str = arg.to_time_char;

                    arg.to_time = std::stoi(arg.to_time_str);
                }
                arg.have_to_time = true;
            }

        } else if (argv[i][0] == '-' && argv[i][1] == '-') {
            if (argv[i][2] == 'o') {
                arg.path_to_out_char = argv[i];
                std::string ConvertedString = arg.path_to_out_char;
                arg.path_output = GetArgument(ConvertedString);

                if (arg.path_output == "") {
                    arg.have_path = false;
                } else {
                    arg.have_path = true;
                }

            } else if (argv[i][2] == 'p') {
                arg.have_print = true;
            } else if (argv[i][2] == 's') {
                arg.stats_char = argv[i];
                std::string ConvertedString = arg.stats_char;
                arg.stats_str = GetArgument(ConvertedString);

                // for situation: ...=382fs023 and --stats 5
                if (arg.stats_str == "") {
                    if (CheckCorrectArgument(argc, argv, i)) {
                        arg.stats_str = argv[i + 1];
                        arg.stats = std::stoi(arg.stats_str);
                        arg.have_stats = true;
                    }
                } else {
                    if (CheckCorrectNumberFromString(arg.stats_str)) {
                        arg.have_stats = true;
                        arg.stats = std::stoi(arg.stats_str);
                    }
                }

            } else if (argv[i][2] == 'w') {
                arg.window_time_str = argv[i];
                std::string ConvertedString = arg.window_time_str;
                arg.window_time_str = GetArgument(ConvertedString);

                // for situation: ...=382fs023
                if (arg.window_time_str == "") {
                    arg.have_window = false;
                } else {
                    if (CheckCorrectNumberFromString(arg.window_time_str)) {
                        arg.have_window = true;
                        arg.window_time = std::stoi(arg.window_time_str);
                    }
                }

            } else if (argv[i][2] == 'f') {
                arg.from_time_char = argv[i];
                std::string ConvertedString = arg.from_time_char;
                arg.from_time_str = GetArgument(ConvertedString);

                // for situation: ...=382fs023
                if (arg.from_time_str == "") {
                    arg.have_from_time = false;
                } else {
                    if (CheckCorrectNumberFromString(arg.from_time_str)) {
                        arg.have_from_time = true;
                        arg.from_time = std::stoi(arg.from_time_str);
                    }
                }

            } else if (argv[i][2] == 't') {
                arg.to_time_char = argv[i];
                std::string ConvertedString = arg.to_time_char;
                arg.to_time_str = GetArgument(ConvertedString);

                // for situation: ...=382fs023
                if (arg.to_time_str == "") {
                    arg.have_to_time = false;
                } else {
                    if (CheckCorrectNumberFromString(arg.to_time_str)) {
                        arg.have_to_time = true;
                        arg.to_time = std::stoi(arg.to_time_str);
                    }
                }
            }

        } else if (argv[i][0] != '-') {
            if (arg.have_path_to_file == false && CheckArgumentBefore(argc, argv, i)) {
                arg.path_to_file_char = argv[i];
                arg.path_log = arg.path_to_file_char;
                arg.have_path_to_file = true;
            }
        }
    }
}

enum Month {
    January = 1,
    February,
    March,
    April,
    May,
    June,
    July,
    August,
    September,
    October,
    November,
    December
};

Month GetMonth(std::string month) {
    if (month == "Jan") return January;
    else if (month == "Feb") return February;
    else if (month == "Mar") return March;
    else if (month == "Apr") return April;
    else if (month == "May") return May;
    else if (month == "Jun") return June;
    else if (month == "Jul") return July;
    else if (month == "Aug") return August;
    else if (month == "Sep") return September;
    else if (month == "Oct") return October;
    else if (month == "Nov") return November;
    else if (month == "Dec") return December;
    else {
        std::cerr << "Invalid Month: " << month << std::endl;
    }
}


bool IsLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

bool IsValidDate(int day, int year, Month month) {
    if (day < 1) return false;
    switch (month) {
        case April:
        case June:
        case September:
        case November: // В этих месяцах 30 дней
            return day <= 30;
        case February:
            if (IsLeapYear(year)) {
                // Проверка на високосный год
                return day <= 29;
            } else {
                return day <= 28;
            }
        default: // В остальных месяцах 31 день
            return day <= 31;
    }
}

int ParseDateTime(std::string date) {
    int timestamp = 0;
    int year, day, hour, minute, second;

    std::string month_str = "";
    std::string year_str = "";
    std::string day_str = "";
    std::string hour_str = "";
    std::string minute_str = "";
    std::string second_str = "";

    for (int i = 0; i < date.size(); ++i) {
        if (i < 2) {
            day_str += date[i];
        } else if (i > 2 && i < 6) {
            month_str += date[i];
        } else if (i > 6 && i < 11) {
            year_str += date[i];
        } else if (i > 11 && i < 14) {
            hour_str += date[i];
        } else if (i > 14 && i < 17) {
            minute_str += date[i];
        } else if (i > 17 && i < 20) {
            second_str += date[i];
        }
    }

    if (day_str == "00") {
        day = 0;
    } else {
        day = std::stoi(day_str);
    }

    if (year_str == "0000") {
        year = 0;
    } else {
        year = std::stoi(year_str);
    }

    if (hour_str == "00") {
        hour = 0;
    } else {
        hour = std::stoi(hour_str);
    }

    if (minute_str == "00") {
        minute = 0;
    } else {
        minute = std::stoi(minute_str);
    }

    if (second_str == "00") {
        second = 0;
    } else {
        second = std::stoi(second_str);
    }
    Month month = GetMonth(month_str);

    if (!IsValidDate(day, year, month)) {
        std::cerr << "Invalid date: " << std::endl;
    }

    if (hour < 0 || hour > 23 || minute < 0 || minute > 59 || second < 0 || second > 59) {
        std::cerr << "Invalid date: " << std::endl;
    }

    for (int i = 1970; i < year; i++) {
        timestamp += 365 * 24 * 60 * 60;
        if (IsLeapYear(i)) {
            timestamp += 24 * 60 * 60;
        }
    }

    const int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    for (int i = 0; i < month - 1; i++) {
        timestamp += days_in_month[i] * 24 * 60 * 60;
        if (month == 1 && IsLeapYear(i)) {
            // Февраль этого года
            timestamp += 24 * 60 * 60;
        }
    }

    timestamp += (day - 1) * 24 * 60 * 60; // Так как полный день ещё не прошёл
    timestamp += hour * 60 * 60;
    timestamp += minute * 60;
    timestamp += second;

    return timestamp;
}

struct Data {
    std::string remote_address;
    std::string request;

    int local_time;
    int status;
    int bytes_send;
};

void GetData(Data& Log, std::string log_line) {
    // Get remote address
    std::string remote_address = "";
    int i = 0;
    while (log_line[i] != ' ') {
        remote_address += log_line[i];

        if ((i + 1) >= log_line.size()) {
            Log.bytes_send = 0;
            Log.status = 0;
            Log.local_time = 0;
            Log.remote_address = remote_address;
            Log.request = "";

            return;
        }
        i++;
    }        //  |
    i += 6; // [01/Jul/...
           //    |

    // Get string local time
    std::string local_time = "";
    while (log_line[i] != ']') {
        local_time += log_line[i];
        i++;
    }        // |
    i += 3; // "GET /..."
           //   |

    // Get request
    std::string request = "";
    while (log_line[i] != '"') {
        request += log_line[i];
        i++;
    }
    i++;

    bool have_mistake_in_request = true;
    const char *digits = "0123456789";
    for (int j = 0; j < 10; ++j) {
        if (log_line[i + 1] == digits[j]) {
            have_mistake_in_request = false;
        }
    }

    if (have_mistake_in_request == true) {
        while (log_line[i] != '"') {
            request += log_line[i];
            i++;
        }
        i++;

        bool have_mistake_in_request2 = true;
        for (int j = 0; j < 10; ++j) {
            if (log_line[i + 1] == digits[j]) {
                have_mistake_in_request2 = false;
            }
        }

        if (have_mistake_in_request2 == true) {
            while (log_line[i] != '"') {
                request += log_line[i];
                i++;
            }
        }
    }
          //     |
    i++; // 1.0" 200
        //       |

    // Get status
    std::string status = "";
    while (log_line[i] != ' ') {
        status += log_line[i];
        i++;
    }     //    |
    i++; // 200 6245
        //      |

    // Get bytes send
    std::string bytes = "";
    while (i < log_line.size()) {
        bytes += log_line[i];
        i++;
    }

    Log.remote_address = remote_address;
    Log.request = request;
    Log.local_time = ParseDateTime(local_time); // 332

    if (status == "000" || status == "") {
        Log.status = 0;
    } else {
        Log.status = std::stoi(status);
    }

    if (bytes == "000" || bytes == "") {
        Log.bytes_send = 0;
    } else {
        try {
            Log.bytes_send = std::stoi(bytes);
        } catch (std::invalid_argument) {
            Log.bytes_send = 0;
        }
    }
}

// Путь к файлу, в который будут записаны запросы с ошибками.
// Если файл не указан, анализ запросов с ошибками не выполняется.
void Output(Argument& arg, Data& data_one_line, std::string& line) {
    std::ofstream out(arg.path_output, std::ios::app);

    if (out.is_open()) {
        if (arg.have_print == true) {
            if (data_one_line.status >= 500 && data_one_line.status < 600) {
                out << line << '\n';
            }
        } else {
            if (data_one_line.status >= 500 && data_one_line.status < 600) {
                out << line << '\n';
            }
        }
    } else {
        std::cerr << "Invalid path to log file" << std::endl;
    }
    out.close();
}

void Reverse(std::string &str) {
    std::string s = "";
    for (int i = str.size() - 1; i >= 0; i--) {
        s += str[i];
    }
    str = s;
}

void GetToTime(Argument& arg) {
    std::ifstream read(arg.path_log);
    int to_time = 0;
    if (read.is_open()) {
        read.seekg(0, std::ios::end);
        std::streamoff file_size = read.tellg();
        std::string line = "";

        for (std::streamoff i = file_size - 1; i >= 0; i--) {
            read.seekg(i);
            char ch;
            read.get(ch);

            if (ch == '\n') {
                if (line.size() > 60) {
                    Reverse(line);
                    Data data_last_line;

                    GetData(data_last_line, line);
                    arg.to_time = data_last_line.local_time;
                    return;
                } else {
                    line.clear();
                }
            } else {
                line += ch;
            }
        }
    } else {
        std::cerr << "Invalid path to file when getting to_time\n";
    }
    read.close();
}

void GetFromTime(Argument& arg) {
    std::ifstream read(arg.path_log);
    std::string line = "";
    if (read.is_open()) {
        while (std::getline(read, line)) {
            if (line.size() > 60) {
                Data DataLine;
                GetData(DataLine, line);
                arg.from_time = DataLine.local_time;
                break;
            }
        }
    }
}

struct request {
    std::string line;
    int cnt = 0;
};


// Вывести n самых частых запросов, завершившихся с кодом 5XX в порядке их частоты.
void Stats(std::map<std::string, request>& m_stats, Data& data_one_line, std::string line) {
    if (data_one_line.status >= 500 && data_one_line.status < 600) {
        m_stats[data_one_line.request].line = line;
        m_stats[data_one_line.request].cnt++;
    }
}

void PrintStatusInFile(std::map<std::string, request>& m_stats, int stats) {
    std::ofstream out("Stats.txt");
    std::map<std::pair<int, std::string>, std::string> reverse_m_stats;

    if (out.is_open()) {
        // Поменяли местами ключ и значение, и теперь данные отсортированы по количеству запросов
        for (auto it = m_stats.begin(); it != m_stats.end(); it++) {
            reverse_m_stats[std::make_pair(it->second.cnt, it->first)] = it->second.line;
        }


        // Записываем в файл <= n ошибок в порядке убывания частоты
        int Errors = 0;
        for (auto it = reverse_m_stats.rbegin(); it != reverse_m_stats.rend(); it++) {
            if (Errors >= stats) {
                break;
            }

            out << it->second << "\n";
            Errors++;
        }
    } else {
        std::cerr << "Invalid path to status file" << std::endl;
    }

    out.close();
}


// Найти и вывести промежуток (окно) времени длительностью t секунд, в которое количество запросов было максимально
// Eсли t равно 0, расчет не производится.
void PrintWindow(Argument& arg, std::vector<int>& time_line) {
    int t = arg.window_time;

    int max = 0;
    int currentSum = 0;
    int start = arg.from_time;
    int end = arg.to_time;

    for (int i = 0; i < t; i++) {
        max += time_line[i];
        currentSum += time_line[i];
    }

    //Находим границы окна с максимальной суммой = с максимальным количеством запросов
    for (int i = t; i < time_line.size(); i++) {
        currentSum -= time_line[i - t];
        currentSum += time_line[i];
        if (currentSum > max) {
            max = currentSum;
            start = arg.from_time + i - t;
            end = arg.from_time + i;
        }
    }

    std::ofstream out("Window.txt");
    std::ifstream in(arg.path_log);
    if (out.is_open() && in.is_open()) {
        std::string line;
        int cnt = 0;
        Data data_line;
        while (std::getline(in, line)) {
            GetData(data_line, line);
            if (data_line.local_time >= start && data_line.local_time <= end) {
                out << line << '\n';
            } else if (data_line.local_time > end) {
                break;
            }
            cnt++;
        }
    } else {
        std::cerr << "Invalid path to window / path file" << std::endl;
    }

    out.close();
    in.close();
}

void CreateOneFile(Argument& arg) {
    if (arg.have_path == true) {
        std::ofstream out(arg.path_output, std::ios::app);
        std::ifstream read_status("Stats.txt");
        std::ifstream read_window("Window.txt");

        if (out.is_open() && read_status.is_open() && read_window.is_open()) {
            out << "\n\n";
            out << "_____________________________________________________________________\n";
            out << "|               Вывод " << arg.stats << " самых частых запросов с кодом 5ХХ           |\n";
            out << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";

            std::string line;
            while (std::getline(read_status, line)) {
                out << line << "\n";
            }

            out << "\n\n";
            out << "_____________________________________________________________________\n";
            out << "|        Вывод максимального количества запросов за " << arg.window_time << " секунд       |\n";
            out << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";

            while (std::getline(read_window, line)) {
                out << line << "\n";
            }
        } else {
            std::cerr << "Invalid path to Out / Stats / Window\n";
        }

    } else {
        std::ofstream out("Result.txt");
        std::ifstream read_status("Stats.txt");
        std::ifstream read_window("Window.txt");
        if (out.is_open() && read_status.is_open() && read_window.is_open()) {
            out << "\n\n";
            out << "_____________________________________________________________________\n";
            out << "|               Вывод " << arg.stats << " самых частых запросов с кодом 5ХХ           |\n";
            out << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";

            std::string line;
            while (std::getline(read_status, line)) {
                out << line << "\n";
            }

            out << "\n\n";
            out << "_____________________________________________________________________\n";
            out << "|        Вывод максимального количества запросов за " << arg.window_time << " секунд       |\n";
            out << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";

            while (std::getline(read_window, line)) {
                out << line << "\n";
            }
        } else {
            std::cerr << "Invalid path to Out / Stats / Window\n";
        }

        out.close();
        read_status.close();
        read_window.close();
    }
}

void Print(Argument& arg) {
    std::ifstream read(arg.path_output);
    if (read.is_open()) {
        std::string line;
        while (std::getline(read,line)){
            std::cout << line << '\n';
        }
    } else {
        std::cerr << "Invalid path to output" << std::endl;
    }
}

void ParseFile(Argument &arg) {
    Data data_one_line;
    std::ifstream in(arg.path_log);
    std::string line = "";
    std::map<std::string, request> m_stats;

    std::vector<int> time_line;

    int debug = 0;
    bool Resized = false;

    if (arg.have_path == true) {
        std::ofstream clear(arg.path_output);
        if (clear.is_open()) {
            clear << "_____________________________________________________________________\n";
            clear << "|               Вывод самых частых запросов с кодом 5ХХ             |\n";
            clear << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";
        } else {
            std::cerr << "Invalid path to out\n";
        }
        clear.close();
    }

    if (in.is_open()) {
        int i = 0;
        while (std::getline(in, line)) {
            GetData(data_one_line, line); // 440

            if (data_one_line.local_time >= arg.from_time && data_one_line.local_time <= arg.to_time) {
                if (arg.have_path == true) {
                    Output(arg, data_one_line, line);
                }

                if (arg.have_stats == true) {
                    Stats(m_stats, data_one_line, line);
                }

                if (arg.have_window == true) {
                    if (Resized == false) {
                        time_line.resize(arg.to_time - arg.from_time,0);
                        Resized = true;
                    }
                    time_line[data_one_line.local_time - arg.from_time]++;
                }
            } else if (data_one_line.local_time > arg.to_time) {
                break;
            }
            i++;
        }

        if (arg.have_stats == true) {
            // Записываем данные в файл
            PrintStatusInFile(m_stats, arg.stats);

        }
        if (arg.have_window == true) {
            PrintWindow(arg, time_line);
        }
    } else {
        std::cerr << "Invalid path to log file" << std::endl;
    }

    in.close();


    // Объединяем всё в один файл
    CreateOneFile(arg);
}

int main(int argc, char *argv[]) {
    // Получаем данные с командной строки в структуру
    Argument arg;
    GetVariables(arg, argc, argv);

    if (arg.to_time == 0) {
        GetToTime(arg);
    }
    if (arg.from_time == 0) {
        GetFromTime(arg);
    }

    ParseFile(arg);

    if (arg.have_print == true) {
        Print(arg);
    }




    return 0;
}