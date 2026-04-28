#include "ArgParser.h"

#include <iostream>
#include <sstream>

namespace ArgumentParser {
    ArgParser::ArgParser(const std::string &name) : parser_name_(name) {
    }


    ArgParser::Argument &ArgParser::Argument::MultiValue(size_t min_count) {
        data_.min_count = min_count;
        return *this;
    }

    ArgParser::Argument &ArgParser::Argument::StoreValue(std::string &dest) {
        data_.string_dest_ = &dest;
        return *this;
    }

    ArgParser::Argument &ArgParser::Argument::StoreValues(std::vector<int> &dest) {
        data_.int_vec_dest_ = &dest;
        return *this;
    }

    ArgParser::Argument &ArgParser::Argument::StoreValues(std::vector<std::string> &dest) {
        data_.string_vec_dest_ = &dest;
        return *this;
    }

    ArgParser::Argument &ArgParser::Argument::StoreValue(bool dest) {
        data_.bool_dest_ = &dest;
        return *this;
    }

    ArgParser::Argument &ArgParser::Argument::Default(const char *value) {
        data_.default_value = value;
        data_.has_value = true;
        return *this;
    }

    ArgParser::Argument &ArgParser::Argument::Default(bool value) {
        data_.default_bool_value = value;
        data_.has_value = true;
        return *this;
    }

    ArgParser::Argument &ArgParser::Argument::Positional() {
        data_.is_positional = true;
        parser_.positional_arguments_.push_back(&data_);
        return *this;
    }


    ArgParser::Argument ArgParser::AddStringArgument(char short_name, const std::string &long_name,
                                                     const std::string &description) {
        ArgumentData data;

        data.short_name = short_name;
        data.long_name = long_name;
        data.description = description;
        arguments_.push_back(data);

        if (short_name != '0') {
            short_name_map_[short_name] = &arguments_.back();
        }
        if (!long_name.empty()) {
            long_name_map_[long_name] = &arguments_.back();
        }

        return Argument(*this, arguments_.back());
    }

    ArgParser::Argument ArgParser::AddStringArgument(const std::string &name, const std::string &description) {
        return AddStringArgument('0', name, description);
    }

    ArgParser::Argument ArgParser::AddStringArgument(const char *&name) {
        return AddStringArgument('0', name, "");
    }

    ArgParser::Argument ArgParser::AddIntArgument(char short_name, const std::string &long_name,
                                                  const std::string &description) {
        return AddStringArgument(short_name, long_name, description);
    }

    ArgParser::Argument ArgParser::AddIntArgument(const std::string &name, const std::string &description) {
        return AddIntArgument('0', name, description);
    }

    ArgParser::Argument ArgParser::AddFlag(char short_name, const std::string &long_name,
                                           const std::string &description) {
        ArgumentData data;
        data.is_flag = true;
        data.short_name = short_name;
        data.long_name = long_name;
        data.description = description;
        data.has_value = true;
        arguments_.push_back(data);


        if (short_name != '0') {
            short_name_map_[short_name] = &arguments_.back();
        }
        if (!long_name.empty()) {
            long_name_map_[long_name] = &arguments_.back();
        }

        return Argument(*this, arguments_.back());
    }

    ArgParser::Argument ArgParser::AddFlag(const std::string &name, const std::string &description) {
        return AddFlag('0', name, description);
    }

    ArgParser::Argument ArgParser::AddFlag(const std::string &name) {
        return AddFlag('0', name);
    }

    ArgParser::Argument ArgParser::AddHelp(char short_name, const std::string &long_name,
                                           const std::string &description) {
        return AddFlag(short_name, long_name, description);
    }

    bool ArgParser::Help() {
        for (const auto &arg: arguments_) {
            if (arg.is_flag && (arg.long_name == "help" || arg.short_name == 'h')) {
                if (GetFlag(arg.long_name)) {
                    std::cout << HelpDescription();
                    return true;
                }
            }
        }
        return false;
    }

    std::string ArgParser::HelpDescription() {
        std::ostringstream output;
        output << parser_name_ << "\n\n";
        output << "Command-line argument parser. It can process:\n\
  1) Short arguments\n\
  2) Long arguments\n\
  3) Flags \n\
  4) Multiple values\n\
Specified arguments:";


        for (const auto &arg: arguments_) {
            if (arg.long_name != "help") {
                std::ostringstream line;
                if (arg.short_name != '0') {
                    if (!arg.long_name.empty()) {
                        output << '-' << arg.short_name << ",   " << "--" << arg.long_name << ",  " << arg.description
                                << "\n";
                    } else {
                        output << '-' << arg.short_name << ",  " << arg.description << "\n";
                    }
                } else {
                    if (!arg.long_name.empty()) {
                        output << "--" << arg.long_name << ",   " << arg.description << "\n";
                    }
                }
            }
        }


        return output.str();
    };


    bool IsNumber(const std::string &s) {
        if (s.empty()) return false;
        size_t start = 0;
        if (s[0] == '-' || s[0] == '+') {
            if (s.length() == 1) return false;
            start = 1;
        }
        for (size_t i = start; i < s.length(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
                return false;
            }
        }
        return true;
    }


    std::string OptionalToString(const std::optional<int> &opt) {
        return opt.has_value() ? std::to_string(opt.value()) : "";
    }

    std::string OptionalToString(const std::optional<std::string> &opt) {
        return opt.has_value() ? opt.value() : "";
    }


    std::string ArgParser::GetStringValue(const std::string &name) const {
        for (const auto &arg: arguments_) {
            if (arg.long_name == name || arg.short_name == name[0]) {
                if (arg.default_value != "") {
                    return arg.default_value;
                }
                if (arg.values.size() == 0) {
                    std::string s = "0";
                    return s;
                }
                return arg.values[0];
            }
        }
        return "";
    }

    int ArgParser::GetIntValue(const std::string &name) const {
        std::string value_str = GetStringValue(name);
        if (!value_str.empty()) {
            return std::stoi(value_str);
        }
        return 0;
    }

    int ArgParser::GetIntValue(const std::string &name, size_t index) {
        std::string value_str = GetStringValue(name);
        for (auto &arg: arguments_) {
            if (arg.long_name == name || arg.short_name == name[0]) {
                if (arg.has_value == true) {
                    std::cout << arg.values[index] << std::endl;
                }
            }
        }
    }


    bool ArgParser::GetFlag(const std::string &name) const {
        for (const auto &arg: arguments_) {
            if (arg.long_name == name || arg.short_name == name[0]) {
                if (arg.is_flag == true) {
                    return true;
                }
            }
        }
        return false;
    }


    bool ArgParser::Parse(const std::vector<std::string> &args) {
        std::string last_arg;
        for (size_t i = 1; i < args.size(); ++i) {
            const std::string &arg = args[i];
            if (arg.substr(0, 2) == "--") {
                last_arg = arg.substr(2);
                size_t eq_pos = arg.find('=');
                std::string name = arg.substr(2, eq_pos - 2);

                std::string value;
                if (eq_pos != std::string::npos) {
                    value = arg.substr(eq_pos + 1);
                } else {
                    last_arg = name;
                }

                if (long_name_map_.find(name) == long_name_map_.end()) {
                    std::cerr << "Unknown long name '" << name << "'" << std::endl;
                    return false;
                }
                ArgumentData *arg_data = long_name_map_[name];
                if (arg_data->is_flag) {
                    arg_data->values.push_back("true");
                } else {
                    if (value.empty()) {
                        if (i + 1 < args.size()) {
                            value = args[++i];
                        } else {
                            if (i + 1 == args.size()) {
                                return true;
                            }
                            std::cerr << "ArgParser::Parse(): Missing value for flag " << arg << "\n";
                            return false;
                        }
                    }
                    arg_data->values.push_back(value);
                }
            } else if (arg.substr(0, 1) == "-") {
                last_arg = arg.substr(1);
                char short_name = arg[1];
                std::cout << arg << std::endl;


                if (short_name_map_.find(short_name) == short_name_map_.end()) {
                    std::cerr << arg << "\n";
                    std::cerr << "Unknown short name '" << short_name << "'" << std::endl;
                    return false;
                }


                ArgumentData *arg_data = short_name_map_[short_name];


                std::string value;
                if (i + 1 < arg.size() && arg[i + 1] == '=') {
                    value = arg.substr(i + 2);
                    i = arg.size();
                } else {
                    value = arg;
                }


                bool flag = false;
                for (int j = 0; j < arguments_.size(); ++j) {
                    if (arguments_[j].short_name == short_name) {
                        if (arguments_[j].is_flag) {
                            flag = true;
                        }
                    }
                }
                if (!flag) {
                    arg_data->values.push_back(value);
                }
            } else {
                std::cout << last_arg << std::endl;

                if (last_arg.empty()) {
                    arguments_[0].int_vec_dest_->push_back(std::stoi(arg));
                } else {
                    int index_positional_argument = 0;
                    for (int j = 0; j < arguments_.size(); ++j) {
                        if (arguments_[j].is_positional == true) {
                            index_positional_argument = j;
                        }
                    }


                    bool push_first = false;
                    for (int j = 0; j < arguments_.size(); ++j) {
                        if (arguments_[j].short_name == last_arg[0] || arguments_[j].long_name == last_arg) {
                            if (arguments_[j].is_positional == true) {
                                while (i < args.size() && args[i][0] != '-') {
                                    if (push_first == false) {
                                        arguments_[j].values.push_back(args[i - 1]);
                                        push_first = true;
                                    }
                                    arguments_[j].values.push_back(args[i]);
                                    i++;
                                }
                            } else {
                                while (i < args.size() && args[i][0] != '-') {
                                    arguments_[index_positional_argument].values.push_back(args[i]);
                                    i++;
                                }
                            }
                            i--;
                            break;
                        }
                    }

                    if (index_positional_argument != 0) {
                        arguments_[index_positional_argument].values.erase(
                            arguments_[index_positional_argument].values.begin());
                    }
                }
            }
        }


        for (auto &arg: arguments_) {
            if (arg.values.empty() && arg.has_value) {
                if (arg.is_flag) {
                    arg.values.push_back(arg.default_bool_value ? "true" : "false");
                } else if (!arg.default_value.empty()) {
                    arg.values.push_back(arg.default_value);
                }
            }


            if (arg.values.size() < arg.min_count && arg.int_vec_dest_->size() < arg.min_count) {
                std::cerr << "ArgParser::Parse(): Too many arguments" << std::endl;
                return false;
            }


            if (arg.string_dest_ && !arg.values.empty()) {
                *arg.string_dest_ = arg.values[0];
            }
            if (arg.int_vec_dest_) {
                for (const auto &val_str: arg.values) {
                    std::istringstream iss(val_str);
                    int val;
                    iss >> val;
                    arg.int_vec_dest_->push_back(val);
                }
            }


            if (arg.values.size() == 0 && args.size() == 1) {
                return false;
            }
        }


        return true;
    }

    bool ArgParser::Parse(const int argc, char **argv) {
        std::vector<std::string> Argv(argc);

        for (int i = 0; i < argc; i++) {
            Argv[i] = static_cast<std::string>(argv[i]);
        }

        return Parse(Argv);
    };
}
