/**
 * EventManager.cpp:
 * Implementation file for the EventManager class.
 * @author Shaheer Qureshi, Dylan Oliva
 */
#include "EventManager.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <cctype>
using namespace std;

namespace {
    /**
     * Reads a nonempty line from the user.
     * @param prompt Input prompt.
     * @param value Text entered by the user.
     * @return False if the input ends.
     */
    bool readText(const string& prompt, string& value) {
        cout << prompt;
        return static_cast<bool>(getline(cin >> ws, value));
    }
    /**
     * Reads a number without accepting extra characters.
     * @param prompt Input prompt.
     * @param value Number entered by the user.
     * @return True if the input is a valid number.
     */
    template <typename T>
    bool readNumber(const string& prompt, T& value) {
        string line;
        if (!readText(prompt, line)) return false;
        istringstream input(line);
        char extra;
        if (!(input >> value) || (input >> extra)) {
            cout << "Invalid number.\n";
            return false;
        }
        return true;
    }
    /**
     * Converts text to lowercase for searching.
     * @param value Original text.
     * @return Lowercase text.
     */
    string lowerCase(string value) {
        transform(value.begin(), value.end(), value.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });
        return value;
    }
    /**
     * Prints the details of an event.
     * @param event Event to display.
     */
    void printEvent(const Event& event) {
        cout << "\nName: " << event.GetEventName()
             << "\nCategory: " << event.GetEventType()
             << "\nStatus: " << event.GetEventStatus()
             << "\nLocation: " << event.GetEventLocation()
             << "\nDate: " << event.GetEventDate()
             << "\nStarting time: " << event.GetEventTime()
             << "\nPrice: $" << fixed << setprecision(2) << event.GetEventPrice()
             << "\nCapacity: " << event.GetEventCapacity()
             << "\nEIN: " << event.GetEventNumber() << '\n';
    }
    /**
     * Collects event details from the user.
     * @param number Unique event ID.
     * @param event Receives the new event details.
     * @return True if all details are valid.
     */
    bool readEvent(int number, Event& event) {
        string name, type, loc, date, time;
        int statusChoice, capacity;
        double price;
        if (!readText("Enter event name: ", name) ||
            !readText("Enter category: ", type) ||
            !readText("Enter location: ", loc) ||
            !readText("Enter date (MM/DD/YYYY): ", date) ||
            !readText("Enter starting time (HH:MM): ", time) ||
            !readNumber("Enter ticket price (0 for free): ", price) ||
            !readNumber("Enter maximum capacity: ", capacity) ||
            !readNumber("Status (1. Open, 2. Closed): ", statusChoice)) return false;
        if (statusChoice != 1 && statusChoice != 2) {
            cout << "Invalid status.\n";
            return false;
        }
        try {
            Event candidate(name, type, statusChoice == 1 ? "Open" : "Closed", loc,
                            date, time, price, capacity, number);
            if (candidate.HasStarted(std::time(nullptr))) {
                cout << "Event must be in the future.\n";
                return false;
            }
            event = candidate;
            return true;
        } catch (const invalid_argument& error) {
            cout << error.what() << '\n';
            return false;
        }
    }
}

/** Starts event IDs at 1. */
EventManager::EventManager() : nextEventNumber(1) {}

/** @return True if the new event was created. */
bool EventManager::CreateEvent() {
    if (nextEventNumber == 0) {
        cout << "No event IDs remaining.\n";
        return false;
    }
    Event newEvent;
    if (!readEvent(nextEventNumber, newEvent) || !addEvent(newEvent)) return false;
    cout << "Event created. EIN: " << newEvent.GetEventNumber() << '\n';
    return true;
}

/**
 * Stores an event and advances the next ID, including after loading.
 * @param event Event to store.
 * @return True if the ID was accepted.
 */
bool EventManager::addEvent(const Event& event) {
    int number = event.GetEventNumber();
    if (number <= 0 || findEvent(number) != nullptr) return false;
    EventBook.push_back(event);
    if (nextEventNumber != 0 && number >= nextEventNumber)
        nextEventNumber = number == numeric_limits<int>::max() ? 0 : number + 1;
    return true;
}

/**
 * Searches by ID instead of relying on a vector index.
 * @param eventNumber Event ID.
 * @return Event pointer or nullptr.
 */
const Event* EventManager::findEvent(int eventNumber) const {
    for (const Event& event : EventBook) {
        if (event.GetEventNumber() == eventNumber) return &event;
    }
    return nullptr;
}

/**
 * Displays all matching events, not just the first one.
 * @param searchType Field to search, or 5 to list all events.
 */
void EventManager::DisplayEvent(int searchType) const {
    if (EventBook.empty()) {
        cout << "No events to display.\n";
        return;
    }
    if (searchType < 1 || searchType > 5) {
        cout << "Invalid search option.\n";
        return;
    }
    string searcher;
    if (searchType != 5 && !readText("Search: ", searcher)) return;
    searcher = lowerCase(searcher);
    bool found = false;
    for (const Event& event : EventBook) {
        string field;
        switch (searchType) {
            case 1: field = event.GetEventName(); break;
            case 2: field = event.GetEventType(); break;
            case 3: field = event.GetEventDate(); break;
            case 4: field = event.GetEventLocation(); break;
        }
        bool match = searchType == 5 || (searchType == 3 ? field == searcher :
                     lowerCase(field).find(searcher) != string::npos);
        if (match) {
            printEvent(event);
            found = true;
        }
    }
    if (!found) cout << "No matching events found.\n";
}

/**
 * Reads new event details and checks the current booking count.
 * @param eventNumber Event ID.
 * @param registeredCount Confirmed bookings.
 * @return True if the event was updated.
 */
bool EventManager::UpdateEvent(int eventNumber, int registeredCount) {
    const Event* current = findEvent(eventNumber);
    if (!current || current->GetEventStatus() == "Cancelled" ||
        current->GetEventStatus() == "Completed" || current->HasStarted(std::time(nullptr))) {
        cout << "Event not found or cannot be updated.\n";
        return false;
    }
    printEvent(*current);
    cout << "Enter the updated details.\n";
    Event updated;
    if (!readEvent(eventNumber, updated)) return false;
    if (!updateEvent(updated, registeredCount)) {
        cout << "Update rejected. Check the capacity and event status.\n";
        return false;
    }
    cout << "Event updated.\n";
    return true;
}

/**
 * Updates the event without changing its ID or overbooking it.
 * @param updated New event details.
 * @param registeredCount Confirmed bookings.
 * @return True if the event was updated.
 */
bool EventManager::updateEvent(const Event& updated, int registeredCount) {
    time_t now = std::time(nullptr);
    if (registeredCount < 0 || updated.GetEventCapacity() < registeredCount ||
        (updated.GetEventStatus() != "Open" && updated.GetEventStatus() != "Closed")) return false;
    for (Event& event : EventBook) {
        if (event.GetEventNumber() == updated.GetEventNumber()) {
            if (event.GetEventStatus() == "Cancelled" || event.GetEventStatus() == "Completed" ||
                event.HasStarted(now) || updated.HasStarted(now)) return false;
            event = updated;
            return true;
        }
    }
    return false;
}

/**
 * Cancels an event instead of erasing its booking history.
 * @param eventNumber Event ID.
 * @return True if the event was cancelled.
 */
bool EventManager::CancelEvent(int eventNumber) {
    for (Event& event : EventBook) {
        if (event.GetEventNumber() == eventNumber) {
            if (event.GetEventStatus() == "Cancelled" || event.GetEventStatus() == "Completed" ||
                event.HasStarted(std::time(nullptr))) return false;
            event.CancelEvent();
            return true;
        }
    }
    return false;
}

/** @return The list of events for reports and saving. */
const vector<Event>& EventManager::getEvents() const { return EventBook; }
/** @return The next unused event number. */
int EventManager::getNextEventNumber() const { return nextEventNumber; }
