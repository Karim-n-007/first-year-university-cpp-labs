#pragma once
#include <iostream>
#include <string>
#include <cpr/cpr.h>

#ifndef REQUESTS_H
#define REQUESTS_H


struct Arguments {
    std::string date;
    std::string from;
    std::string to;
    bool gui = false;
};


struct RequestsURL {
    std::string SaintPetersburg = "c2";
    std::string Pscov = "c25";
    std::string date;

    std::string shedule_station_to_station = "https://api.rasp.yandex.net/v3.0/search/";
    std::string all_stations = "https://api.rasp.yandex.net/v3.0/stations_list";
};

struct Path {
    std::filesystem::path current_path = std::filesystem::current_path();
    std::filesystem::path parent_path = current_path.parent_path();
    std::filesystem::path cache_path = parent_path / "cache ";
    std::filesystem::path cache_time = cache_path / "LastUpdate";
};

struct NamesCache {
    std::string all_data = "CacheAllData.json";
    std::string time_data = "TimeData.txt";

    std::string station_to_station = "CacheStationToStation.json";
    std::string time_station_to_station = "TimeStationToStation.txt";

    std::string station_to_station_return = "CacheStationToStationFrom.json";

};


class Requests {
public:
    cpr::Response GetRequestAllData();

    cpr::Response GetRequestStationToStation(Arguments& args);

    cpr::Response GetRequestStationToStationReturn(Arguments& args);

private:
    std::string key = "dff1f791-b94e-4c6e-9197-b742f9ea41c3";
    RequestsURL requests_url;
};


#endif //REQUESTS_H



