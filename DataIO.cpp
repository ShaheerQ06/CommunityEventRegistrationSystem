/**
 * DataIO.cpp:
 * Saves and loads the program data.
 * @author Zawad Zaman
 */
#include "DataIO.h"
#include <fstream>
#include <string>
using namespace std;

/** Reads an integer and clears an invalid input line. */
bool ReadInput(int& number) {
    int value;
    if (cin >> value) {
        string rest=" " ;
        getline(cin, rest);
        bool valid = true;
        for (size_t i = 0; i < rest.size(); i++) {
            if (rest[i] != ' ' && rest[i] != '\t' && rest[i] != '\r') valid = false;
        }
        if (valid) {
            number = value;
            return true;
        }
        cout << "Please enter a whole number." << endl;
        return false;
    }
    if (!cin.eof()) {
        cin.clear();
        string rest;
        getline(cin, rest);
        cout << "Please enter a number." << endl;
    }
    return false;
}

/** Reads the label and space before a saved value. */
bool ReadHeading(ifstream& in, string heading) {
    string label, space;
    getline(in, label, ':');
    if (!in) return false;
    if (label != heading && label != "\n" + heading) return false;
    getline(in, space, ' ');
    return in && space == "";
}

/** Reads a whole line of text after its label. */
bool ReadText(ifstream& in, string heading, string& text) {
    if (!ReadHeading(in, heading)) return false;
    getline(in, text);
    if (!in) return false;
    return true;
}
/** Reads a number and consumes the rest of its line. */
bool ReadNumber(ifstream& in, string heading, int& number) {
    if (!ReadHeading(in, heading)) return false;
    if (!(in >> number)) return false;
    string rest;
    getline(in, rest);
    return in && rest == "";
}
/** Writes a boolean as Yes or No. */
void WriteAnswer(ofstream& out, string heading, bool answer) {
    out << heading << ": ";
    if (answer) out << "Yes" << endl;
    else out << "No" << endl;
}

/** Reads a Yes or No answer. */
bool ReadAnswer(ifstream& in, string heading, bool& answer) {
    string text;
    if (!ReadText(in, heading, text)) return false;
    if (text == "Yes") answer = true;
    else if (text == "No") answer = false;
    else return false;
    return true;
}
/** Saves the attendee's information. */
void Attendee::Save(ofstream& out) const {
    out << endl << "Name: " << name << endl;
    out << "Organization: " << orgName << endl;
    WriteAnswer(out, "Student", isStudent);
    WriteAnswer(out, "Senior", isSenior);
    WriteAnswer(out, "Member", isMember);
    WriteAnswer(out, "Active", isActive);
}
/** Loads the attendee's information. */
bool Attendee::Load(ifstream& in) {
    if (!ReadText(in, "Name", name)) return false;
    if (!ReadText(in, "Organization", orgName)) return false;
    if (!ReadAnswer(in, "Student", isStudent)) return false;
    if (!ReadAnswer(in, "Senior", isSenior)) return false;
    if (!ReadAnswer(in, "Member", isMember)) return false;
    if (!ReadAnswer(in, "Active", isActive)) return false;
    return true;
}

/** Saves a list of attendees in its current order. */
void SavePeople(ofstream& out, string heading, const vector<Attendee>& people) {
    int count = people.size();
    out << endl << heading << ": " << count << endl;
    for (int i = 0; i < count; i++) {
        people[i].Save(out);
    }
}

/** Loads a list of attendees in its saved order. */
bool LoadPeople(ifstream& in, string heading, vector<Attendee>& people) {
    int count;
    if (!ReadNumber(in, heading, count) || count < 0) return false;
    people.clear();
    for (int i = 0; i < count; i++) {
        Attendee person;
        if (!person.Load(in)) return false;
        people.push_back(person);
    }
    return true;
}

/** Saves an event, its attendees and its waitlist. */
void Event::Save(ofstream& out) const {
    out << endl << "Event name: " << eventName << endl;
    out << "Category: " << eventType << endl;
    out << "Status: " << eventStatus << endl;
    out << "Location: " << location << endl;
    out << "Date: " << eventDate << endl;
    out << "Starting time: " << eventStartTime << endl;
    out << "Ticket price: " << standardPrice << endl;
    out << "Capacity: " << eventCapacity << endl;
    out << "Event ID: " << eventNumber << endl;
    SavePeople(out, "Registered", registeredAttendees);
    SavePeople(out, "Waitlist", waitlist);
}

/** Loads an event and restores both lists in order. */
bool Event::Load(ifstream& in) {
    if (!ReadText(in, "Event name", eventName)) return false;
    if (!ReadText(in, "Category", eventType)) return false;
    if (!ReadText(in, "Status", eventStatus)) return false;
    if (!ReadText(in, "Location", location)) return false;
    if (!ReadText(in, "Date", eventDate)) return false;
    if (!ReadText(in, "Starting time", eventStartTime)) return false;
    if (!ReadNumber(in, "Ticket price", standardPrice)) return false;
    if (!ReadNumber(in, "Capacity", eventCapacity)) return false;
    if (!ReadNumber(in, "Event ID", eventNumber)) return false;
    if (!LoadPeople(in, "Registered", registeredAttendees)) return false;
    return LoadPeople(in, "Waitlist", waitlist);
}

/** Saves all events. */
void EventManager::Save(ofstream& out) const {
    int count = EventBook.size();
    out << endl << "Events: " << count << endl;
    for (int i = 0; i < count; i++) {
        EventBook[i].Save(out);
    }
    Ledger.SaveToFile(out); // Save payment and refund records too - Zawad
}

/** Loads all events. */
bool EventManager::Load(ifstream& in) {
    int count;
    if (!ReadNumber(in, "Events", count) || count < 0) return false;
    EventBook.clear();
    for (int i = 0; i < count; i++) {
        Event event;
        if (!event.Load(in)) return false;
        EventBook.push_back(event);
    }
    return Ledger.LoadFromFile(in);
}

/** Saves the organizations and their attendees. */
void Organization::Save(ofstream& out) const {
    int count = OrgBook.size();
    out << endl << "Organizations: " << count << endl;
    for (int i = 0; i < count; i++) {
        out << endl << "Name: " << OrgBook[i].OrganizationName << endl;
        out << "Capacity: " << OrgBook[i].OrganizationMax << endl;
        int eventCount = OrgBook[i].EventEINs.size();
        out << "Event IDs: " << eventCount << endl;
        for (int j = 0; j < eventCount; j++) {
            out << "Event ID: " << OrgBook[i].EventEINs[j] << endl;
        }
    }
    SavePeople(out, "Attendees", People);
}

/** Loads the organizations and their attendees. */
bool Organization::Load(ifstream& in) {
    int count;
    if (!ReadNumber(in, "Organizations", count) || count < 0) return false;
    OrgBook.clear();
    People.clear();
    for (int i = 0; i < count; i++) {
        string name;
        int capacity, eventCount;
        if (!ReadText(in, "Name", name)) return false;
        if (!ReadNumber(in, "Capacity", capacity)) return false;
        Organization org(name, capacity);
        if (!ReadNumber(in, "Event IDs", eventCount) || eventCount < 0) return false;
        for (int j = 0; j < eventCount; j++) {
            int ein;
            if (!ReadNumber(in, "Event ID", ein)) return false;
            org.EventEINs.push_back(ein);
        }
        OrgBook.push_back(org);
    }
    if (!LoadPeople(in, "Attendees", People)) return false;
    totalPeople = People.size();
    return true;
}

/**
 * Saves the program data before quitting.
 * @param Org Organizations and attendees.
 * @param Events Event records.
 * @return True if saving succeeds.
 */
bool SaveData(const Organization& Org, const EventManager& Events) {
    ofstream out("../final_event_data.txt");
    if (!out) return false;
    out << "Community Event Data 3" << endl;
    Org.Save(out);
    Events.Save(out);
    out.close();
    if (!out) return false;
    return true;
}
/**
 * Loads the program data at startup.
 * @param Org Organizations and attendees.
 * @param Events Event records.
 * @return True if loaded or no file exists.
 */
bool LoadData(Organization& Org, EventManager& Events) {
    ifstream in("../final_event_data.txt");
    if (!in) return true;
    string heading;
    getline(in, heading);
    if (heading != "Community Event Data 3") return false;
    Organization savedOrg;
    EventManager savedEvents;
    if (!savedOrg.Load(in)) return false;
    if (!savedEvents.Load(in)) return false;
    string extra;
    if (in >> extra) return false;
    in.close();
    Org = savedOrg;
    Events = savedEvents;
    return true;
}
