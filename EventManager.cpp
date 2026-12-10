/**
*EventManager.cpp:
*Implementation file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/


#include "EventManager.h"
#include "DataIO.h"
#include <vector>
#include <iostream>
#include <string>
#include <iomanip>
#include "Event.h"


//comments
//*1 transferred the code block (initializing variables) dylan made in this constructor, into the Event::Event(){} constructor - shaheer
//*2 removed the parameterized constructor that shaheer made - shaheer
//*3 my version of name based searching - shaheer
//*5 made new getter functions for EventManager using Event class getters as they contain all of the private variable we need to 'get' - shaheer

using namespace std;


/** Creates an empty event manager. */
EventManager::EventManager() {} //Constructor for the class; initializes (Dylan)
//*1
//*2


/** Creates events and assigns them to an organization. */
void EventManager::CreateEvent(Organization& Org){ //asks user info for an event, sends all data into a temporary object, adds that object to a private vector in EventManager
   int user_input = 0;
   do {
       string name, type, status, loc, date, startTime;
       int price, capacity, E_number;
       cout<<"Enter the Name of the event: "<<endl;
       getline(cin >> ws, name); //Getline will include whitespace in the answer
       cout<<"Enter the type of the event: "<<endl;
       getline(cin, type, '\n');
       cout<<"Enter the status of the event (Open/Closed): "<<endl;
       getline(cin, status);
        if (status == "open" || status == "Scheduled" || status == "scheduled") status = "Open";
        if (status == "closed") status = "Closed";
        if (status != "Open" && status != "Closed") { cout << "Use Open or Closed." << endl; return; }
       cout<<"Enter the location of the event: "<<endl;
       getline(cin, loc, '\n');
       cout<<"Enter the date of the event (MM/DD/YYYY): "<<endl;
       getline(cin, date, '\n');
       cout<<"Enter the start time of the event (e.g. 6:30 PM): "<<endl;
       getline(cin, startTime, '\n');
       cout<<"Enter the price of the event: "<<endl;
       if (!ReadInput(price)) return;
       cout<<"Enter the capacity of the event: "<<endl;
       if (!ReadInput(capacity)) return;
       cout<<"Enter the EIN of the event: "<<endl;
       if (!ReadInput(E_number)) return;
       if (price < 0 || capacity <= 0 || E_number <= 0) {
            cout << "Invalid price, capacity or EIN." << endl; return;
        }
        for (size_t i = 0; i < EventBook.size(); i++) {
            if (EventBook[i].GetEventNumber() == E_number) {
                cout << "EIN already exists." << endl; return;
            }
        }
        Event New_Event(name, type, status, loc, date, startTime, price, capacity, E_number);
       int orgChoice = 0;
       do {
           cout << "Which organization is this event for?" << endl;
           Org.ListOrgs();
           cout << "Enter number: ";
           if (!ReadInput(orgChoice)) return;
       } while (orgChoice < 1 || orgChoice > Org.GetOrgCount());
       EventBook.push_back(New_Event);
       Org.AddEventToOrg(orgChoice - 1, E_number);
       cout << "Event added to organization." << endl;

       do {
           cout<<"Do you wish to continue?\n"
            "1.Yes\n"
            "2.No "<<endl;
           if (!ReadInput(user_input)) return;
       } while(user_input != 1 && user_input != 2);
   } while (user_input != 2);
}


/** Searches events by the selected field.
 * @param searchType 1=name, 2=category, 3=date, 4=location.
 */
void EventManager::DisplayEvent(int searchType) {
    //Dylan
    if (EventBook.empty()) {
        cout << "No events to display." << endl;
        return;
    }
    //*3
    string searcher;
    if (searchType == 1) {
        cout << "Search: " << endl;
        getline(cin >> ws, searcher);
        bool found = false;
        for (size_t i = 0; i < EventBook.size(); i++) {
            if (searcher == GetEventManagerName(i)) {
                found = true;
                cout << "Name: " << GetEventManagerName(i) << endl;
                cout << "Type: " << GetEventManagerType(i) << endl;
                cout << "Status: " << GetEventManagerStatus(i) << endl;
                cout << "Location: " << GetEventManagerLocation(i) << endl;
                cout << "Date: " << GetEventManagerDate(i) << endl;
                cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
                cout << "Price: " << GetEventManagerPrice(i) << endl;
                cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
                cout << "EIN: " << GetEventManagerEIN(i) << endl;
                cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                     << "/" << GetEventManagerCapacity(i) << "):" << endl;
                EventBook[i].ListRegisteredAttendees();
                cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
                EventBook[i].ListWaitlist();
                cout << "Available spaces: ";
                if (GetEventManagerStatus(i) == "Cancelled") cout << 0 << endl;
                else cout << GetEventManagerCapacity(i) - EventBook[i].GetRegisteredCount() << endl;
                cout << endl;
            }
        }
        if (found == false) {
            cout << "Event not found." << endl;
        }
    }
    if (searchType == 2) {
        cout << "Search: " << endl;
        getline(cin >> ws, searcher);
        bool found = false;
        for (size_t i = 0; i < EventBook.size(); i++) {
            if (searcher == GetEventManagerType(i)) {
                found = true;
                cout << "Name: " << GetEventManagerName(i) << endl;
                cout << "Type: " << GetEventManagerType(i) << endl;
                cout << "Status: " << GetEventManagerStatus(i) << endl;
                cout << "Location: " << GetEventManagerLocation(i) << endl;
                cout << "Date: " << GetEventManagerDate(i) << endl;
                cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
                cout << "Price: " << GetEventManagerPrice(i) << endl;
                cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
                cout << "EIN: " << GetEventManagerEIN(i) << endl;
                cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                     << "/" << GetEventManagerCapacity(i) << "):" << endl;
                EventBook[i].ListRegisteredAttendees();
                cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
                EventBook[i].ListWaitlist();
                cout << "Available spaces: ";
                if (GetEventManagerStatus(i) == "Cancelled") cout << 0 << endl;
                else cout << GetEventManagerCapacity(i) - EventBook[i].GetRegisteredCount() << endl;
                cout << endl;
            }
        }
        if (found == false) {
            cout << "Event not found." << endl;
        }
    }
    if (searchType == 3) {
        cout << "Search: " << endl;
        getline(cin >> ws, searcher);
        bool found = false;
        for (size_t i = 0; i < EventBook.size(); i++) {
            if (searcher == GetEventManagerDate(i)) {
                found = true;
                cout << "Name: " << GetEventManagerName(i) << endl;
                cout << "Type: " << GetEventManagerType(i) << endl;
                cout << "Status: " << GetEventManagerStatus(i) << endl;
                cout << "Location: " << GetEventManagerLocation(i) << endl;
                cout << "Date: " << GetEventManagerDate(i) << endl;
                cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
                cout << "Price: " << GetEventManagerPrice(i) << endl;
                cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
                cout << "EIN: " << GetEventManagerEIN(i) << endl;
                cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                     << "/" << GetEventManagerCapacity(i) << "):" << endl;
                EventBook[i].ListRegisteredAttendees();
                cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
                EventBook[i].ListWaitlist();
                cout << "Available spaces: ";
                if (GetEventManagerStatus(i) == "Cancelled") cout << 0 << endl;
                else cout << GetEventManagerCapacity(i) - EventBook[i].GetRegisteredCount() << endl;
                cout << endl;
            }
        }
        if (found == false) {
            cout << "Event not found." << endl;
        }
    }
    if (searchType == 4) {
        cout << "Search: " << endl;
        getline(cin >> ws, searcher);
        bool found = false;
        for (size_t i = 0; i < EventBook.size(); i++) {
            if (searcher == GetEventManagerLocation(i)) {
                found = true;
                cout << "Name: " << GetEventManagerName(i) << endl;
                cout << "Type: " << GetEventManagerType(i) << endl;
                cout << "Status: " << GetEventManagerStatus(i) << endl;
                cout << "Location: " << GetEventManagerLocation(i) << endl;
                cout << "Date: " << GetEventManagerDate(i) << endl;
                cout << "Start Time: " << GetEventManagerStartTime(i) << endl;
                cout << "Price: " << GetEventManagerPrice(i) << endl;
                cout << "Capacity: " << GetEventManagerCapacity(i) << endl;
                cout << "EIN: " << GetEventManagerEIN(i) << endl;
                cout << "Attendees (" << EventBook[i].GetRegisteredCount()
                     << "/" << GetEventManagerCapacity(i) << "):" << endl;
                EventBook[i].ListRegisteredAttendees();
                cout << "Waitlist (" << EventBook[i].GetWaitlistCount() << "):" << endl;
                EventBook[i].ListWaitlist();
                cout << "Available spaces: ";
                if (GetEventManagerStatus(i) == "Cancelled") cout << 0 << endl;
                else cout << GetEventManagerCapacity(i) - EventBook[i].GetRegisteredCount() << endl;
                cout << endl;
            }
        }
        if (found == false) {
            cout << "Event not found." << endl;
        }
    }
}
//*5
/** Returns the requested event information. */
string EventManager::GetEventManagerName(int i) {
   string a = EventBook[i].GetEventName();
   return a;
}
/** Returns the requested event information. */
string EventManager::GetEventManagerType(int i) {
   string a = EventBook[i].GetEventType();
   return a;
}
/** Returns the requested event information. */
string EventManager::GetEventManagerStatus(int i) {
   string a = EventBook[i].GetEventStatus();
   return a;
}
/** Returns the requested event information. */
string EventManager::GetEventManagerDate(int i) {
   string a = EventBook[i].GetEventDate();
   return a;
}
/** Returns the requested event information. */
string EventManager::GetEventManagerLocation(int i) {
   string a = EventBook[i].GetEventLocation();
   return a;
}
/** Returns the requested event information. */
int EventManager::GetEventManagerPrice(int i) {
   int a = EventBook[i].GetEventPrice();
   return a;
}
/** Returns the requested event information. */
int EventManager::GetEventManagerCapacity(int i) {
   int a = EventBook[i].GetEventCapacity();
   return a;
}
/** Returns the requested event information. */
int EventManager::GetEventManagerEIN(int i) {
   int a = EventBook[i].GetEventNumber();
   return a;
}
/** Returns the requested event information. */
string EventManager::GetEventManagerStartTime(int i) {
    string a = EventBook[i].GetEventStartTime();
    return a;
}
/** Updates an existing event. */
void EventManager::UpdateEvent() { //Dylan
    if (EventBook.empty()) {
        cout << "No events to update." << endl;
        return;
    }

    int ein;
    cout << "Enter the EIN of the event to update: " << endl;
    if (!ReadInput(ein)) return;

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
    if (e.GetEventStatus() == "Cancelled") { cout << "Event is cancelled." << endl; return; }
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
        if (!ReadInput(choice)) return;

        string text;
        int number;
        if (choice >= 1 && choice <= 6) {
            cout << "Enter the new value: " << endl;
            getline(cin >> ws, text);
            if (choice == 1) e.SetEventName(text);
            else if (choice == 2) e.SetEventType(text);
            else if (choice == 3) {
                if (text != "Open" && text != "Closed") { cout << "Use Open or Closed." << endl; continue; }
                e.SetEventStatus(text);
                if (text == "Open" && !e.IsFull() && e.GetWaitlistCount() > 0) {
                    int days;
                    cout << "Days before event (-1 if started): "; if (!ReadInput(days)) return;
                    PromoteWaitlist(e, days);
                }
            }
            else if (choice == 4) e.SetEventLocation(text);
            else if (choice == 5) e.SetEventDate(text);
            else if (choice == 6) e.SetEventStartTime(text);
            cout << "Updated." << endl;
        }
        else if (choice == 7 || choice == 8) {
            cout << "Enter the new value: " << endl;
            if (!ReadInput(number)) return;
            if (choice == 7) {
                if (number < 0) { cout << "Invalid price." << endl; continue; }
                e.SetEventPrice(number);
            } else {
                if (number <= 0 || number < e.GetRegisteredCount()) { cout << "Invalid capacity." << endl; continue; }
                e.SetEventCapacity(number);
                if (!e.IsFull() && e.GetWaitlistCount() > 0 && e.GetEventStatus() == "Open") {
                    int days;
                    cout << "Days before event (-1 if started): "; if (!ReadInput(days)) return;
                    PromoteWaitlist(e, days);
                }
            }
            cout << "Updated." << endl;
        }
        else if (choice != 9) {
            cout << "Invalid choice." << endl;
        }
    } while (choice != 9);
}
/** Cancels an event and refunds its payments. */
void EventManager::DeleteEvent(Organization& Org) { //Dylan (Shaheer removed int number)
    if (EventBook.empty()) {
        cout << "No events to delete." << endl;
        return;
    }
    int EIN;
    cout << "Enter the number of the event to remove: " << endl;
    if (!ReadInput(EIN)) return;
   for (auto i = EventBook.begin(); i != EventBook.end(); ++i) {
       if (i->GetEventNumber() == EIN) {
           Ledger.RefundEvent(EIN);
           i->Cancel();
           Org.RemoveEventFromOrg(EIN);
           cout << "Event " << EIN << " cancelled" << endl;
           return;
       }
   }

   cout << "No event with number " << EIN << " found" << endl;
}
/** Registers an attendee or adds them to the waitlist. */
void EventManager::RegisterAttendee(const vector<Attendee>& attendeeList) {
    if (EventBook.empty()) {
        cout << "No events available for registration." << endl;
        return;
    }
    if (attendeeList.empty()) {
        cout << "No attendees exist. Create an attendee first." << endl;
        return;
    }

    // 1. Pick an attendee
    int attendeeChoice = 0;
    do {
        cout << "\nSelect an attendee to register:" << endl;
        for (size_t i = 0; i < attendeeList.size(); i++) {
            cout << (i + 1) << ". " << attendeeList[i].getName() << endl;
        }
        cout << "Enter number: ";
        if (!ReadInput(attendeeChoice)) return;
    } while (attendeeChoice < 1 || attendeeChoice > static_cast<int>(attendeeList.size()));

    const Attendee& selectedAttendee = attendeeList[attendeeChoice - 1];

    // 2. Pick an event by EIN
    int ein;
    cout << "Enter the EIN of the event to register for: ";
    if (!ReadInput(ein)) return;

    int index = -1;
    for (size_t i = 0; i < EventBook.size(); i++) {
        if (EventBook[i].GetEventNumber() == ein) {
            index = static_cast<int>(i);
            break;
        }
    }
    if (index == -1) {
        cout << "No event with EIN " << ein << " found." << endl;
        return;
    }

    Event& e = EventBook[index];

    if (e.GetEventStatus() != "Open" || !selectedAttendee.getIsActive()) {
        cout << "Registration is not available." << endl; return;
    }
    int daysBeforeEvent = 0;
    cout << "How many days before the event? (-1 if already started): ";
    if (!ReadInput(daysBeforeEvent)) return;
    if (!cin || daysBeforeEvent < 0) { cout << "Registration is not available." << endl; return; }

    PromoteWaitlist(e, daysBeforeEvent);

    // 3. Check if already registered
    if (e.IsAttendeeRegistered(selectedAttendee.getName())) {
        cout << selectedAttendee.getName() << " is already registered for " << e.GetEventName() << "." << endl;
        return;
    }

    // 4. If full, add to waitlist instead
    if (e.IsFull()) {
        if (e.IsAttendeeWaitlisted(selectedAttendee.getName())) {
            cout << selectedAttendee.getName() << " is already on the waitlist for " << e.GetEventName() << "." << endl;
            return;
        }
        if (!e.AddToWaitlist(selectedAttendee)) return;
        cout << e.GetEventName() << " is at full capacity." << endl;
        cout << selectedAttendee.getName() << " has been added to the waitlist (position #"
             << e.GetWaitlistCount() << ")." << endl;
        return;
    }

    // 5. Calculate discount and register

    int discountBps = selectedAttendee.getHighestDiscountBasisPoints(daysBeforeEvent);
    double discountPercent = discountBps / 100.0;
    double finalPrice = Ledger.CalculatePrice(e.GetEventPrice(), discountBps);

    if (!e.AddAttendee(selectedAttendee)) { cout << "Unable to register." << endl; return; }
    Ledger.RecordPayment(selectedAttendee.getName(), e.GetEventNumber(), finalPrice);

    cout << "\nRegistration confirmed!" << endl;
    cout << "Attendee: " << selectedAttendee.getName() << endl;
    cout << "Event:    " << e.GetEventName() << endl;
    cout << "Original price: $" << e.GetEventPrice() << endl;
    cout << fixed << setprecision(2);
    cout << "Discount: " << discountPercent << "%" << endl;
    cout << "Total:    $" << finalPrice << endl;
    cout << "Spots:    " << e.GetRegisteredCount() << "/" << e.GetEventCapacity() << endl;
}
/** Removes an attendee or cancels a booking. */
void EventManager::RemoveAttendee() {
    if (EventBook.empty()) {
        cout << "No events available." << endl;
        return;
    }

    // 1. Find the event by EIN
    int ein;
    cout << "Enter the EIN of the event: ";
    if (!ReadInput(ein)) return;

    int index = -1;
    for (size_t i = 0; i < EventBook.size(); i++) {
        if (EventBook[i].GetEventNumber() == ein) {
            index = static_cast<int>(i);
            break;
        }
    }
    if (index == -1) {
        cout << "No event with EIN " << ein << " found." << endl;
        return;
    }

    Event& e = EventBook[index];

    if (e.GetRegisteredCount() == 0 && e.GetWaitlistCount() == 0) {
        cout << "No attendees or waitlisted users for " << e.GetEventName() << "." << endl;
        return;
    }

    // 2. Choose which list to remove from
    int listChoice = 0;
    do {
        cout << "\nRemove from which list for " << e.GetEventName() << "?\n"
                "1. Registered attendees (" << e.GetRegisteredCount() << ")\n"
                "2. Waitlist (" << e.GetWaitlistCount() << ")\n"
                "3. Cancel\n"
                "Enter choice: ";
        if (!ReadInput(listChoice)) return;
    } while (listChoice < 1 || listChoice > 3);

    if (listChoice == 3) {
        return;
    }

    // 3. Pick and remove the attendee
    if (listChoice == 1) {
        if (e.GetRegisteredCount() == 0) {
            cout << "No registered attendees to remove." << endl;
            return;
        }

        int choice = 0;
        do {
            cout << "\nSelect a registered attendee to remove:" << endl;
            e.ListRegisteredAttendees();
            cout << "Enter number: ";
            if (!ReadInput(choice)) return;
        } while (choice < 1 || choice > e.GetRegisteredCount());

        int daysBefore;
        cout << "How many days before the event is this cancellation? (-1 if started): ";
        if (!ReadInput(daysBefore)) return;

        string removedName, promotedName;
        if (e.RemoveRegisteredAttendee(choice - 1, removedName, promotedName)) {
            cout << removedName << " has been removed from " << e.GetEventName() << "." << endl;
            double refund = Ledger.ProcessRefund(removedName, e.GetEventNumber(), daysBefore);
            cout << "Refund: $" << refund << endl;
            PromoteWaitlist(e, daysBefore);
            cout << "Spots: " << e.GetRegisteredCount() << "/" << e.GetEventCapacity() << endl;
        }
    } else if (listChoice == 2) {
        if (e.GetWaitlistCount() == 0) {
            cout << "Waitlist is empty." << endl;
            return;
        }

        int choice = 0;
        do {
            cout << "\nSelect a waitlisted attendee to remove:" << endl;
            e.ListWaitlist();
            cout << "Enter number: ";
            if (!ReadInput(choice)) return;
        } while (choice < 1 || choice > e.GetWaitlistCount());

        string removedName;
        if (e.RemoveWaitlistedAttendee(choice - 1, removedName)) {
            cout << removedName << " has been removed from the waitlist for "
                 << e.GetEventName() << "." << endl;
        }
    }
}
/** Lists the events for a selected attendee. */
void EventManager::DisplayAttendeeEvents(const vector<Attendee>& attendeeList) {
    if (attendeeList.empty()) {
        cout << "No attendees exist. Create an attendee first." << endl;
        return;
    }

    // 1. Pick an attendee
    int choice = 0;
    do {
        cout << "\nSelect an attendee:" << endl;
        for (size_t i = 0; i < attendeeList.size(); i++) {
            cout << (i + 1) << ". " << attendeeList[i].getName() << endl;
        }
        cout << "Enter number: ";
        if (!ReadInput(choice)) return;
    } while (choice < 1 || choice > static_cast<int>(attendeeList.size()));

    string name = attendeeList[choice - 1].getName();

    // 2. Registered events
    bool anyRegistered = false;
    cout << "\nEvents " << name << " is registered for:" << endl;
    for (size_t i = 0; i < EventBook.size(); i++) {
        if (EventBook[i].IsAttendeeRegistered(name)) {
            cout << EventBook[i].GetEventName() << " (EIN " << EventBook[i].GetEventNumber() << ") | "
                 << EventBook[i].GetEventDate() << " at " << EventBook[i].GetEventStartTime()
                 << " | " << EventBook[i].GetEventLocation() << endl;
            anyRegistered = true;
        }
    }
    if (!anyRegistered) {
        cout << "  None" << endl;
    }

    // 3. Waitlisted events
    bool anyWaitlisted = false;
    cout << "\nEvents " << name << " is on the waitlist for:" << endl;
    for (size_t i = 0; i < EventBook.size(); i++) {
        if (EventBook[i].IsAttendeeWaitlisted(name)) {
            cout << EventBook[i].GetEventName() << " (EIN " << EventBook[i].GetEventNumber() << ") | "
                 << EventBook[i].GetEventDate() << " at " << EventBook[i].GetEventStartTime()
                 << " | " << EventBook[i].GetEventLocation() << endl;
            anyWaitlisted = true;
        }
    }
    if (!anyWaitlisted) {
        cout << "  None" << endl;
    }
}
/** Displays collected revenue and refunds. */
void EventManager::DisplayRevenue() {
    Ledger.DisplayRevenue();
    for (size_t i = 0; i < EventBook.size(); i++) {
        cout << EventBook[i].GetEventName() << " (EIN " << EventBook[i].GetEventNumber() << "): $"
             << Ledger.GetEventRevenue(EventBook[i].GetEventNumber()) << ", available spaces: ";
        if (EventBook[i].GetEventStatus() == "Cancelled") cout << 0 << endl;
        else cout << EventBook[i].GetEventCapacity() - EventBook[i].GetRegisteredCount() << endl;
    }
}

/** Fills open seats and charges the promoted attendees. */
void EventManager::PromoteWaitlist(Event& e, int daysBefore) {
    string name;
    int discount;
    while (e.PromoteAttendee(daysBefore, name, discount)) {
        double price = Ledger.CalculatePrice(e.GetEventPrice(), discount);
        Ledger.RecordPayment(name, e.GetEventNumber(), price);
        cout << name << " promoted from waitlist. Ticket: $" << price << endl;
    }
}

/** Removes an attendee once all their bookings have been cancelled. */
void EventManager::RemoveOrganizationAttendee(Organization& Org) {
    string name;
    cout << "Enter attendee name: ";
    getline(cin >> ws, name);
    for (size_t i = 0; i < EventBook.size(); i++) {
        if (EventBook[i].IsAttendeeRegistered(name) || EventBook[i].IsAttendeeWaitlisted(name)) {
            cout << "Remove the attendee from their events first." << endl;
            return;
        }
    }
    Org.RemoveAttendee(name);
}
