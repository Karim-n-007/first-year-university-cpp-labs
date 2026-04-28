#include <ArgCommands.h>

#include <iostream>
#include <sstream>
#include <random>
#include <fstream>
#include <set>
#include <algorithm>

std::string ToLower(const std::string &str) {
    std::string lower_str = str;
    std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return lower_str;
}

std::vector<std::string> Tokenize(const std::string &command) {
    std::vector<std::string> tokens;
    std::istringstream stream(command);
    std::string token;

    while (stream >> token) {
        tokens.push_back(ToLower(token));
    }
    return tokens;
}


int getRandomNumber(int min, int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<> dis(min, max);

    return dis(gen);
}


void GetCommandExit(Command &cmd) {
    cmd.name = Exit;
}

void GetCommandPing(Command &cmd) {
    cmd.name = ping;
}

void GetCommandCreate(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() >= 2) {
        if (tokens[1] == "master") {
            cmd.name = create;
            cmd.strategy = "master";
        } else if (tokens[1] == "slave") {
            cmd.name = create;
            cmd.strategy = "slave";
        } else {
            cmd.name = Unknown;
        }
    }
}

void GetCommandStart(Command &cmd) {
    cmd.name = start;
}

void GetCommandStop(Command &cmd) {
    cmd.name = stop;
}

void GetCommandSetWidth(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 3) {
        try {
            cmd.N = std::stoull(tokens[2]);
            cmd.name = set_width_N;
        } catch (...) {
            cmd.name = Unknown;
        }
    }
}

void GetCommandSetHeight(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 3) {
        try {
            cmd.N = std::stoull(tokens[2]);
            cmd.name = set_height;
        } catch (...) {
            cmd.name = Unknown;
        }
    }
}

void GetCommandSetCount(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 4) {
        try {
            cmd.count = std::stoi(tokens[2]);
            cmd.N = std::stoull(tokens[3]);
            if (cmd.count >= 1 && cmd.count <= 4) {
                cmd.name = set_count;
            } else {
                cmd.name = Unknown;
            }
        } catch (...) {
            cmd.name = Unknown;
        }
    }
}

void GetCommandSetStrategy(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 3) {
        const std::string &start = tokens[2];
        if (start == "ordered" || start == "custom") {
            cmd.strategy = start;
            cmd.name = set_strategy;
        } else {
            cmd.name = Unknown;
        }
    }
}

void GetCommandSetResult(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 3) {
        const std::string &res = tokens[2];
        if (res == "miss" || res == "hit" || res == "kill") {
            cmd.result = res;
            cmd.name = set_result;
        } else {
            cmd.name = Unknown;
        }
    }
}

void GetCommandSet(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() >= 2) {
        const std::string &sub_cmd = tokens[1];
        if (sub_cmd == "width") {
            GetCommandSetWidth(tokens, cmd);
        } else if (sub_cmd == "height") {
            GetCommandSetHeight(tokens, cmd);
        } else if (sub_cmd == "count") {
            GetCommandSetCount(tokens, cmd);
        } else if (sub_cmd == "strategy") {
            GetCommandSetStrategy(tokens, cmd);
        } else if (sub_cmd == "result") {
            GetCommandSetResult(tokens, cmd);
        }
    }
}


void GetCommandGetWidth(Command &cmd) {
    cmd.name = get_width;
}

void GetCommandGetHeight(Command &cmd) {
    cmd.name = get_height;
}

void GetCommandGetCount(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 3) {
        try {
            cmd.count = static_cast<uint8_t>(std::stoull(tokens[2]));
            if (cmd.count >= 1 && cmd.count <= 4) {
                cmd.name = get_count;
            } else {
                cmd.name = Unknown;
            }
        } catch (...) {
            cmd.name = Unknown;
        }
    }
}

void GetCommandGet(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 2) {
        const std::string &sub_cmd = tokens[1];
        if (sub_cmd == "width") {
            GetCommandGetWidth(cmd);
        } else if (sub_cmd == "height") {
            GetCommandGetHeight(cmd);
        }
    } else if (tokens.size() == 3) {
        const std::string &sub_cmd = tokens[1];
        if (sub_cmd == "count") {
            GetCommandGetCount(tokens, cmd);
        }
    }
}


void GetCommandShot(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 1) {
        cmd.name = shot;
    } else if (tokens.size() == 3) {
        try {
            cmd.X = std::stoull(tokens[1]);
            cmd.Y = std::stoull(tokens[2]);
            cmd.name = shot_XY;
        } catch (...) {
            cmd.name = Unknown;
        }
    }
}

void GetCommandFinished(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 1) {
        const std::string &result = cmd.result;
        if (result == "yes" || result == "no") {
            cmd.name = finished;
        } else {
            cmd.result = "unknown";
            cmd.name = finished;
        }
    }
}

void GetCommandWin(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 1) {
        const std::string &result = cmd.result;
        if (result == "yes" || result == "no") {
            cmd.name = win;
        } else {
            cmd.result = "unknown";
            cmd.name = win;
        }
    }
}

void GetCommandLose(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 1) {
        const std::string &result = cmd.result;
        if (result == "yes" || result == "no") {
            cmd.name = lose;
        } else {
            cmd.name = lose;
            cmd.result = "unknown";
        }
    }
}

void GetCommandDump(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 2) {
        cmd.PATH = tokens[1];
        cmd.name = dump;
    }
}

void GetCommandLoad(const std::vector<std::string> &tokens, Command &cmd) {
    if (tokens.size() == 2) {
        cmd.PATH = tokens[1];
        cmd.name = load;
    }
}

void GetCommandUnknown(Command &cmd) {
    cmd.name = Unknown;
}


void GetCommand(const std::string &command_str, Command &cmd) {
    cmd = Command();

    std::vector<std::string> tokens = Tokenize(command_str);

    if (tokens.empty()) {
        return;
    }

    const std::string &cmd_name = tokens[0];

    if (cmd_name == "exit") {
        GetCommandExit(cmd);
    } else if (cmd_name == "ping") {
        GetCommandPing(cmd);
    } else if (cmd_name == "create") {
        GetCommandCreate(tokens, cmd);
    } else if (cmd_name == "start") {
        GetCommandStart(cmd);
    } else if (cmd_name == "stop") {
        GetCommandStop(cmd);
    } else if (cmd_name == "set") {
        GetCommandSet(tokens, cmd);
    } else if (cmd_name == "get") {
        GetCommandGet(tokens, cmd);
    } else if (cmd_name == "shot") {
        GetCommandShot(tokens, cmd);
    } else if (cmd_name == "finished") {
        GetCommandFinished(tokens, cmd);
    } else if (cmd_name == "win") {
        GetCommandWin(tokens, cmd);
    } else if (cmd_name == "lose") {
        GetCommandLose(tokens, cmd);
    } else if (cmd_name == "dump") {
        GetCommandDump(tokens, cmd);
    } else if (cmd_name == "load") {
        GetCommandLoad(tokens, cmd);
    } else {
        GetCommandUnknown(cmd);
    }
}

void GameCommands::Ping() {
    std::cout << "pong" << "\n";
}


bool isValidPosition(const CommandsGame &game_values, uint64_t x, uint64_t y, uint8_t length, Orientation orientation) {
    for (uint8_t i = 0; i < length; ++i) {
        uint64_t nx = x + (orientation == horizontal ? i : 0);
        uint64_t ny = y + (orientation == vertical ? i : 0);


        if (nx >= game_values.width || ny >= game_values.height) {
            return false;
        }


        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                uint64_t tx = nx + dx;
                uint64_t ty = ny + dy;
                if (tx < game_values.width && ty < game_values.height) {
                    if (game_values.ships.find({tx, ty}) != game_values.ships.end()) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}


void PlaceShipsAlongEdges(CommandsGame &game_values) {
    uint64_t width = game_values.width;
    uint64_t height = game_values.height;

    uint64_t count4 = game_values.count_fourth;
    uint64_t count3 = game_values.count_third;
    uint64_t count2 = game_values.count_second;

    for (uint64_t i = 0; i < height; i += 2) {
        bool all_placed = false;

        for (uint64_t j = 0; j < width; ++j) {
            bool flag = false;

            if (count4 > 0) {
                if (j + 3 < width && flag == false) {
                    game_values.ships[{j, i}].type_ship = 4;
                    game_values.ships[{j, i}].orientation = horizontal;
                    count4--;
                    j += 4;
                    flag = true;
                    continue;
                } else if (j + 2 < width && flag == false) {
                    game_values.ships[{j, i}].type_ship = 3;
                    game_values.ships[{j, i}].orientation = horizontal;
                    count3--;
                    j += 3;
                    continue;
                } else if (j + 1 < width && flag == false) {
                    game_values.ships[{j, i}].type_ship = 2;
                    game_values.ships[{j, i}].orientation = horizontal;
                    count2--;
                    j += 2;
                    continue;
                }
            } else if (count3 > 0 && flag == false) {
                if (j + 2 < width && flag == false) {
                    game_values.ships[{j, i}].type_ship = 3;
                    game_values.ships[{j, i}].orientation = horizontal;
                    count3--;
                    j += 3;
                    continue;
                } else if (j + 1 < width && flag == false) {
                    game_values.ships[{j, i}].type_ship = 2;
                    game_values.ships[{j, i}].orientation = horizontal;
                    count2--;
                    j += 2;
                    continue;
                }
            } else if (count2 > 0 && flag == false) {
                if (j + 1 < width && flag == false) {
                    game_values.ships[{j, i}].type_ship = 2;
                    game_values.ships[{j, i}].orientation = horizontal;
                    count2--;
                    j += 2;
                    continue;
                }
            } else {
                all_placed = true;
                break;
            }
        }

        if (all_placed == true) {
            break;
        }
    }
}


void placeSingleDeckShipsRandomly(CommandsGame &game_values) {
    std::vector<std::pair<uint64_t, uint64_t> > free_cells;
    free_cells.reserve(game_values.width * game_values.height);


    for (uint64_t y = 0; y < game_values.height; ++y) {
        for (uint64_t x = 0; x < game_values.width; ++x) {
            if (isValidPosition(game_values, x, y, 1, horizontal)) {
                free_cells.emplace_back(x, y);
            }
        }
    }


    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(free_cells.begin(), free_cells.end(), g);

    uint64_t count_ships_one = game_values.count_first;
    for (auto &cell: free_cells) {
        if (count_ships_one == 0) break;
        uint64_t x = cell.first;
        uint64_t y = cell.second;
        if (isValidPosition(game_values, x, y, 1, horizontal)) {
            Ship current_ship = {1, horizontal};
            game_values.ships[{x, y}] = current_ship;
            --count_ships_one;
        }
    }
}


void GameCommands::CreateSlave(CommandsGame &game_values) const {
    game_values.role = slave;
}


void GameCommands::CreateMaster(CommandsGame &game_values) const {
    game_values.role = master;
    game_values.width = 10000;
    game_values.height = 1000;
    game_values.count_first = 500;
    game_values.count_second = 0;
    game_values.count_third = 0;
    game_values.count_fourth = 10000;

}


void GameCommands::Create(const std::string &mode, CommandsGame &game_values) const {
    if (mode == "master") {
        CreateMaster(game_values);
    } else if (mode == "slave") {
        CreateSlave(game_values);
    } else {
        std::cerr << "Unknown Command: " << mode << std::endl;
    }
}


bool GameCommands::CanShoot(const CommandsGame &game_values, uint32_t x, uint32_t y) const {
    if (x >= game_values.width || y >= game_values.height) {
        return false;
    }
    auto it = game_values.opponents_ship.find({y, x});
    if (it == game_values.opponents_ship.end() || it->second == 0) {
        return true;
    }
    return false;
}

void GameCommands::Shoot(CommandsGame &game_values, uint32_t x, uint32_t y) const {
    std::cout << x << ' ' << y << std::endl;
    game_values.opponents_ship[{y, x}] = 1;
    game_values.shot_last_width = x;
    game_values.shot_last_height = y;
}

void GameCommands::CustomStrategy(CommandsGame &game_values) const {
    if (game_values.set_result == "hit") {
        uint32_t lx = (uint32_t) game_values.shot_last_width;
        uint32_t ly = (uint32_t) game_values.shot_last_height;
        bool already_in = false;
        for (auto &ph: game_values.partial_hits) {
            if (ph.first == lx && ph.second == ly) {
                already_in = true;
                break;
            }
        }
        if (!already_in) {
            game_values.partial_hits.push_back({lx, ly});
        }
    } else if (game_values.set_result == "kill") {
        game_values.partial_hits.clear();
    }


    if (!game_values.partial_hits.empty()) {
        std::sort(game_values.partial_hits.begin(), game_values.partial_hits.end());

        auto try_expand_single = [&](uint32_t x, uint32_t y) -> bool {
            if (x > 0 && CanShoot(game_values, x - 1, y)) {
                Shoot(game_values, x - 1, y);
                return true;
            }
            if (CanShoot(game_values, x + 1, y)) {
                Shoot(game_values, x + 1, y);
                return true;
            }
            if (y > 0 && CanShoot(game_values, x, y - 1)) {
                Shoot(game_values, x, y - 1);
                return true;
            }
            if (CanShoot(game_values, x, y + 1)) {
                Shoot(game_values, x, y + 1);
                return true;
            }
            return false;
        };

        auto try_expand_line = [&](bool horizontal, uint32_t min_x, uint32_t max_x, uint32_t min_y,
                                   uint32_t max_y) -> bool {
            if (horizontal) {
                if (min_x > 0 && CanShoot(game_values, min_x - 1, min_y)) {
                    Shoot(game_values, min_x - 1, min_y);
                    return true;
                }

                if (CanShoot(game_values, max_x + 1, min_y)) {
                    Shoot(game_values, max_x + 1, min_y);
                    return true;
                }
            } else {
                if (min_y > 0 && CanShoot(game_values, min_x, min_y - 1)) {
                    Shoot(game_values, min_x, min_y - 1);
                    return true;
                }
                if (CanShoot(game_values, min_x, max_y + 1)) {
                    Shoot(game_values, min_x, max_y + 1);
                    return true;
                }
            }
            return false;
        };

        bool shot_done = false;
        if (game_values.partial_hits.size() == 1) {
            uint32_t x = game_values.partial_hits[0].first;
            uint32_t y = game_values.partial_hits[0].second;
            shot_done = try_expand_single(x, y);
        } else {
            uint32_t min_x = game_values.partial_hits.front().first;
            uint32_t max_x = game_values.partial_hits.back().first;
            uint32_t min_y = game_values.partial_hits.front().second;
            uint32_t max_y = game_values.partial_hits.back().second;

            bool horizontal = false;
            if (game_values.partial_hits.size() >= 2 &&
                game_values.partial_hits[0].second == game_values.partial_hits[1].second) {
                horizontal = true;
            }
            shot_done = try_expand_line(horizontal, min_x, max_x, min_y, max_y);
        }

        if (shot_done) {
            return;
        }
    }


    if (!game_values.pattern4_done) {
        bool found = false;
        for (uint32_t y = 0; y < game_values.height && !found; ++y) {
            for (uint32_t x = 0; x < game_values.width && !found; ++x) {
                if ((x + y) % 4 == 0 && CanShoot(game_values, x, y)) {
                    Shoot(game_values, x, y);
                    found = true;
                }
            }
        }
        if (!found) {
            game_values.pattern4_done = true;
        } else {
            return;
        }
    } {
        bool found = false;
        for (uint32_t y = 0; y < game_values.height && !found; ++y) {
            for (uint32_t x = 0; x < game_values.width && !found; ++x) {
                if (((x + y) % 2 == 0) && CanShoot(game_values, x, y)) {
                    Shoot(game_values, x, y);
                    found = true;
                }
            }
        }
        if (found) {
            return;
        }
    }


    for (uint32_t y = 0; y < game_values.height; ++y) {
        for (uint32_t x = 0; x < game_values.width; ++x) {
            if (CanShoot(game_values, x, y)) {
                Shoot(game_values, x, y);
                return;
            }
        }
    }


    std::cout << "0 0\n";
}


void GameCommands::OrderedStrategy(CommandsGame &game_values) const {
    bool flag = false;
    for (int i = 0; i < game_values.height; ++i) {
        for (int j = 0; j < game_values.width; ++j) {
            if (game_values.opponents_ship[{i, j}] == 0) {
                game_values.opponents_ship[{i, j}] = 1;

                std::cout << j << ' ' << i << std::endl;
                game_values.shot_last_height = i;
                game_values.shot_last_width = j;

                flag = true;
                break;
            }
        }
        if (flag) {
            break;
        }
    }
}

UniqueRandomGenerator::UniqueRandomGenerator(int min, int max) {
    for (int i = min; i <= max; ++i) {
        numbers.push_back(i);
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(numbers.begin(), numbers.end(), gen);
}

int UniqueRandomGenerator::GetNext() {
    if (currentIndex >= numbers.size()) {
        throw std::out_of_range("All numbers was used");
    }

    return numbers[currentIndex++];
}

void UniqueRandomGenerator::Reset() {
    currentIndex = 0;
    std::random_device rd;
    std::mt19937 gen(rd());

    std::shuffle(numbers.begin(), numbers.end(), gen);
}

void GameCommands::StartGame(CommandsGame &game_values) const {
    game_values.start = true;
    game_values.stop = false;

    PlaceShipsAlongEdges(game_values);
    placeSingleDeckShipsRandomly(game_values);
    std::cout << "ok" << "\n";
}

void GameCommands::StopGame(CommandsGame &game_values) const {
    game_values.start = false;
    game_values.stop = true;

    game_values.width = 0;
    game_values.height = 0;
    game_values.count_first = 0;
    game_values.count_second = 0;
    game_values.count_third = 0;
    game_values.count_fourth = 0;

    game_values.strategy = std::string{};
    game_values.strategy = std::string{};
    game_values.set_result = std::string{};

    std::cout << "ok" << "\n";
}

void GameCommands::SetWidth(uint64_t N, CommandsGame &game_values) const {
    game_values.width = N;
}

void GameCommands::GetWidth(CommandsGame &game_values) const {
    std::cout << game_values.width << "\n";
}

void GameCommands::SetHeight(uint64_t N, CommandsGame &game_values) const {
    game_values.height = N;
}

void GameCommands::GetHeight(CommandsGame &game_values) const {
    std::cout << game_values.width << "\n";
}


bool IsSuccessfulSetCount(Command &command, CommandsGame &game_values) {
    if (command.count == 1) {
        if (game_values.count_first == command.N) {
            return true;
        }

        return false;
    } else if (command.count == 2) {
        if (game_values.count_second == command.N) {
            return true;
        }

        return false;
    } else if (command.count == 3) {
        if (game_values.count_third == command.N) {
            return true;
        }

        return false;
    } else if (command.count == 4) {
        if (game_values.count_fourth == command.N) {
            return true;
        }

        return false;
    }
}

void GameCommands::SetCount(int shipType, uint64_t N, CommandsGame &game_values) const {
    if (shipType == 1) {
        game_values.count_first = N;
    } else if (shipType == 2) {
        game_values.count_second = N;
    } else if (shipType == 3) {
        game_values.count_third = N;
    } else if (shipType == 4) {
        game_values.count_fourth = N;
    }
}

void GameCommands::GetCount(uint32_t shipType, CommandsGame &game_values) const {
    if (shipType == 1) {
        std::cout << game_values.count_first << "\n";
    } else if (shipType == 2) {
        std::cout << game_values.count_second << "\n";
    } else if (shipType == 3) {
        std::cout << game_values.count_third << "\n";
    } else if (shipType == 4) {
        std::cout << game_values.count_fourth << "\n";
    }
}

void GameCommands::SetStrategy(const std::string &strategy, CommandsGame &game_values) const {
    game_values.strategy = strategy;

    std::cout << "ok" << "\n";
}


void GameCommands::Shot(CommandsGame &game_values) const {
    if (game_values.strategy == "ordered") {
        OrderedStrategy(game_values);
    } else if (game_values.strategy == "custom") {
        CustomStrategy(game_values);
    }
}

void GameCommands::GetNextShot(Command &command, CommandsGame &game_values) const {
    uint64_t X = command.X;
    uint64_t Y = command.Y;
    game_values.shot.first = X;
    game_values.shot.second = Y;

    std::string result = "miss";

    auto state_it = game_values.opponents_ship.find({X, Y});
    if (state_it != game_values.opponents_ship.end()) {
        if (game_values.opponents_ship[{X, Y}] == 3) {
            std::cout << "kill" << "\n";
        } else if (game_values.opponents_ship[{X, Y}] == 2) {
            std::cout << "hit" << "\n";
        }

        return;
    }


    bool found_ship = false;
    auto hit_ship_it = game_values.ships.end();

    for (auto it = game_values.ships.begin(); it != game_values.ships.end(); ++it) {
        uint64_t shipX = it->first.first;
        uint64_t shipY = it->first.second;
        uint8_t size = it->second.type_ship;
        Orientation orient = it->second.orientation;

        if (orient == horizontal) {
            if (Y == shipY && X >= shipX && X < shipX + size) {
                found_ship = true;
                hit_ship_it = it;
                break;
            }
        } else {
            if (X == shipX && Y >= shipY && Y < shipY + size) {
                found_ship = true;
                hit_ship_it = it;
                break;
            }
        }
    }

    if (!found_ship) {
        game_values.opponents_ship[{X, Y}] = 1;
        std::cout << "miss\n";
        return;
    }

    game_values.opponents_ship[{X, Y}] = 2;

    hit_ship_it->second.hits += 1;
    uint8_t hits = hit_ship_it->second.hits;
    uint8_t ship_size = hit_ship_it->second.type_ship;


    if (hits == ship_size) {
        uint64_t startX = hit_ship_it->first.first;
        uint64_t startY = hit_ship_it->first.second;
        Orientation orient = hit_ship_it->second.orientation;

        if (orient == horizontal) {
            for (uint64_t i = 0; i < ship_size; ++i) {
                game_values.opponents_ship[{startX + i, startY}] = 3;
            }
        } else {
            for (uint64_t i = 0; i < ship_size; ++i) {
                game_values.opponents_ship[{startX, startY + i}] = 3;
            }
        }

        switch (ship_size) {
            case 1:
                game_values.destroyed_first++;
                break;
            case 2:
                game_values.destroyed_second++;
                break;
            case 3:
                game_values.destroyed_third++;
                break;
            case 4:
                game_values.destroyed_fourth++;
                break;
        }


        bool all_destroyed = true;
        if (game_values.destroyed_first != game_values.count_first) {
            all_destroyed = false;
        }
        if (game_values.destroyed_second != game_values.count_second) {
            all_destroyed = false;
        }
        if (game_values.destroyed_third != game_values.count_third) {
            all_destroyed = false;
        }
        if (game_values.destroyed_fourth != game_values.count_fourth) {
            all_destroyed = false;
        }

        if (all_destroyed) {
            game_values.lose = true;
            game_values.finished = true;
        }
        result = "kill";
    } else {
        result = "hit";
    }


    std::cout << result << "\n";
}


void ShipIsKilled(CommandsGame &game_values) {
    uint64_t X = game_values.shot_last_width;
    uint64_t Y = game_values.shot_last_height;


    bool left_2 = false;
    bool right_2 = false;
    bool up_2 = false;
    bool down_2 = false;

    bool horizontal = false;
    bool vertical = false;


    if (X > 0 && game_values.opponents_ship[{X - 1, Y}] == 2) {
        left_2 = true;
        horizontal = true;
    }
    if (game_values.opponents_ship[{X + 1, Y}] == 2) {
        right_2 = true;
        horizontal = true;
    }


    if (!horizontal) {
        if (Y > 0 && game_values.opponents_ship[{X, Y - 1}] == 2) {
            up_2 = true;
            vertical = true;
        }
        if (game_values.opponents_ship[{X, Y + 1}] == 2) {
            down_2 = true;
            vertical = true;
        }
    }


    uint64_t ship_size = 1;

    game_values.opponents_ship[{X, Y}] = 3;

    if (!horizontal && !vertical) {
        ship_size = 1;
    } else if (horizontal) {
        if (left_2) {
            game_values.opponents_ship[{X - 1, Y}] = 3;
            ship_size++;
            if (X > 1 && game_values.opponents_ship[{X - 2, Y}] == 2) {
                game_values.opponents_ship[{X - 2, Y}] = 3;
                ship_size++;
                if (X > 2 && game_values.opponents_ship[{X - 3, Y}] == 2) {
                    game_values.opponents_ship[{X - 3, Y}] = 3;
                    ship_size++;
                }
            }
        }

        if (right_2) {
            game_values.opponents_ship[{X + 1, Y}] = 3;
            ship_size++;
            if (game_values.opponents_ship[{X + 2, Y}] == 2) {
                game_values.opponents_ship[{X + 2, Y}] = 3;
                ship_size++;
                if (game_values.opponents_ship[{X + 3, Y}] == 2) {
                    game_values.opponents_ship[{X + 3, Y}] = 3;
                    ship_size++;
                }
            }
        }
    } else if (vertical) {
        if (up_2) {
            game_values.opponents_ship[{X, Y - 1}] = 3;
            ship_size++;
            if (Y > 1 && game_values.opponents_ship[{X, Y - 2}] == 2) {
                game_values.opponents_ship[{X, Y - 2}] = 3;
                ship_size++;
                if (Y > 2 && game_values.opponents_ship[{X, Y - 3}] == 2) {
                    game_values.opponents_ship[{X, Y - 3}] = 3;
                    ship_size++;
                }
            }
        }

        if (down_2) {
            game_values.opponents_ship[{X, Y + 1}] = 3;
            ship_size++;
            if (game_values.opponents_ship[{X, Y + 2}] == 2) {
                game_values.opponents_ship[{X, Y + 2}] = 3;
                ship_size++;
                if (game_values.opponents_ship[{X, Y + 3}] == 2) {
                    game_values.opponents_ship[{X, Y + 3}] = 3;
                    ship_size++;
                }
            }
        }
    }


    switch (ship_size) {
        case 1:
            game_values.destroyed_first++;
            break;
        case 2:
            game_values.destroyed_second++;
            break;
        case 3:
            game_values.destroyed_third++;
            break;
        case 4:
            game_values.destroyed_fourth++;
            break;
        default:

            break;
    }


    bool all_destroyed = true;
    if (game_values.destroyed_first != game_values.count_first) {
        all_destroyed = false;
    }
    if (game_values.destroyed_second != game_values.count_second) {
        all_destroyed = false;
    }
    if (game_values.destroyed_third != game_values.count_third) {
        all_destroyed = false;
    }
    if (game_values.destroyed_fourth != game_values.count_fourth) {
        all_destroyed = false;
    }

    if (all_destroyed) {
        game_values.win = true;
        game_values.finished = true;
    }
}

void GameCommands::SetResult(const std::string &result, CommandsGame &game_values) const {
    game_values.set_result = result;
    uint64_t X = game_values.shot_last_width;
    uint64_t Y = game_values.shot_last_height;


    if (result == "miss") {
        game_values.opponents_ship[{X, Y}] = 1;
    } else if (result == "hit") {
        game_values.opponents_ship[{X, Y}] = 2;
    } else if (result == "kill") {
        game_values.opponents_ship[{X, Y}] = 2;
        ShipIsKilled(game_values);
        game_values.partial_hits.clear();
    }

    std::cout << "ok" << std::endl;
}

void GameCommands::IsFinished(CommandsGame &game_values) const {
    if (game_values.finished == true) {
        std::cout << "yes" << '\n';
    } else {
        std::cout << "no" << '\n';
    }
}

void GameCommands::IsWin(CommandsGame &game_values) const {
    if (game_values.win == true) {
        std::cout << "yes" << '\n';
    } else {
        std::cout << "no" << '\n';
    }
}

void GameCommands::IsLose(CommandsGame &game_values) const {
    if (game_values.lose == true) {
        std::cout << "yes" << '\n';
    } else {
        std::cout << "no" << '\n';
    }
}

void GameCommands::Dump(const std::string &path, CommandsGame &game_values) const {
    game_values.dump_path = path;

    std::ofstream ofs(path);
    if (!ofs.is_open()) {
        std::cout << "failed" << std::endl;
        return;
    }


    ofs << game_values.width << " " << game_values.height << "\n";

    std::set<std::pair<uint64_t, uint64_t> > visited;

    for (auto &kv: game_values.ships) {
        if (visited.find(kv.first) != visited.end()) {
            continue;
        }

        Ship sh = kv.second;
        uint64_t sx = kv.first.first;
        uint64_t sy = kv.first.second;


        if (sh.orientation == horizontal) {
            while (sx > 0 &&
                   game_values.ships.find({sx - 1, sy}) != game_values.ships.end() &&
                   game_values.ships.at({sx - 1, sy}).type_ship == sh.type_ship &&
                   game_values.ships.at({sx - 1, sy}).orientation == horizontal) {
                sx--;
            }
        } else {
            while (sy > 0 &&
                   game_values.ships.find({sx, sy - 1}) != game_values.ships.end() &&
                   game_values.ships.at({sx, sy - 1}).type_ship == sh.type_ship &&
                   game_values.ships.at({sx, sy - 1}).orientation == vertical) {
                sy--;
            }
        }


        if (sh.orientation == horizontal) {
            for (uint8_t i = 0; i < sh.type_ship; i++) {
                visited.insert({sx + i, sy});
            }
            ofs << (int) sh.type_ship << " h " << sx << " " << sy << "\n";
        } else {
            for (uint8_t i = 0; i < sh.type_ship; i++) {
                visited.insert({sx, sy + i});
            }
            ofs << (int) sh.type_ship << " v " << sx << " " << sy << "\n";
        }
    }

    ofs.close();
    std::cout << "ok" << std::endl;
}


void GameCommands::Load(const std::string &path, CommandsGame &game_values) const {
    game_values.load_path = path;

    std::ifstream ifs(path);
    if (!ifs.is_open()) {
        std::cout << "failed" << std::endl;
        return;
    }

    uint64_t w, h;
    if (!(ifs >> w >> h)) {
        std::cout << "failed" << std::endl;
        return;
    }


    game_values.width = w;
    game_values.height = h;


    game_values.ships.clear();


    uint32_t type_val;
    char orient_char;
    uint64_t x, y;
    while (ifs >> type_val >> orient_char >> x >> y) {
        Ship ship;
        ship.type_ship = type_val;

        if (orient_char == 'h') {
            ship.orientation = horizontal;
        } else if (orient_char == 'v') {
            ship.orientation = vertical;
        } else {
            std::cout << "failed" << std::endl;
            return;
        }

        if (type_val == 1) {
            game_values.count_first++;
        } else if (type_val == 2) {
            game_values.count_second++;
        } else if (type_val == 3) {
            game_values.count_third++;
        } else if (type_val == 4) {
            game_values.count_fourth++;
        }


        game_values.ships[{x, y}] = ship;
    }

    if (!ifs.eof() && ifs.fail()) {
        std::cout << "failed" << std::endl;
        return;
    }

    std::cout << "ok" << std::endl;
}
