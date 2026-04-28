#pragma once
#include <filesystem>
#include <nlohmann/json.hpp>

#include "Requests.h"

#ifndef CACHE_H
#define CACHE_H

using json = nlohmann::json;


class Cache {
public:
    void CacheAllStation(Arguments& args);

    void CacheStationToStation(Arguments& args);

private:
    Requests requests = {};
    RequestsURL requests_url = {};
    NamesCache names_cache = {};
    Path path = {};
    

    time_t minute = 60;
    time_t hour = 60 * 60;
    time_t day = 60 * 60 * 24;


    bool IsDiffMore(time_t current_time, time_t prev_time, std::fstream& cache_date, time_t diff, std::string& last_date, std::string& last_from, std::string& last_to, Arguments& args);

    bool IsGetRequestAllData(Arguments& date);

    bool IsGetRequestStationToStation(Arguments& date);
};

#endif //CACHE_H
