/**
 * Event.cpp:
 * Implementation file for the Event class.
 * @author Shaheer Qureshi, Dylan Oliva
 */
#include "Event.h"
#include <cmath>
#include <stdexcept>
#include <limits>
#include <cctype>
using namespace std;

namespace {
    /**
     * Converts a valid date and time to local system time.
     * @param date Date in MM/DD/YYYY format.
     * @param time Time in HH:MM format.
     * @return Starting time; throws if the date or time is invalid.
     */
    time_t parseStart(const string& date, const string& time) {
        if (date.size() != 10 || date[2] != '/' || date[5] != '/' ||
            time.size() != 5 || time[2] != ':') {
            throw invalid_argument("Use MM/DD/YYYY and HH:MM.");
        }
        for (size_t i = 0; i < date.size(); ++i) {
            if (i != 2 && i != 5 && !isdigit(static_cast<unsigned char>(date[i])))
                throw invalid_argument("Invalid event date.");
        }
        for (size_t i = 0; i < time.size(); ++i) {
            if (i != 2 && !isdigit(static_cast<unsigned char>(time[i])))
                throw invalid_argument("Invalid starting time.");
        }
        int month = stoi(date.substr(0, 2)), day = stoi(date.substr(3, 2));
        int year = stoi(date.substr(6, 4));
        int hour = stoi(time.substr(0, 2)), minute = stoi(time.substr(3, 2));
        if (year < 1900 || month < 1 || month > 12 || day < 1 || day > 31 ||
            hour > 23 || minute > 59) throw invalid_argument("Invalid event date or time.");
        tm start{};
        start.tm_year = year - 1900;
        start.tm_mon = month - 1;
        start.tm_mday = day;
        start.tm_hour = hour;
        start.tm_min = minute;
        start.tm_isdst = -1;
        time_t result = mktime(&start);
        // mktime can roll invalid dates over into the next month.
        if (result == static_cast<time_t>(-1) || start.tm_year != year - 1900 ||
            start.tm_mon != month - 1 || start.tm_mday != day ||
            start.tm_hour != hour || start.tm_min != minute)
            throw invalid_argument("Invalid event date or time.");
        return result;
    }
}

/** Initializes the members instead of creating local variables. */
Event::Event() : eventStatus("Closed"), standardPrice(0.0), eventCapacity(0), eventNumber(0) {}

/**
 * Creates an event and validates its details.
 * @param name Event name.
 * @param type Event category.
 * @param status Event status.
 * @param loc Event location.
 * @param date Event date.
 * @param time Event starting time.
 * @param price Ticket price in dollars.
 * @param capacity Maximum attendees.
 * @param number Unique event ID.
 */
Event::Event(const string& name, const string& type, const string& status,
             const string& loc, const string& date, const string& time,
             double price, int capacity, int number)
    : eventName(name), eventType(type), eventStatus(status), eventDate(date), location(loc),
      eventTime(time), standardPrice(price), eventCapacity(capacity), eventNumber(number) {
    if (name.find_first_not_of(" \t\r\n") == string::npos ||
        type.find_first_not_of(" \t\r\n") == string::npos ||
        loc.find_first_not_of(" \t\r\n") == string::npos)
        throw invalid_argument("Name, category and location are required.");
    if (!isfinite(price) || price < 0 || price > numeric_limits<double>::max() / 100 ||
        capacity <= 0 || number <= 0)
        throw invalid_argument("Invalid price, capacity or event number.");
    if (status != "Open" && status != "Closed" && status != "Cancelled" && status != "Completed")
        throw invalid_argument("Invalid event status.");
    standardPrice = round(price * 100.0) / 100.0;
    parseStart(date, time);
}

/** @return Event name. */
string Event::GetEventName() const { return eventName; }
/** @return Event category. */
string Event::GetEventType() const { return eventType; }
/** @return Event status. */
string Event::GetEventStatus() const { return eventStatus; }
/** @return Event location. */
string Event::GetEventLocation() const { return location; }
/** @return Event date. */
string Event::GetEventDate() const { return eventDate; }
/** @return Event starting time. */
string Event::GetEventTime() const { return eventTime; }
/** @return Ticket price. */
double Event::GetEventPrice() const { return standardPrice; }
/** @return Event capacity. */
int Event::GetEventCapacity() const { return eventCapacity; }
/** @return Event ID. */
int Event::GetEventNumber() const { return eventNumber; }
/** @return Starting time in local system time. */
time_t Event::GetStartTime() const { return parseStart(eventDate, eventTime); }

/**
 * Checks whether the event has started.
 * @param now Current time.
 * @return True at or after the start.
 */
bool Event::HasStarted(time_t now) const { return now >= GetStartTime(); }

/**
 * Counts full days for the discount and refund rules.
 * @param now Current time.
 * @return Full days remaining, or -1 once started.
 */
int Event::DaysBeforeEvent(time_t now) const {
    double seconds = difftime(GetStartTime(), now);
    if (seconds <= 0) return -1;
    double days = floor(seconds / 86400.0);
    if (days > numeric_limits<int>::max()) return numeric_limits<int>::max();
    return static_cast<int>(days);
}

/**
 * Checks if registration is open.
 * @param now Current time.
 * @return True if open and not started.
 */
bool Event::IsOpen(time_t now) const { return eventStatus == "Open" && !HasStarted(now); }
/** Cancels the event but keeps its details for booking history. */
void Event::CancelEvent() { eventStatus = "Cancelled"; }
