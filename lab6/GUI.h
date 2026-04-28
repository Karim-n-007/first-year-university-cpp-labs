#ifndef GUI_H
#define GUI_H

#include "Labwork.h"

#include <wx/wx.h>



struct CityInfo {
    std::string city;
    std::string code;
};


class RouteFinderFrame : public wxFrame
{
public:
    RouteFinderFrame(const wxString& title);

private:
    
    wxStaticText* m_mainHeading;     
    wxStaticText* m_whereHeading;    
    wxStaticText* m_whenHeading;     
    
    
    wxTextCtrl*   m_fromCtrl;
    wxListBox*    m_fromList;        
    
    
    wxTextCtrl*   m_toCtrl;
    wxListBox*    m_toList;          
    
    
    wxComboBox*   m_dateCombo;
    wxButton*     m_selectDateBtn;
    
    
    wxScrolledWindow* m_scrollPanel; 
    wxTextCtrl*       m_routeInfo;   
    
    
    std::vector<CityInfo> m_allCities; 
    std::vector<wxString> m_dateList;  

    
    void LoadAllCities();
    void LoadDateList();
    
    
    void OnFromText(wxCommandEvent& event);
    void OnToText(wxCommandEvent& event);
    void OnFromListBox(wxCommandEvent& event);
    void OnToListBox(wxCommandEvent& event);
    void OnSelectDate(wxCommandEvent& event);

    
    bool StartsWith(const std::string& str, const std::string& prefix);
};


class RouteFinderApp : public wxApp
{
public:
    virtual bool OnInit() override;
};

#endif 
