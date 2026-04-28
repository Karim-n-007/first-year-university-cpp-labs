#pragma once


#include <string>
#include <cstdint>
#include <vector>
#include <map>

enum Name {
    Unknown = 0,
    Exit,
    ping,
    create,
    start,
    stop,
    set_width_N,
    get_width,
    set_height,
    get_height,
    set_count,
    get_count,
    set_strategy,
    shot_XY,
    shot,
    set_result,
    finished,
    win,
    lose,
    dump,
    load
};


struct Command {
    Name name;
    uint64_t N = 0;
    uint32_t count = 0;
    std::string strategy;
    std::string result;
    std::string PATH;

    uint64_t X;
    uint64_t Y;
};

enum Role {
    master,
    slave
};


enum Orientation {
    horizontal,
    vertical
};


struct Ship {
    uint8_t type_ship = 0;
    Orientation orientation;
    uint8_t hits = 0;
};



struct CommandsGame {
    Role role;

    bool start = false;
    bool stop = false;
    bool finished = false;
    bool win = false;
    bool lose = false;
    bool searching_ship = false;
    bool pattern4_done = false;

    uint64_t width = 0;
    uint64_t height = 0;
    uint64_t count_first = 0;
    uint64_t count_second = 0;
    uint64_t count_third = 0;
    uint64_t count_fourth = 0;
    uint64_t shot_last_width = 0;
    uint64_t shot_last_height = 0;

    uint64_t destroyed_first = 0;
    uint64_t destroyed_second = 0;
    uint64_t destroyed_third = 0;
    uint64_t destroyed_fourth = 0;

    std::string strategy = "custom";
    std::string shot_XY;
    std::string set_result;
    std::string dump_path;
    std::string load_path;

    std::pair<uint64_t, uint64_t> shot;

    std::map<std::pair<uint64_t, uint64_t>, Ship> ships;
    std::map<std::pair<uint64_t, uint64_t>, uint8_t> opponents_ship;
    std::vector<std::pair<uint32_t, uint32_t> > partial_hits;

};


std::string ToLower(const std::string &str);

std::vector<std::string> Tokenize(const std::string &command);

int getRandomNumber(int min, int max);

void GetCommandExit(Command &cmd);

void GetCommandPing(Command &cmd);

void GetCommandCreate(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandStart(Command &cmd);

void GetCommandStop(Command &cmd);


void GetCommandSetWidth(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandSetHeight(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandSetCount(const std::vector<std::string> &tokens, Command &cmd);

void CustomStrategy();

void OrderedStrategy();

void GetCommandSetStrategy(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandSetResult(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandSet(const std::vector<std::string> &tokens, Command &cmd);


void GetCommandGetWidth(Command &cmd);

void GetCommandGetHeight(Command &cmd);

void GetCommandGetCount(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandGet(const std::vector<std::string> &tokens, Command &cmd);


void GetCommandShot(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandFinished(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandWin(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandLose(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandDump(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandLoad(const std::vector<std::string> &tokens, Command &cmd);

void GetCommandUnknown(Command &cmd);

void PrintCommand(const Command &cmd);


void GetCommand(const std::string &command, Command &cmd);


bool isValidPosition(const CommandsGame &game_values, uint64_t x, uint64_t y, uint8_t length, Orientation orientation);

bool IsSuccessfulSetCount(Command &command, CommandsGame &game_values);

class GameCommands {
public:
    void Ping();

    void Create(const std::string &mode, CommandsGame &game_values) const;

    void StartGame(CommandsGame &game_values) const;

    void StopGame(CommandsGame &game_values) const;

    void SetWidth(uint64_t N, CommandsGame &game_values) const;

    void GetWidth(CommandsGame &game_values) const;

    void SetHeight(uint64_t N, CommandsGame &game_values) const;

    void GetHeight(CommandsGame &game_values) const;


    void SetCount(int shipType, uint64_t N, CommandsGame &game_values) const;

    void GetCount(uint32_t shipType, CommandsGame &game_values) const;

    void SetStrategy(const std::string &strategy, CommandsGame &game_values) const;

    void Shot(CommandsGame &game_values) const;

    void GetNextShot(Command &command, CommandsGame &game_values) const;

    void SetResult(const std::string &result, CommandsGame &game_values) const;

    void IsFinished(CommandsGame &game_values) const;

    void IsWin(CommandsGame &game_values) const;

    void IsLose(CommandsGame &game_values) const;

    void Dump(const std::string &path, CommandsGame& game_values) const;

    void Load(const std::string &path, CommandsGame& game_values) const;

    bool CanShoot(const CommandsGame &game_values, uint32_t x, uint32_t y) const;

    void Shoot(CommandsGame &game_values, uint32_t x, uint32_t y) const;

private:
    void CreateMaster(CommandsGame &game_values) const;

    void CreateSlave(CommandsGame &game_values) const;

    void CustomStrategy(CommandsGame &game_values) const;

    void OrderedStrategy(CommandsGame &game_values) const;

};


class UniqueRandomGenerator {
public:
    std::vector<int> numbers;
    size_t currentIndex = 0;

    UniqueRandomGenerator(int min, int max);

    int GetNext();

    void Reset();
};

