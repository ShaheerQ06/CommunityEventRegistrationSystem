/**
*EventManager.cpp:
*Implementation file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/


#include "EventManager.h"
#include <vector>
#include <iostream>
#include <string>
#include "Event.h"


//comments
//*1 transferred the code block (initializing variables) dylan made in this constructor, into the Event::Event(){} constructor - shaheer
//*2 removed the parameterized constructor that shaheer made - shaheer
//*3 my version of name based searching - shaheer
//*4 couldn't get this code to work with the new format - shaheer
//*5 made new getter functions for EventManager using Event class getters as they contain all of the private variable we need to 'get' - shaheer


using namespace std;


EventManager::EventManager() {} //Constructor for the class; initializes (Dylan)
//*1
//*2


void EventManager::CreateEvent(Organization& Org){ //asks user info for an event, sends all data into a temporary object, adds that object to a private vector in EventManager
   int user_input = 0;
   do {
       string name, type, status, loc, date, startTime;
       int price, capacity, E_number;
       cin.ignore();
       cout<<"Enter the Name of the event: "<<endl;
       getline(cin, name, '\n'); //Getline will include whitespace in the answer
       cout<<"Enter the type of the event: "<<endl;
       getline(cin, type, '\n');
       cout<<"Enter the status of the event: "<<endl;
       getline(cin, status, '\n');
       cout<<"Enter the location of the event: "<<endl;
       getline(cin, loc, '\n');
       cout<<"Enter the date of the event (MM/DD/YYYY): "<<endl;
       getline(cin, date, '\n');
       cout<<"Enter the start time of the event (e.g. 6:30 PM): "<<endl;
       getline(cin, startTime, '\n');
       cout<<"Enter the price of the event: "<<endl;
       cin>>price;
       cout<<"Enter the capacity of the event: "<<endl;
       cin>>capacity;
       cout<<"Enter the EIN of the event: "<<endl;
       cin>> E_number;
       Event New_Event(name, type, status, loc, date, startTime, price, capacity, E_number);
       EventBook.push_back(New_Event);
       int orgChoice = 0;
       do {
           cout << "Which organization is this event for?" << endl;
           Org.ListOrgs();
           cout << "Enter number: ";
           cin >> orgChoice;
       } while (orgChoice < 1 || orgChoice > Org.GetOrgCount());
       Org.AddEventToOrg(orgChoice - 1, E_number);
       cout << "Event added to organization." << endl;

       do {
           cout<<"Do you wish to continue?\n"
            "1.Yes\n"
            "2.No "<<endl;
           cin>>user_input;
       } while(user_input != 1 && user_input != 2);
   } while (user_input != 2);
}


void EventManager::DisplayEvent(int searchType) {
   //Dylan
   if (EventBook.empty()) {
       cout << "No events to display." << endl;
       return;
   }
   //*3
   string searcher;
   if (searchType == 1) {
       cout<<"Search: "<<endl;
       getline(cin>>ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerName(i)) {
               found = true;
               cout << "Name: " <<GetEventManagerName(i) << endl;
               cout << "Type: "<<GetEventManagerType(i) << endl;
               cout << "Status: "<<GetEventManagerStatus(i) << endl;
               cout << "Location: "<<GetEventManagerLocation(i) << endl;
               cout << "Date: "<<GetEventManagerDate(i) << endl;
               cout << "Start Time: "<<GetEventManagerStartTime(i) << endl;
               cout << "Price: "<<GetEventManagerPrice(i) << endl;
               cout << "Capacity: "<<GetEventManagerCapacity(i) << endl;
               cout << "EIN: "<<GetEventManagerEIN(i) << endl;
               return;
           }
       }
       if (found == false) {
           cout<<"Event not found."<<endl;
       }
   }
   if (searchType == 2) {
       cout<<"Search: "<<endl;
       getline(cin>>ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerType(i)) {
               found = true;
               cout << "Name: " <<GetEventManagerName(i) << endl;
               cout << "Type: "<<GetEventManagerType(i) << endl;
               cout << "Status: "<<GetEventManagerStatus(i) << endl;
               cout << "Location: "<<GetEventManagerLocation(i) << endl;
               cout << "Date: "<<GetEventManagerDate(i) << endl;
               cout << "Start Time: "<<GetEventManagerStartTime(i) << endl;
               cout << "Price: "<<GetEventManagerPrice(i) << endl;
               cout << "Capacity: "<<GetEventManagerCapacity(i) << endl;
               cout << "EIN: "<<GetEventManagerEIN(i) << endl;
               return;
           }
       }
       if (found == false) {
           cout<<"Event not found."<<endl;
       }
   }
   if (searchType == 3) {
       cout<<"Search: "<<endl;
       getline(cin>>ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerDate(i)) {
               found = true;
               cout << "Name: " <<GetEventManagerName(i) << endl;
               cout << "Type: "<<GetEventManagerType(i) << endl;
               cout << "Status: "<<GetEventManagerStatus(i) << endl;
               cout << "Location: "<<GetEventManagerLocation(i) << endl;
               cout << "Date: "<<GetEventManagerDate(i) << endl;
               cout << "Start Time: "<<GetEventManagerStartTime(i) << endl;
               cout << "Price: "<<GetEventManagerPrice(i) << endl;
               cout << "Capacity: "<<GetEventManagerCapacity(i) << endl;
               cout << "EIN: "<<GetEventManagerEIN(i) << endl;
               return;
           }
       }
       if (found == false) {
           cout<<"Event not found."<<endl;
       }
   }
   if (searchType == 4) {
       cout<<"Search: "<<endl;
       getline(cin>>ws, searcher);
       bool found = false;
       for (size_t i = 0; i < EventBook.size(); i++) {
           if (searcher == GetEventManagerLocation(i)) {
               found = true;
               cout << "Name: " <<GetEventManagerName(i) << endl;
               cout << "Type: "<<GetEventManagerType(i) << endl;
               cout << "Status: "<<GetEventManagerStatus(i) << endl;
               cout << "Location: "<<GetEventManagerLocation(i) << endl;
               cout << "Date: "<<GetEventManagerDate(i) << endl;
               cout << "Start Time: "<<GetEventManagerStartTime(i) << endl;
               cout << "Price: "<<GetEventManagerPrice(i) << endl;
               cout << "Capacity: "<<GetEventManagerCapacity(i) << endl;
               cout << "EIN: "<<GetEventManagerEIN(i) << endl;
               return;
           }
       }
       if (found == false) {
           cout<<"Event not found."<<endl;
       }
   }
}
//*5
string EventManager::GetEventManagerName(int i) {
   string a = EventBook[i].GetEventName();
   return a;
}
string EventManager::GetEventManagerType(int i) {
   string a = EventBook[i].GetEventType();
   return a;
}
string EventManager::GetEventManagerStatus(int i) {
   string a = EventBook[i].GetEventStatus();
   return a;
}
string EventManager::GetEventManagerDate(int i) {
   string a = EventBook[i].GetEventDate();
   return a;
}
string EventManager::GetEventManagerLocation(int i) {
   string a = EventBook[i].GetEventLocation();
   return a;
}
int EventManager::GetEventManagerPrice(int i) {
   int a = EventBook[i].GetEventPrice();
   return a;
}
int EventManager::GetEventManagerCapacity(int i) {
   int a = EventBook[i].GetEventCapacity();
   return a;
}
int EventManager::GetEventManagerEIN(int i) {
   int a = EventBook[i].GetEventNumber();
   return a;
}
string EventManager::GetEventManagerStartTime(int i) {
    string a = EventBook[i].GetEventStartTime();
    return a;
}
/*4     cout << EventBook[i].eventType << endl;
       cout << EventBook[i].eventStatus << endl;
       cout << EventBook[i].eventDate << endl;
       cout << EventBook[i].location << endl;
       cout << EventBook[i].standardPrice << endl;
       cout << EventBook[i].Eventcapacity << endl;
       cout << EventBook[i].Eventnumber << endl;


       for (const EventManager& e : EventBook) {
       cout << "Event #" << e.Eventnumber << endl;
       cout << "  Name:     " << e.eventName << endl;
       cout << "  Type:     " << e.eventType << endl;
       cout << "  Status:   " << e.eventStatus << endl;
       cout << "  Location: " << e.location << endl;
       cout << "  Date:     " << e.eventDate << endl;
       cout << "  Price:    " << e.standardPrice << endl;
       cout << "  Capacity: " << e.Eventcapacity << endl;
*/
void EventManager::UpdateEvent() { //Dylan
    if (EventBook.empty()) {
        cout << "No events to update." << endl;
        return;
    }

    int ein;
    cout << "Enter the EIN of the event to update: " << endl;
    cin >> ein;

    // find the event
    int index = -1;
    for (size_t i = 0; i < EventBook.size(); i++) {
        if (EventBook[i].GetEventNumber() == ein) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        cout << "No event with number " << ein << " found" << endl;
        return;
    }

    Event& e = EventBook[index];   // reference, so changes are saved in the vector
    int choice = 0;
    do {
        cout << "\nWhat would you like to update?\n"
                "1. Name\n"
                "2. Type\n"
                "3. Status\n"
                "4. Location\n"
                "5. Date (MM/DD/YYYY)\n"
                "6. Start Time\n"
                "7. Price\n"
                "8. Capacity\n"
                "9. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        string text;
        int number;
        if (choice >= 1 && choice <= 6) {
            cout << "Enter the new value: " << endl;
            getline(cin >> ws, text);
            if (choice == 1) e.SetEventName(text);
            else if (choice == 2) e.SetEventType(text);
            else if (choice == 3) e.SetEventStatus(text);
            else if (choice == 4) e.SetEventLocation(text);
            else if (choice == 5) e.SetEventDate(text);
            else if (choice == 6) e.SetEventStartTime(text);
            cout << "Updated." << endl;
        }
        else if (choice == 7 || choice == 8) {
            cout << "Enter the new value: " << endl;
            cin >> number;
            if (choice == 7) e.SetEventPrice(number);
            else e.SetEventCapacity(number);
            cout << "Updated." << endl;
        }
        else if (choice != 9) {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 9);
}
void EventManager::DeleteEvent() { //Dylan (Shaheer removed int number)
    if (EventBook.empty()) {
        cout << "No events to delete." << endl;
        return;
    }
    int EIN;
    cout << "Enter the number of the event to remove: " << endl;
    cin >> EIN;
   for (auto i = EventBook.begin(); i != EventBook.end(); ++i) {
       if (i->GetEventNumber() == EIN) {
           EventBook.erase(i);
           cout << "Event " << EIN << " deleted" << endl;
           return;
       }
   }

   cout << "No event with number " << EIN << " found" << endl;
}

