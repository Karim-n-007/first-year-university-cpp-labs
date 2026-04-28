#include "Labwork.h"

void PrintWays(Path& path, NamesCache& files) {
    std::ifstream f(path.cache_path / files.station_to_station);
    json stations = json::parse(f);

    std::cout << "\033[0m" << "From:" << "\033[34m " << \
    stations["search"]["from"]["title"] << "\033[0m " << "to " << "\033[34m" << \
    stations["search"]["to"]["title"] << "\n";

    std::cout << "\033[36mTotal route: " << "\033[0m" << stations["pagination"]["total"] << "\033[0m\n";


    bool has_transfer = false;
    for (size_t i = 0; i < stations["segments"].size(); ++i) {
        if (stations["segments"][i]["has_transfers"] == true) {
            has_transfer = true;
        } else {
            has_transfer = false;
        }

        
        if (has_transfer == false) {
            std::cout << "\033[35m____________________________________________\n";
            if (i < 9) {
                std::cout << "|\033[31m                 way № " << i + 1 << "\033[35m                  |\n";
            } else {
                std::cout << "|\033[31m                 way № " << i + 1 << "\033[35m                 |\n";
            }
            std::cout << "|__________________________________________|\n";

            if (stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] == nullptr) {
                std::cout << "|\033[36m                price: " << stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m               |\n";
            } else if (stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] < 1000) {
                std::cout << "|\033[36m                price: " << stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m                |\n";
            } else if (stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] < 10000){
                std::cout << "|\033[36m                price: " << stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m               |\n";
            } else {
                std::cout << "|\033[36m                price: " << stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m              |\n";
            }
            std::cout << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";
            

            std::string transport = stations["segments"][i]["from"]["transport_type"];

            if (transport.size() == 3) {
                std::cout << "|\033[34m             transport: " << stations["segments"][i]["from"]["transport_type"] << "\033[35m             |\n";
            } else if (transport.size() == 5) {
                std::cout << "|\033[34m            transport: " << stations["segments"][i]["from"]["transport_type"] << "\033[35m            |\n";
            } else if (transport.size() == 8) {
                std::cout << "|\033[34m           transport: " << stations["segments"][i]["from"]["transport_type"] << "\033[35m          |\n";
            } else if (transport.size() == 10) {
                std::cout << "|\033[34m          transport: " << stations["segments"][i]["from"]["transport_type"] << "\033[35m         |\n";
            }
            std::cout << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";


            std::cout << "|\033[33m  departure: " << stations["segments"][i]["departure"] << "\033[35m  |    ";
            std::cout << "\033[0mFrom:\033[36m " << stations["segments"][i]["from"]["title"] << "\033[0m\n";
            std::cout << "\033[35m‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";


            std::cout << "|\033[32m   arrival: " << stations["segments"][i]["arrival"] << "\033[35m   |    ";
            std::cout << "\033[0mTo: \033[31m" << stations["segments"][i]["to"]["title"] << "\n";
            std::cout << "\033[35m‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";


            std::cout << "\n";
            
        } else if (has_transfer == true) {
            std::cout << "\n\n";

            std::cout << "\033[35m____________________________________________\n";
            if (i < 9) {
                std::cout << "|\033[31m          way № " << i + 1 << "\033[93m   (with transfer)               |\n";
            } else {
                std::cout << "|\033[31m         way № " << i + 1 << "\033[93m   (with transfer)       \033[35m|\n";
            }
            std::cout << "|__________________________________________|\n";
            
            for (int j = 0; j < stations["segments"][i]["details"].size(); j += 2) {
                std::cout << "|\033[93m  departure: \033[97m" << stations["segments"][i]["details"][j]["departure"] << "\033[35m\n";
                std::cout << "|\033[93m  city:      \033[94m" << stations["segments"][i]["details"][j]["from"]["title"] << " - " <<  stations["segments"][i]["details"][j]["to"]["title"] << "\033[35m\n";
                std::cout << "|\033[93m  transport: \033[91m" << stations["segments"][i]["details"][j]["thread"]["transport_type"] << "\033[35m\n";
                std::cout << "|\033[93m  arrival:   \033[97m" << stations["segments"][i]["details"][j]["arrival"] << "\033[35m\n";
                std::cout << "\033[35m--------------------------------------------\n";

            }
        }
    }
    
    std::cout << "\n\n";


    std::ifstream f2(path.cache_path / files.station_to_station_return);
    json stations2 = json::parse(f2);


    std::cout << "\033[0m" << "From:" << "\033[34m " << \
    stations2["search"]["from"]["title"] << "\033[0m " << "to " << "\033[34m" << \
    stations2["search"]["to"]["title"] << "\n";

    std::cout << "\033[36mTotal route: " << "\033[0m" << stations2["pagination"]["total"] << "\033[0m\n";


    for (size_t i = 0; i < stations2["segments"].size(); ++i) {
        if (stations2["segments"][i]["has_transfers"] == true) {
            has_transfer = true;
        } else {
            has_transfer = false;
        }

        if (has_transfer == false) {

            std::cout << "\033[0m";

            std::cout << "\033[35m____________________________________________\n";
            if (i < 9) {
                std::cout << "|\033[31m                 way № " << i + 1 << "\033[35m                  |\n";
            } else {
                std::cout << "|\033[31m                 way № " << i + 1 << "\033[35m                 |\n";
            }
            std::cout << "|__________________________________________|\n";
        
            if (stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] == nullptr) {
                std::cout << "|\033[36m                price: " << stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m               |\n";
            } else if (stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] < 1000) {
                std::cout << "|\033[36m                price: " << stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m                |\n";
            } else if (stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] < 10000){
                std::cout << "|\033[36m                price: " << stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m               |\n";
            } else {
                std::cout << "|\033[36m                price: " << stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"] << "\033[35m              |\n";
            }
            std::cout << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";
        
            std::string transport2 = stations2["segments"][i]["from"]["transport_type"];
            if (transport2.size() == 3) {
                std::cout << "|\033[34m             transport: " << stations2["segments"][i]["from"]["transport_type"] << "\033[35m             |\n";
            } else if (transport2.size() == 5) {
                std::cout << "|\033[34m            transport: " << stations2["segments"][i]["from"]["transport_type"] << "\033[35m            |\n";
            } else if (transport2.size() == 8) {
                std::cout << "|\033[34m           transport: " << stations2["segments"][i]["from"]["transport_type"] << "\033[35m          |\n";
            } else if (transport2.size() == 10) {
                std::cout << "|\033[34m          transport: " << stations2["segments"][i]["from"]["transport_type"] << "\033[35m         |\n";
            }
            std::cout << "‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";
        
        
            std::cout << "|\033[33m  departure: " << stations2["segments"][i]["departure"] << "\033[35m  |    ";
            std::cout << "\033[0mFrom:\033[31m " << stations2["segments"][i]["from"]["title"] << "\033[0m\n";
            std::cout << "\033[35m‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";
        
        
            std::cout << "|\033[32m   arrival: " << stations2["segments"][i]["arrival"] << "\033[35m   |    ";
            std::cout << "\033[0mTo: \033[36m" << stations2["segments"][i]["to"]["title"] << "\n";
            std::cout << "\033[35m‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n";

            std::cout << "\n";
        } else if (has_transfer == true) {

            if (stations2["segments"][i]["transfers"].size() == 1) {
                std::cout << "\n\n";

                std::cout << "\033[35m____________________________________________\n";
                if (i < 9) {
                    std::cout << "|\033[31m          way № " << i + 1 << "\033[93m   (with transfer)               |\n";
                } else {
                    std::cout << "|\033[31m         way № " << i + 1 << "\033[93m   (with transfer)       \033[35m|\n";
                }
                std::cout << "|__________________________________________|\n";


                std::cout << "|\033[93m  departure: \033[97m" << stations2["segments"][i]["details"][0]["departure"] << "\033[35m\n";
                std::cout << "|\033[93m  city:      \033[94m" << stations2["segments"][i]["details"][0]["from"]["title"] << " - " <<  stations2["segments"][i]["details"][0]["to"]["title"] << "\033[35m\n";
                std::cout << "|\033[93m  transport: \033[91m" << stations2["segments"][i]["details"][0]["thread"]["transport_type"] << "\033[35m\n";
                std::cout << "|\033[93m  arrival:   \033[97m" << stations2["segments"][i]["details"][0]["arrival"] << "\033[35m\n";
                std::cout << "\033[35m--------------------------------------------\n";


                std::cout << "|\033[93m  departure: \033[97m" << stations2["segments"][i]["details"][2]["departure"] << "\033[35m\n";
                std::cout << "|\033[93m  city:      \033[94m" << stations2["segments"][i]["details"][2]["from"]["title"] << " - " <<  stations2["segments"][i]["details"][2]["to"]["title"] << "\033[35m\n";
                std::cout << "|\033[93m  transport: \033[91m" << stations2["segments"][i]["details"][2]["thread"]["transport_type"] << "\033[35m\n";
                std::cout << "|\033[93m  arrival:   \033[97m" << stations2["segments"][i]["details"][2]["arrival"] << "\033[35m\n";
                std::cout << "\033[35m--------------------------------------------\n";
            } 
        }
    }
}

int run(int argc, char **argv) {
    
    Arguments args;
    Cache cache;
    Path path;
    NamesCache files;
    ArgParser(argc, argv, args);

    cache.CacheAllStation(args);
    cache.CacheStationToStation(args);
    
    if (!args.gui) {
        std::ifstream f(path.cache_path / files.station_to_station);
        json stations = json::parse(f);

        PrintWays(path, files);

        return 0;
    } else {
       return wxEntry(argc, argv);
    }
}
