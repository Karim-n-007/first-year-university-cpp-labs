#include <ArgCommands.h>

#include <iostream>
#include <sstream>


int main() {
    GameCommands game_commands;
    CommandsGame game_values;

    while (true) {
        std::string cmd;
        std::getline(std::cin, cmd);

        Command command;

        GetCommand(cmd, command);


        if (command.name == Exit) {
            return 0;
        } else if (command.name == ping) {
            game_commands.Ping();
        } else if (command.name == create) {
            game_commands.Create(command.strategy, game_values);

            if (command.strategy == "master") {
                game_values.role = master;
                std::cout << "ok" << "\n";
            } else if (command.strategy == "slave") {
                game_values.role = slave;
                std::cout << "ok" << "\n";
            }
        } else if (command.name == start) {
            game_commands.StartGame(game_values);
        } else if (command.name == stop) {
            game_commands.StopGame(game_values);
        } else if (command.name == set_width_N) {
            game_commands.SetWidth(command.N, game_values);

            if (game_values.width == command.N) {
                std::cout << "ok" << "\n";
            } else {
                std::cout << "failed" << "\n";
            }
        } else if (command.name == get_width) {
            game_commands.GetWidth(game_values);
        } else if (command.name == set_height) {
            game_commands.SetHeight(command.N, game_values);

            if (game_values.height == command.N) {
                std::cout << "ok" << "\n";
            } else {
                std::cout << "failed" << "\n";
            }
        } else if (command.name == get_height) {
            game_commands.GetHeight(game_values);
        } else if (command.name == get_count) {
            game_commands.GetCount(command.count, game_values);
        } else if (command.name == set_count) {
            game_commands.SetCount(command.count, command.N, game_values);

            if (IsSuccessfulSetCount(command, game_values)) {
                std::cout << "ok" << "\n";
            } else {
                std::cout << "failed" << "\n";
            }
        } else if (command.name == set_count) {
            game_commands.GetCount(command.count, game_values);
        } else if (command.name == set_strategy) {
            game_commands.SetStrategy(command.strategy, game_values);
        } else if (command.name == shot_XY) {
            game_commands.GetNextShot(command, game_values);
        } else if (command.name == shot) {
            game_commands.Shot(game_values);
        } else if (command.name == set_result) {
            game_commands.SetResult(command.result, game_values);
        } else if (command.name == finished) {
            game_commands.IsFinished(game_values);

            if (command.result == "yes") {
                game_values.finished = true;
            } else if (command.result == "no") {
                game_values.finished = false;
            }
        } else if (command.name == win) {
            game_commands.IsWin(game_values);

            if (command.result == "yes") {
                game_values.win = true;
            } else if (command.result == "no") {
                game_values.win = false;
            }
        } else if (command.name == lose) {
            game_commands.IsLose(game_values);

            if (command.result == "yes") {
                game_values.lose = true;
            } else if (command.result == "no") {
                game_values.lose = false;
            }
        } else if (command.name == dump) {
            game_commands.Dump(command.PATH, game_values);
        } else if (command.name == load) {
            game_commands.Load(command.PATH, game_values);
        }
    }


    return 0;
}
