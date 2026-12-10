/**
 * DataIO.cpp: Saves and restores the program data.
 * @author Zawad Zaman
 */
#include "DataIO.h"
#include <fstream>
using namespace std;

// Read a count and move to the next line.
static bool ReadCount(ifstream& in, string heading, int& count) {
    string text;
    if (!(in >> text >> count) || text != heading || count < 0) return false;
    in.ignore(10000, '\n');
    return true;
}

/** Creates an empty attendee for loading. */
Attendee::Attendee() {
    attendeeId = 0;
    isStudent = false;
    isSenior = false;
    isMember = false;
    isActive = true;
}

/** @param out File to save the attendee to. */
void Attendee::Save(ofstream& out) const {
    out << name << '\n' << orgName << '\n';
    out << attendeeId << ' ' << isStudent << ' ' << isSenior << ' '
        << isMember << ' ' << isActive << '\n';
}

/**
 * @param in File containing the attendee.
 * @return True if the record was read.
 */
bool Attendee::Load(ifstream& in) {
    getline(in, name);
    getline(in, orgName);
    if (!(in >> attendeeId >> isStudent >> isSenior >> isMember >> isActive)) return false;
    in.ignore(10000, '\n');
    return true;
}

/** @param out File to save the event and its lists to. */
void Event::Save(ofstream& out) const {
    out << eventName << '\n' << eventType << '\n' << eventStatus << '\n'
        << location << '\n' << eventDate << '\n' << eventStartTime << '\n';
    out << standardPrice << ' ' << eventCapacity << ' ' << eventNumber
        << ' ' << nextEventNumber << '\n';
    out << "Registered " << registeredAttendees.size() << '\n';
    for (size_t i = 0; i < registeredAttendees.size(); i++) {
        registeredAttendees[i].Save(out);
    }
    out << "Waitlist " << waitlist.size() << '\n';
    for (size_t i = 0; i < waitlist.size(); i++) {
        waitlist[i].Save(out);
    }
}

/**
 * @param in File containing the event and its lists.
 * @return True if the event was read.
 */
bool Event::Load(ifstream& in) {
    getline(in, eventName);
    getline(in, eventType);
    getline(in, eventStatus);
    getline(in, location);
    getline(in, eventDate);
    getline(in, eventStartTime);
    if (!(in >> standardPrice >> eventCapacity >> eventNumber >> nextEventNumber)) return false;
    in.ignore(10000, '\n');
    int count;
    registeredAttendees.clear();
    waitlist.clear();
    if (!ReadCount(in, "Registered", count)) return false;
    for (int i = 0; i < count; i++) {
        Attendee person;
        if (!person.Load(in)) return false;
        registeredAttendees.push_back(person);
    }
    if (!ReadCount(in, "Waitlist", count)) return false;
    for (int i = 0; i < count; i++) {
        Attendee person;
        if (!person.Load(in)) return false;
        waitlist.push_back(person); // Keep the original waitlist order.
    }
    return true;
}

/** @param out File to save the event book to. */
void EventManager::Save(ofstream& out) const {
    out << "Events " << EventBook.size() << '\n';
    for (size_t i = 0; i < EventBook.size(); i++) EventBook[i].Save(out);
}

/**
 * @param in File containing the event book.
 * @return True if all events were read.
 */
bool EventManager::Load(ifstream& in) {
    int count;
    if (!ReadCount(in, "Events", count)) return false;
    EventBook.clear();
    for (int i = 0; i < count; i++) {
        Event event;
        if (!event.Load(in)) return false;
        EventBook.push_back(event);
    }
    return true;
}

/** @param out File to save organizations and attendees to. */
void Organization::Save(ofstream& out) const {
    out << "Organizations " << OrgBook.size() << '\n';
    for (size_t i = 0; i < OrgBook.size(); i++) {
        out << OrgBook[i].OrganizationName << '\n' << OrgBook[i].OrganizationMax << '\n';
        out << "EventIDs " << OrgBook[i].EventEINs.size() << '\n';
        for (size_t j = 0; j < OrgBook[i].EventEINs.size(); j++) {
            out << OrgBook[i].EventEINs[j] << '\n';
        }
    }
    out << "Attendees " << People.size() << '\n';
    for (size_t i = 0; i < People.size(); i++) People[i].Save(out);
}

/**
 * @param in File containing organizations and attendees.
 * @return True if all records were read.
 */
bool Organization::Load(ifstream& in) {
    int count;
    if (!ReadCount(in, "Organizations", count)) return false;
    OrgBook.clear();
    People.clear();
    for (int i = 0; i < count; i++) {
        string name;
        int capacity, eventCount;
        getline(in, name);
        if (!(in >> capacity)) return false;
        in.ignore(10000, '\n');
        Organization org(name, capacity);
        if (!ReadCount(in, "EventIDs", eventCount)) return false;
        for (int j = 0; j < eventCount; j++) {
            int ein;
            if (!(in >> ein)) return false;
            in.ignore(10000, '\n');
            org.EventEINs.push_back(ein);
        }
        OrgBook.push_back(org);
    }
    if (!ReadCount(in, "Attendees", count)) return false;
    for (int i = 0; i < count; i++) {
        Attendee person;
        if (!person.Load(in)) return false;
        People.push_back(person);
    }
    totalPeople = static_cast<int>(People.size());
    return true;
}

/**
 * Saves the current program state.
 * @param Org Organizations and attendees.
 * @param Events Event records.
 * @return True if saved successfully.
 */
bool SaveData(const Organization& Org, const EventManager& Events) {
    // Separate file for the team version - Zawad
    ofstream out("team_event_data.txt");
    if (!out) return false;
    out << "Community Event Data 1\n";
    Org.Save(out);
    Events.Save(out);
    out.close();
    return !out.fail();
}

/**
 * Loads the saved state when the program starts.
 * @param Org Organizations and attendees.
 * @param Events Event records.
 * @return True if loaded or no saved file exists.
 */
bool LoadData(Organization& Org, EventManager& Events) {
    ifstream in("team_event_data.txt");
    if (!in) return true; // First run: nothing to load.
    string heading;
    getline(in, heading);
    if (heading != "Community Event Data 1") return false;
    Organization savedOrg;
    EventManager savedEvents;
    if (!savedOrg.Load(in) || !savedEvents.Load(in)) return false;
    Org = savedOrg;
    Events = savedEvents;
    return true;
}
