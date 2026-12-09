/**
 * FileManager.cpp:
 * Saves and restores the event registration system.
 * @author Final Project Team
 */
#include "FileManager.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <filesystem>
#include <limits>
#include <stdexcept>
#include <utility>
using namespace std;

// Quoted strings keep names and locations with spaces intact.
namespace {
    /**
     * Reads a section name and its record count.
     * @param input Data file stream.
     * @param expected Expected section name.
     * @return Number of records in the section.
     */
    int readCount(istream& input, const string& expected) {
        string section;
        int count;
        if (!(input >> section >> count) || section != expected || count < 0)
            throw runtime_error("Invalid " + expected + " section.");
        return count;
    }
    /**
     * Checks a saved Boolean value.
     * @param value Saved flag.
     * @return True for 0 or 1.
     */
    bool validFlag(int value) { return value == 0 || value == 1; }
}

/** @param path Location of the data file. */
FileManager::FileManager(const string& path) : fileName(path) {}

/**
 * Writes the current records to a temporary file before replacing the old one.
 * @param attendees Attendee manager.
 * @param events Event manager.
 * @param registrations Registration manager.
 * @param organizations Organization list.
 * @return True if saved.
 */
bool FileManager::saveData(const AttendeeManager& attendees, const EventManager& events,
                           const RegistrationManager& registrations, const Organization& organizations) const {
    string temp = fileName + ".tmp";
    try {
        ofstream out(temp);
        if (!out) throw runtime_error("Cannot open temporary data file.");
        out << setprecision(numeric_limits<double>::max_digits10);
        out << "EVENT_SYSTEM_V1\n";
        out << "ORGANIZATIONS " << organizations.getOrganizations().size() << '\n';
        for (const Organization& org : organizations.getOrganizations())
            out << quoted(org.getOrganizationName()) << ' ' << org.getOrganizationMax() << '\n';
        out << "ATTENDEES " << attendees.getAttendees().size() << '\n';
        for (const Attendee& a : attendees.getAttendees())
            out << a.getId() << ' ' << quoted(a.getName()) << ' ' << a.getIsStudent() << ' '
                << a.getIsSenior() << ' ' << a.getIsMember() << ' ' << a.getIsActive() << '\n';
        out << "EVENTS " << events.getEvents().size() << '\n';
        for (const Event& e : events.getEvents())
            out << e.GetEventNumber() << ' ' << quoted(e.GetEventName()) << ' '
                << quoted(e.GetEventType()) << ' ' << quoted(e.GetEventStatus()) << ' '
                << quoted(e.GetEventLocation()) << ' ' << quoted(e.GetEventDate()) << ' '
                << quoted(e.GetEventTime()) << ' ' << e.GetEventPrice() << ' ' << e.GetEventCapacity() << '\n';
        out << "REGISTRATIONS " << registrations.getRegistrations().size() << '\n';
        for (const Registration& r : registrations.getRegistrations())
            out << r.getRegistrationId() << ' ' << r.getAttendeeId() << ' ' << r.getEventNumber() << ' '
                << r.getTicketPrice() << ' ' << r.getDiscountBasisPoints() << ' '
                << static_cast<int>(r.getStatus()) << ' ' << r.getAmountPaid() << ' '
                << r.getRefundAmount() << '\n';
        out << "END\n";
        out.close();
        if (!out) throw runtime_error("Could not finish writing data.");
        filesystem::rename(temp, fileName);
        return true;
    } catch (const exception& error) {
        cerr << "Save failed: " << error.what() << '\n';
        return false;
    }
}

/**
 * Restores the records only after the whole file passes validation.
 * @param attendees Attendee manager.
 * @param events Event manager.
 * @param registrations Registration manager.
 * @param organizations Organization list.
 * @return True if loaded or no saved file exists.
 */
bool FileManager::loadData(AttendeeManager& attendees, EventManager& events,
                           RegistrationManager& registrations, Organization& organizations) const {
    try {
        if (!filesystem::exists(fileName)) return true;
        ifstream in(fileName);
        string header;
        if (!(in >> header) || header != "EVENT_SYSTEM_V1")
            throw runtime_error("Cannot read data file or unsupported format.");
        // Load into temporary managers so a bad file cannot replace working data.
        Organization savedOrganizations;
        AttendeeManager savedAttendees;
        EventManager savedEvents;
        RegistrationManager savedRegistrations;
        int count = readCount(in, "ORGANIZATIONS");
        for (int i = 0; i < count; ++i) {
            string name;
            int capacity;
            if (!(in >> quoted(name) >> capacity) ||
                !savedOrganizations.addOrg(Organization(name, capacity)))
                throw runtime_error("Invalid organization record.");
        }
        count = readCount(in, "ATTENDEES");
        for (int i = 0; i < count; ++i) {
            int id, student, senior, member, active;
            string name;
            if (!(in >> id >> quoted(name) >> student >> senior >> member >> active) ||
                !validFlag(student) || !validFlag(senior) || !validFlag(member) || !validFlag(active) ||
                !savedAttendees.addAttendee(Attendee(id, name, student, senior, member, active)))
                throw runtime_error("Invalid attendee record.");
        }
        count = readCount(in, "EVENTS");
        for (int i = 0; i < count; ++i) {
            int id, capacity;
            double price;
            string name, type, status, loc, date, time;
            if (!(in >> id >> quoted(name) >> quoted(type) >> quoted(status) >> quoted(loc)
                     >> quoted(date) >> quoted(time) >> price >> capacity) ||
                !savedEvents.addEvent(Event(name, type, status, loc, date, time, price, capacity, id)))
                throw runtime_error("Invalid event record.");
        }
        count = readCount(in, "REGISTRATIONS");
        for (int i = 0; i < count; ++i) {
            int id, attendee, event, discount, status;
            double price, paid, refund;
            if (!(in >> id >> attendee >> event >> price >> discount >> status >> paid >> refund) ||
                status < Registered || status > Cancelled)
                throw runtime_error("Invalid registration record.");
            Registration r(id, attendee, event, price, discount,
                           static_cast<RegistrationStatus>(status), paid, refund);
            if (!savedRegistrations.addRegistration(r, savedAttendees, savedEvents))
                throw runtime_error("Invalid booking reference or capacity.");
        }
        string end, extra;
        if (!(in >> end) || end != "END" || (in >> extra) || !in.eof())
            throw runtime_error("Incomplete data file or extra records.");
        // Managers recover the next IDs and waitlist order from saved records.
        organizations = move(savedOrganizations);
        attendees = move(savedAttendees);
        events = move(savedEvents);
        registrations = move(savedRegistrations);
        return true;
    } catch (const exception& error) {
        cerr << "Load failed: " << error.what() << '\n';
        return false;
    }
}
