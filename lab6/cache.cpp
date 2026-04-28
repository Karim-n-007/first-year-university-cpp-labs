#include "cache.h"


void::Cache::CacheAllStation(Arguments& args) {
    if (IsGetRequestAllData(args)) {
        cpr::Response response = requests.GetRequestAllData();

        json data = json::parse(response.text);


        std::ofstream cache_all_data(path.cache_path / names_cache.all_data);
        if (!cache_all_data.is_open()) {
            std::cerr << "Failed to open cache file: " << names_cache.all_data << std::endl;
            exit(EXIT_FAILURE);
        }

        cache_all_data << data.dump(4);
    }
}

void Cache::CacheStationToStation(Arguments& args) {
    if (IsGetRequestStationToStation(args)) {
        cpr::Response response = requests.GetRequestStationToStation(args);

        json data = json::parse(response.text);

        std::ofstream cache_all_data(path.cache_path / names_cache.station_to_station);
        if (!cache_all_data.is_open()) {
            std::cerr << "Failed to open cache file: " << names_cache.station_to_station << std::endl;
            exit(EXIT_FAILURE);
        }
        



        cpr::Response response2 = requests.GetRequestStationToStationReturn(args);

        json data2 = json::parse(response2.text);

        std::ofstream cache_all_data2(path.cache_path / names_cache.station_to_station_return);
        if (!cache_all_data.is_open()) {
            std::cerr << "Failed to open cache file: " << names_cache.station_to_station_return << std::endl;
            exit(EXIT_FAILURE);
        }

        
        cache_all_data << data.dump(4);
        cache_all_data2 << data2.dump(4);
    }
}




bool Cache::IsDiffMore(time_t current_time, time_t prev_time, std::fstream& cache_date, time_t diff, std::string& last_date, std::string& last_from, std::string& last_to, Arguments& args){
    if ( ((current_time - prev_time) > diff) || ((last_date != args.date)) || (last_from != args.from)  || (last_to != args.to)) {
        std::string time_str = std::ctime(&current_time);
        cache_date.clear();
        cache_date.seekp(0, std::ios::beg);

        cache_date << current_time << "\n";
        cache_date << args.date << "\n";
        cache_date << args.from << "\n";
        cache_date << args.to << "\n";
        cache_date << time_str << "\n";


        return true;
    }

    return false;
}


bool Cache::IsGetRequestAllData(Arguments& args) {
    std::fstream cache_date(path.cache_time / names_cache.time_data, std::ios::in | std::ios::out);
    if (!cache_date.is_open()) {
        std::cerr << "Failed to open cache file: " << names_cache.time_data << ' ' << path.cache_time / names_cache.time_data << std::endl;
        exit(EXIT_FAILURE);
    }

    time_t prev_time;
    std::string last_date;
    std::string last_from;
    std::string last_to;
    
    cache_date >> prev_time;
    cache_date >> last_date;
    cache_date >> last_from;
    cache_date >> last_to;

    auto now = std::chrono::system_clock::now();
    time_t current_time = std::chrono::system_clock::to_time_t(now);

    if ( ((current_time - prev_time) > day) || (last_from != args.from) || (last_to != args.to)) {
        std::string time_str = std::ctime(&current_time);
        cache_date.clear();
        cache_date.seekp(0, std::ios::beg);

        cache_date << current_time << "\n";
        cache_date << args.date << "\n";
        cache_date << args.from << "\n";
        cache_date << args.to << "\n";
        cache_date << time_str << "\n";

        return true;
    }

    return false;
}

bool Cache::IsGetRequestStationToStation(Arguments& args) {
    std::fstream cache_date(path.cache_time / names_cache.time_station_to_station, std::ios::in | std::ios::out);
    if (!cache_date.is_open()) {
        std::cerr << "Failed to open cache file: " << names_cache.time_station_to_station << ' ' << path.cache_time / names_cache.time_station_to_station << std::endl;
        exit(EXIT_FAILURE);
    }

    time_t prev_time;
    std::string last_date;
    std::string last_from;
    std::string last_to;
    
    cache_date >> prev_time;
    cache_date >> last_date;
    cache_date >> last_from;
    cache_date >> last_to;


    auto now = std::chrono::system_clock::now();
    time_t now_time = std::chrono::system_clock::to_time_t(now);


    return IsDiffMore(now_time, prev_time, cache_date, hour, last_date, last_from, last_to, args);
}
