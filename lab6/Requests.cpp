#include "Requests.h"


cpr::Response Requests::GetRequestAllData() {
    cpr::Response response = cpr::Get(cpr::Url{requests_url.all_stations},
 cpr::Parameters{{"apikey", key},
 {"format", "json"},
 {"lang", "ru_RU"}});

    return response;
}

cpr::Response Requests::GetRequestStationToStation(Arguments& args) {
    cpr::Response response = cpr::Get(cpr::Url{requests_url.shedule_station_to_station},
        cpr::Parameters{{"apikey", key},
        {"format", "json"},
        {"lang", "ru_RU"},
        {"from", args.from},
        {"to", args.to},
        {"date", args.date},
        {"transfers", "true"}});

    return response;
}


cpr::Response Requests::GetRequestStationToStationReturn(Arguments& args) {
    cpr::Response response = cpr::Get(cpr::Url{requests_url.shedule_station_to_station},
        cpr::Parameters{{"apikey", key},
        {"format", "json"},
        {"lang", "ru_RU"},
        {"from", args.to},
        {"to", args.from},
        {"date", args.date},
        {"transfers", "true"}});

    return response;
}
