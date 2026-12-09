/**
 * Main.cpp:
 * Main file for the Community Event Registration System.
 * @author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
 */
#include <iostream>
#include <sstream>
#include <string>
#include <exception>
#include "FileManager.h"
using namespace std;

// One menu shares the same managers throughout the program.
namespace {
    /**
     * Reads an integer without leaving bad input in the stream.
     * @param prompt Message shown to the user.
     * @param value Number entered.
     * @return True if the input is valid.
     */
    bool readInt(const string& prompt, int& value) {
        string line;
        cout << prompt;
        if (!getline(cin, line)) return false;
        istringstream input(line);
        char extra;
        if (!(input >> value) || (input >> extra)) {
            cout << "Enter a valid whole number.\n";
            return false;
        }
        return true;
    }
    /**
     * Reads a yes or no choice.
     * @param prompt Message shown to the user.
     * @param answer True for yes, false for no.
     * @return True if 1 or 2 was entered.
     */
    bool readYesNo(const string& prompt, bool& answer) {
        int choice;
        if (!readInt(prompt + " (1 = Yes, 2 = No): ", choice)) return false;
        if (choice != 1 && choice != 2) {
            cout << "Choose 1 or 2.\n";
            return false;
        }
        answer = choice == 1;
        return true;
    }
    /**
     * Collects details and registers a person with the organization.
     * @param attendees Attendee manager.
     */
    void addAttendee(AttendeeManager& attendees) {
        string name;
        bool student, senior, member;
        cout << "Enter attendee name: ";
        if (!getline(cin, name) || !readYesNo("Student", student) ||
            !readYesNo("Senior citizen", senior) || !readYesNo("Organization member", member)) return;
        int id = attendees.addAttendee(name, student, senior, member);
        if (id) cout << "Attendee registered. ID: " << id << '\n';
        else cout << "Could not register attendee.\n";
    }
    /** Displays all main menu options. */
    void showMenu() {
        cout << "\n--- Community Event Registration System ---\n"
             << "1. Register an attendee\n"
             << "2. Remove an attendee\n"
             << "3. Display attendees\n"
             << "4. Create an event\n"
             << "5. Update an event\n"
             << "6. Cancel an event\n"
             << "7. Search or list events\n"
             << "8. Register for an event / join waitlist\n"
             << "9. Cancel a registration\n"
             << "10. Display event roster and waitlist\n"
             << "11. Display attendee bookings\n"
             << "12. Display event capacity and revenue\n"
             << "13. Create an organization\n"
             << "14. Remove an organization\n"
             << "15. Display organizations\n"
             << "16. Save data\n"
             << "0. Save and exit\n";
    }
}

/**
 * Function main begins with program execution.
 * @return The result of program execution.
 */
int main() {
    AttendeeManager attendees;
    EventManager events;
    RegistrationManager registrations;
    Organization organizations;
    FileManager files;
    // Stop on a damaged save rather than overwriting it with empty lists.
    if (!files.loadData(attendees, events, registrations, organizations)) return 1;
    cout << "Welcome to Event Manager.\n";
    bool running = true;
    while (running && cin) {
        showMenu();
        int choice;
        if (!readInt("Enter choice: ", choice)) continue;
        int id, eventNumber, searchType;
        bool changed = false;
        try {
            switch (choice) {
                case 1:
                    addAttendee(attendees);
                    changed = true;
                    break;
                case 2:
                    if (readInt("Attendee ID: ", id)) {
                        changed = registrations.removeAttendee(id, attendees, events);
                        cout << (changed ? "Attendee removed.\n" : "Active attendee not found.\n");
                    }
                    break;
                case 3:
                    attendees.displayAttendees();
                    break;
                case 4:
                    changed = events.CreateEvent();
                    break;
                case 5:
                    if (readInt("Event ID: ", eventNumber)) {
                        changed = events.UpdateEvent(eventNumber, registrations.getRegisteredCount(eventNumber));
                        // Extra seats or reopening an event may allow promotions.
                        if (changed) registrations.promoteFromWaitlist(eventNumber, attendees, events);
                    }
                    break;
                case 6:
                    if (readInt("Event ID: ", eventNumber)) {
                        changed = registrations.cancelEvent(eventNumber, events);
                        cout << (changed ? "Event cancelled.\n" : "Event not found or cannot be cancelled.\n");
                    }
                    break;
                case 7:
                    if (readInt("Search by 1. Name  2. Category  3. Date  4. Location  5. All: ", searchType))
                        events.DisplayEvent(searchType);
                    break;
                case 8: {
                    if (!readInt("Attendee ID: ", id) || !readInt("Event ID: ", eventNumber)) break;
                    const Event* event = events.findEvent(eventNumber);
                    bool join = false;
                    if (event && event->IsOpen(std::time(nullptr)) &&
                        registrations.getAvailableSpaces(*event) == 0 &&
                        !readYesNo("Event is full. Join waitlist?", join)) break;
                    // Promotion may also change records during a booking attempt.
                    changed = true;
                    registrations.registerAttendee(attendees, events, id, eventNumber, join);
                    break;
                }
                case 9:
                    if (readInt("Booking ID: ", id))
                        changed = registrations.cancelRegistration(id, attendees, events);
                    break;
                case 10:
                    if (readInt("Event ID: ", eventNumber)) {
                        if (!events.findEvent(eventNumber)) cout << "Event not found.\n";
                        else {
                            registrations.displayEventRoster(eventNumber, attendees);
                            registrations.displayWaitlist(eventNumber, attendees);
                        }
                    }
                    break;
                case 11:
                    if (readInt("Attendee ID: ", id)) {
                        if (!attendees.findAttendee(id)) cout << "Attendee not found.\n";
                        else registrations.displayAttendeeEvents(id, events);
                    }
                    break;
                case 12:
                    registrations.displayEventReport(events);
                    break;
                case 13:
                    organizations.CreateOrg();
                    changed = true;
                    break;
                case 14:
                    organizations.DeleteOrg();
                    changed = true;
                    break;
                case 15:
                    organizations.DisplayOrg();
                    break;
                case 16:
                    if (files.saveData(attendees, events, registrations, organizations))
                        cout << "Data saved.\n";
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    cout << "Invalid menu choice.\n";
            }
        } catch (const exception& error) {
            cerr << "Operation failed: " << error.what() << '\n';
        }
        if (changed && !files.saveData(attendees, events, registrations, organizations))
            cerr << "Changes are still in memory. Try saving again.\n";
    }
    if (!files.saveData(attendees, events, registrations, organizations)) return 1;
    cout << "Data saved. Goodbye!\n";
    return 0;
}
