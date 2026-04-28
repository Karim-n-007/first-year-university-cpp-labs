#include "GUI.h"
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/listbox.h>
#include <wx/textctrl.h>
#include <wx/combobox.h>
#include <wx/button.h>
#include <wx/panel.h>
#include <wx/scrolwin.h>

#include <chrono>
#include <iomanip>
#include <sstream>
#include <ctime>

void PrintWaysToGUI(Path& path, NamesCache& files, wxTextCtrl* outputCtrl) {
    using json = nlohmann::json;

    
    std::ifstream f(path.cache_path / files.station_to_station);

    json stations = json::parse(f);
    outputCtrl->Clear();

    
    {
        std::string fromTitle = stations["search"]["from"]["title"];
        std::string toTitle   = stations["search"]["to"]["title"];
        outputCtrl->AppendText("From: " + fromTitle + " to " + toTitle + "\n");
    }

    
    {
        int total = stations["pagination"]["total"];
        outputCtrl->AppendText("Total route: " + std::to_string(total) + "\n\n");
    }

    bool has_transfer = false;
    for (size_t i = 0; i < stations["segments"].size(); ++i) {
        if (stations["segments"][i]["has_transfers"] == true) {
            has_transfer = true;
        } else {
            has_transfer = false;
        }

        if (!has_transfer) {
            
            outputCtrl->AppendText("__________________________\n");
            if (i < 9) {
                outputCtrl->AppendText("|                 way № " + std::to_string(i + 1) + "                 |\n");
            } else {
                outputCtrl->AppendText("|                 way № " + std::to_string(i + 1) + "                |\n");
            }
            outputCtrl->AppendText("|_________________________|\n");

            
            auto priceWhole = stations["segments"][i]["tickets_info"]["places"][0]["price"]["whole"];
            if (priceWhole.is_null()) {
                outputCtrl->AppendText("|                price: null                 |\n");
            } else {
                int priceVal = priceWhole.get<int>();
                
                if (priceVal < 1000) {
                    outputCtrl->AppendText("|                price: " + std::to_string(priceVal) + "                |\n");
                } else if (priceVal < 10000) {
                    outputCtrl->AppendText("|                price: " + std::to_string(priceVal) + "              |\n");
                } else {
                    outputCtrl->AppendText("|                price: " + std::to_string(priceVal) + "             |\n");
                }
            }
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n");

            
            std::string transport = stations["segments"][i]["from"]["transport_type"];
            
            if (transport.size() == 3) {
                outputCtrl->AppendText("|             transport: " + transport + "            |\n");
            } else if (transport.size() == 5) {
                outputCtrl->AppendText("|            transport: " + transport + "            |\n");
            } else if (transport.size() == 8) {
                outputCtrl->AppendText("|           transport: " + transport + "          |\n");
            } else if (transport.size() == 10) {
                outputCtrl->AppendText("|          transport: " + transport + "         |\n");
            }
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n");

            
            std::string departure = stations["segments"][i]["departure"];
            std::string fromTitle = stations["segments"][i]["from"]["title"];
            outputCtrl->AppendText("|  departure: " + departure + "  |    From: " + fromTitle + "\n");
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n");

            
            std::string arrival = stations["segments"][i]["arrival"];
            std::string toTitle = stations["segments"][i]["to"]["title"];
            outputCtrl->AppendText("|   arrival: " + arrival + "   |    To: " + toTitle + "\n");
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n\n");

        } else {
            
            outputCtrl->AppendText("\n\n___________________________________\n");
            if (i < 9) {
                outputCtrl->AppendText("|          way № " + std::to_string(i + 1) + "   (with transfer)               |\n");
            } else {
                outputCtrl->AppendText("|         way № " + std::to_string(i + 1) + "   (with transfer)              |\n");
            }
            outputCtrl->AppendText("|__________________________________|\n");

            for (int j = 0; j < stations["segments"][i]["details"].size(); j += 2) {
                std::string departure = stations["segments"][i]["details"][j]["departure"];
                std::string cityFrom  = stations["segments"][i]["details"][j]["from"]["title"];
                std::string cityTo    = stations["segments"][i]["details"][j]["to"]["title"];
                std::string transport = stations["segments"][i]["details"][j]["thread"]["transport_type"];
                std::string arrival   = stations["segments"][i]["details"][j]["arrival"];

                outputCtrl->AppendText("|  departure: " + departure + "\n");
                outputCtrl->AppendText("|  city:      " + cityFrom + " - " + cityTo + "\n");
                outputCtrl->AppendText("|  transport: " + transport + "\n");
                outputCtrl->AppendText("|  arrival:   " + arrival + "\n");
                outputCtrl->AppendText("--------------------------------------------\n");
            }
        }
    }
    outputCtrl->AppendText("\n\n");

    
    std::ifstream f2(path.cache_path / files.station_to_station_return);
    json stations2 = json::parse(f2);

    {
        std::string fromTitle = stations2["search"]["from"]["title"];
        std::string toTitle   = stations2["search"]["to"]["title"];
        outputCtrl->AppendText("From: " + fromTitle + " to " + toTitle + "\n");
    }

    {
        int total2 = stations2["pagination"]["total"];
        outputCtrl->AppendText("Total route: " + std::to_string(total2) + "\n\n");
    }

    for (size_t i = 0; i < stations2["segments"].size(); ++i) {
        if (stations2["segments"][i]["has_transfers"] == true) {
            has_transfer = true;
        } else {
            has_transfer = false;
        }

        if (!has_transfer) {
            outputCtrl->AppendText("__________________________\n");
            if (i < 9) {
                outputCtrl->AppendText("|                 way № " + std::to_string(i + 1) + "                 |\n");
            } else {
                outputCtrl->AppendText("|                 way № " + std::to_string(i + 1) + "               |\n");
            }
            outputCtrl->AppendText("|_________________________|\n");

            
            auto priceWhole2 = stations2["segments"][i]["tickets_info"]["places"][0]["price"]["whole"];
            if (priceWhole2.is_null()) {
                outputCtrl->AppendText("|                price: null                 |\n");
            } else {
                int priceVal2 = priceWhole2.get<int>();
                if (priceVal2 < 1000) {
                    outputCtrl->AppendText("|                price: " + std::to_string(priceVal2) + "                |\n");
                } else if (priceVal2 < 10000) {
                    outputCtrl->AppendText("|                price: " + std::to_string(priceVal2) + "              |\n");
                } else {
                    outputCtrl->AppendText("|                price: " + std::to_string(priceVal2) + "              |\n");
                }
            }
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n");

            std::string transport2 = stations2["segments"][i]["from"]["transport_type"];
            if (transport2.size() == 3) {
                outputCtrl->AppendText("|             transport: " + transport2 + "            |\n");
            } else if (transport2.size() == 5) {
                outputCtrl->AppendText("|            transport: " + transport2 + "           |\n");
            } else if (transport2.size() == 8) {
                outputCtrl->AppendText("|           transport: " + transport2 + "         |\n");
            } else if (transport2.size() == 10) {
                outputCtrl->AppendText("|          transport: " + transport2 + "        |\n");
            }
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n");

            std::string departure2 = stations2["segments"][i]["departure"];
            std::string fromTitle2 = stations2["segments"][i]["from"]["title"];
            outputCtrl->AppendText("|  departure: " + departure2 + "  |    From: " + fromTitle2 + "\n");
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n");

            std::string arrival2 = stations2["segments"][i]["arrival"];
            std::string toTitle2 = stations2["segments"][i]["to"]["title"];
            outputCtrl->AppendText("|   arrival: " + arrival2 + "   |    To: " + toTitle2 + "\n");
            outputCtrl->AppendText("‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾\n\n");
        } else {
            
            if (stations2["segments"][i]["transfers"].size() == 1) {
                outputCtrl->AppendText("\n\n___________________________________\n");
                if (i < 9) {
                    outputCtrl->AppendText("|          way № " + std::to_string(i + 1) + "   (with transfer)              |\n");
                } else {
                    outputCtrl->AppendText("|         way № " + std::to_string(i + 1) + "   (with transfer)              |\n");
                }
                outputCtrl->AppendText("|__________________________________|\n");

                
                std::string departureA = stations2["segments"][i]["details"][0]["departure"];
                std::string cityFromA  = stations2["segments"][i]["details"][0]["from"]["title"];
                std::string cityToA    = stations2["segments"][i]["details"][0]["to"]["title"];
                std::string transportA = stations2["segments"][i]["details"][0]["thread"]["transport_type"];
                std::string arrivalA   = stations2["segments"][i]["details"][0]["arrival"];

                outputCtrl->AppendText("|  departure: " + departureA + "\n");
                outputCtrl->AppendText("|  city:      " + cityFromA + " - " + cityToA + "\n");
                outputCtrl->AppendText("|  transport: " + transportA + "\n");
                outputCtrl->AppendText("|  arrival:   " + arrivalA + "\n");
                outputCtrl->AppendText("--------------------------------------------\n");

                std::string departureB = stations2["segments"][i]["details"][2]["departure"];
                std::string cityFromB  = stations2["segments"][i]["details"][2]["from"]["title"];
                std::string cityToB    = stations2["segments"][i]["details"][2]["to"]["title"];
                std::string transportB = stations2["segments"][i]["details"][2]["thread"]["transport_type"];
                std::string arrivalB   = stations2["segments"][i]["details"][2]["arrival"];

                outputCtrl->AppendText("|  departure: " + departureB + "\n");
                outputCtrl->AppendText("|  city:      " + cityFromB + " - " + cityToB + "\n");
                outputCtrl->AppendText("|  transport: " + transportB + "\n");
                outputCtrl->AppendText("|  arrival:   " + arrivalB + "\n");
                outputCtrl->AppendText("--------------------------------------------\n");
            }
        }
    }
}









RouteFinderFrame::RouteFinderFrame(const wxString& title)
    : wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxSize(1024, 720))
{
    SetBackgroundColour(wxColour("#111518"));

    
    wxBoxSizer* mainSizer = new wxBoxSizer(wxHORIZONTAL);

    
    
    
    wxPanel* leftPanel = new wxPanel(this, wxID_ANY);
    leftPanel->SetBackgroundColour(wxColour("#111518"));

    wxBoxSizer* leftSizer = new wxBoxSizer(wxVERTICAL);

    
    m_mainHeading = new wxStaticText(leftPanel, wxID_ANY, 
        "Маршруты между городами");
    m_mainHeading->SetForegroundColour(*wxWHITE);
    
    wxFont bigFont(20, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
    m_mainHeading->SetFont(bigFont);

    leftSizer->Add(m_mainHeading, 0, wxLEFT | wxTOP, 20);


    m_whereHeading = new wxStaticText(leftPanel, wxID_ANY, "Отправление: ");
    m_whereHeading->SetForegroundColour(*wxWHITE);
    wxFont subFont(14, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
    m_whereHeading->SetFont(subFont);

    leftSizer->Add(m_whereHeading, 0, wxLEFT | wxTOP, 20);

    
    
    
    m_fromCtrl = new wxTextCtrl(leftPanel, wxID_ANY, "", wxDefaultPosition, wxSize(-1, 35));
    m_fromCtrl->SetBackgroundColour(wxColour("#1b2227"));
    m_fromCtrl->SetForegroundColour(*wxWHITE);
    leftSizer->Add(m_fromCtrl, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 20);

    
    m_fromList = new wxListBox(leftPanel, wxID_ANY, wxDefaultPosition, wxSize(-1, 100));
    m_fromList->SetBackgroundColour(wxColour("#1b2227"));
    m_fromList->SetForegroundColour(*wxWHITE);
    leftSizer->Add(m_fromList, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);

    
    m_toCtrl = new wxTextCtrl(leftPanel, wxID_ANY, "", wxDefaultPosition, wxSize(-1, 35));
    m_toCtrl->SetBackgroundColour(wxColour("#1b2227"));
    m_toCtrl->SetForegroundColour(*wxWHITE);
    leftSizer->Add(m_toCtrl, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 20);

    
    m_toList = new wxListBox(leftPanel, wxID_ANY, wxDefaultPosition, wxSize(-1, 100));
    m_toList->SetBackgroundColour(wxColour("#1b2227"));
    m_toList->SetForegroundColour(*wxWHITE);
    leftSizer->Add(m_toList, 0, wxEXPAND | wxLEFT | wxRIGHT, 20);

    
    m_whenHeading = new wxStaticText(leftPanel, wxID_ANY, "Дата отправления");
    m_whenHeading->SetForegroundColour(*wxWHITE);
    m_whenHeading->SetFont(subFont);

    leftSizer->Add(m_whenHeading, 0, wxLEFT | wxTOP, 20);

    
    m_dateCombo = new wxComboBox(leftPanel, wxID_ANY, "Поиск", wxDefaultPosition, wxSize(-1, 35),
                                 0, nullptr, wxCB_READONLY);
    m_dateCombo->SetBackgroundColour(wxColour("#1b2227"));
    m_dateCombo->SetForegroundColour(*wxWHITE);
    leftSizer->Add(m_dateCombo, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 20);

    
    m_selectDateBtn = new wxButton(leftPanel, wxID_ANY, "Поиск", wxDefaultPosition, wxSize(120, 35));
    m_selectDateBtn->SetBackgroundColour(wxColour("#2094f3"));
    m_selectDateBtn->SetForegroundColour(*wxWHITE);
    leftSizer->Add(m_selectDateBtn, 0, wxALIGN_RIGHT | wxRIGHT | wxTOP, 20);

    leftPanel->SetSizer(leftSizer);

    
    
    
    m_scrollPanel = new wxScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxSize(400, -1),
                                         wxVSCROLL | wxHSCROLL);
    m_scrollPanel->SetBackgroundColour(wxColour("#111518"));
    m_scrollPanel->SetScrollRate(5, 5);

    
    wxBoxSizer* scrollSizer = new wxBoxSizer(wxVERTICAL);

    m_routeInfo = new wxTextCtrl(m_scrollPanel, wxID_ANY, 
                                 "",
                                 wxDefaultPosition, wxSize(400, -1),
                                 wxTE_MULTILINE | wxTE_READONLY);
    m_routeInfo->SetBackgroundColour(wxColour("#1b2227"));
    m_routeInfo->SetForegroundColour(*wxWHITE);

    scrollSizer->Add(m_routeInfo, 1, wxEXPAND | wxALL, 10);
    m_scrollPanel->SetSizer(scrollSizer);

    
    mainSizer->Add(leftPanel, 0, wxEXPAND | wxALL, 0);
    mainSizer->Add(m_scrollPanel, 1, wxEXPAND | wxALL, 0);

    
    SetSizer(mainSizer);

    
    
    
    m_fromCtrl->Bind(wxEVT_TEXT, &RouteFinderFrame::OnFromText, this);
    m_toCtrl->Bind(wxEVT_TEXT, &RouteFinderFrame::OnToText, this);
    m_fromList->Bind(wxEVT_LISTBOX, &RouteFinderFrame::OnFromListBox, this);
    m_toList->Bind(wxEVT_LISTBOX, &RouteFinderFrame::OnToListBox, this);
    m_selectDateBtn->Bind(wxEVT_BUTTON, &RouteFinderFrame::OnSelectDate, this);

    
    
    
    LoadAllCities();
    LoadDateList();
}



void RouteFinderFrame::LoadAllCities()
{   
    std::ifstream file("/Users/karim/Desktop/Copy_labwork/labwork6-Karim-n-007/cache /CacheAllData.json");
    if(!file.is_open()) {
        
        return;
    }
    json js = json::parse(file);
    for (int i = 0; i < js["countries"].size(); ++i) {
        for (int j = 0; j < js["countries"][i]["regions"].size(); ++j) {
            for (int k = 0; k < js["countries"][i]["regions"][j]["settlements"].size(); ++k) {

                std::string city = js["countries"][i]["regions"][j]["settlements"][k]["title"];

                CityInfo ci;
                ci.city = city;
    
                m_allCities.push_back(ci);
    
            } 
        }
    }
}

std::string GetDate(int DayAfterCurrent) {
    using namespace std::chrono;

    system_clock::time_point now = system_clock::now();
    system_clock::time_point dayPoint = now + hours(24) * DayAfterCurrent;

    std::time_t rawTime = system_clock::to_time_t(dayPoint);
    std::tm* timeInfo = std::localtime(&rawTime);

    std::ostringstream oss;
    oss << std::put_time(timeInfo, "%Y-%m-%d");

    return oss.str();
}

void RouteFinderFrame::LoadDateList()
{
    m_dateList.clear();
    m_dateCombo->Clear();

    for (int i = -7; i <= 365; ++i) {
        m_dateList.push_back(GetDate(i));
    }

    for (const auto& dt : m_dateList) {
        m_dateCombo->Append(dt);
    }
}



bool RouteFinderFrame::StartsWith(const std::string& str, const std::string& prefix)
{
    if(prefix.size() > str.size()) return false;
    return std::equal(prefix.begin(), prefix.end(), str.begin());
}


void RouteFinderFrame::OnFromText(wxCommandEvent& event)
{
    wxString val = m_fromCtrl->GetValue();
    std::string prefix = val.ToStdString();
    m_fromList->Clear();

    if(prefix.empty()) return;
    
    for(const auto& ci : m_allCities) {
        if(StartsWith(ci.city, prefix)) {
            m_fromList->Append(ci.city);
        }
    }
}


void RouteFinderFrame::OnToText(wxCommandEvent& event)
{
    wxString val = m_toCtrl->GetValue();
    std::string prefix = val.ToStdString();
    m_toList->Clear();

    if (prefix.empty()) return;

    
    for(const auto& ci : m_allCities) {
        if(StartsWith(ci.city, prefix)) {
            m_toList->Append(ci.city);
        }
    }
}


void RouteFinderFrame::OnFromListBox(wxCommandEvent& event)
{
    wxString selection = m_fromList->GetStringSelection();
    
    m_fromCtrl->SetValue(selection.BeforeFirst('(').Trim(true).Trim(false));
    
    m_fromList->Clear();
}


void RouteFinderFrame::OnToListBox(wxCommandEvent& event)
{
    wxString selection = m_toList->GetStringSelection();
    
    m_toCtrl->SetValue(selection.BeforeFirst('(').Trim(true).Trim(false));
    
    m_toList->Clear();
}


void RouteFinderFrame::OnSelectDate(wxCommandEvent& event)
{
    wxString fromCity = m_fromCtrl->GetValue();
    wxString toCity   = m_toCtrl->GetValue();
    wxString selDate  = m_dateCombo->GetValue();

    std::string from_city_str = fromCity.ToStdString();
    std::string to_city_str = toCity.ToStdString();
    std::string sel_date_str = selDate.ToStdString();

    Arguments args;
    args.date = sel_date_str;
    args.gui = true;

    if(fromCity.IsEmpty() || toCity.IsEmpty() || selDate.IsEmpty()) {
        m_routeInfo->SetValue("Пожалуйста, перед поиском выберите место отправления, прибытия, и дату поездки");
        return;
    }
    std::ifstream file("/Users/karim/Desktop/Copy_labwork/labwork6-Karim-n-007/cache /CacheAllData.json");
    json js = json::parse(file);
    bool flag_from = false;
    bool flag_to = false;
    for (int i = 0; i < js["countries"].size(); ++i) {
        for (int j = 0; j < js["countries"][i]["regions"].size(); ++j) {
            for (int k = 0; k < js["countries"][i]["regions"][j]["settlements"].size(); ++k) {
                if (js["countries"][i]["regions"][j]["settlements"][k]["title"] == from_city_str) {
                    std::string city = js["countries"][i]["regions"][j]["settlements"][k]["codes"]["yandex_code"]; 
                    args.from = city;
                    flag_from = true;
                } else if (js["countries"][i]["regions"][j]["settlements"][k]["title"] == to_city_str) {
                    std::string city = js["countries"][i]["regions"][j]["settlements"][k]["codes"]["yandex_code"];
                    args.to = city;
                    flag_to = true;
                } 
            }
            if (flag_from == true && flag_to == true) break;
        }
        if (flag_from == true && flag_to == true) break;
    }


    Cache cache;
    cache.CacheStationToStation(args);
    
    
    
    
    Path path;
    NamesCache files;
    PrintWaysToGUI(path, files, m_routeInfo);
}




bool RouteFinderApp::OnInit()
{
    RouteFinderFrame* frame = new RouteFinderFrame("Route");
    frame->Show(true);
    return true;
}



wxIMPLEMENT_APP_NO_MAIN(RouteFinderApp);

