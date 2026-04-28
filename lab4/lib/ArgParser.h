#pragma once

#include <string>
#include <vector>
#include <map>


namespace ArgumentParser {
    class ArgParser {
    public:
        std::string parser_name_;

        struct ArgumentData {
            std::string name;
            char short_name = '0';
            std::string long_name;
            std::string description;
            bool is_flag = false;
            bool is_positional = false;
            bool has_value = false;
            size_t min_count = 0;
            bool default_bool_value = false;
            std::string default_value;
            std::vector<std::string> values;


            std::string *string_dest_ = nullptr;
            std::vector<int> *int_vec_dest_ = nullptr;
            std::vector<std::string> *string_vec_dest_ = nullptr;
            // TODO if bool_dest != nullptr...
            bool *bool_dest_ = nullptr;
        };


        std::vector<ArgumentData> arguments_;

        std::map<std::string, ArgumentData *> long_name_map_;
        std::map<char, ArgumentData *> short_name_map_;
        std::vector<ArgumentData *> positional_arguments_;

        ArgParser(const std::string &name);


        class Argument {
        public:
            Argument(ArgParser &parser, ArgumentData &data)
                : parser_(parser), data_(data) {
            }

            Argument &MultiValue(size_t min_count = 0);

            Argument &StoreValue(std::string &dest);

            Argument &StoreValues(std::vector<int> &dest);

            Argument &StoreValues(std::vector<std::string> &dest);

            Argument &StoreValue(bool dest);

            Argument &Default(const char *value);

            Argument &Default(bool value);

            Argument &Positional();

        private:
            ArgParser &parser_;
            ArgumentData &data_;
        };


        Argument AddStringArgument(char short_name, const std::string &long_name, const std::string &description = "");

        Argument AddStringArgument(const std::string &name, const std::string &description = "");

        Argument AddStringArgument(const char *&name);

        Argument AddIntArgument(char short_name, const std::string &long_name, const std::string &description = "");

        Argument AddIntArgument(const std::string &name, const std::string &description = "");

        Argument AddFlag(char short_name, const std::string &long_name, const std::string &description = "");

        Argument AddFlag(const std::string &name, const std::string &description = "");

        Argument AddFlag(const std::string &name);

        Argument AddHelp(char short_name, const std::string &long_name, const std::string &description = "");

        bool Help();

        std::string HelpDescription();

        bool Parse(const std::vector<std::string> &args);

        bool Parse(int argc, char **argv);

        std::string GetStringValue(const std::string &name) const;

        int GetIntValue(const std::string &name) const;

        int GetIntValue(const std::string &name, size_t index);

        bool GetFlag(const std::string &name) const;
    };
}
