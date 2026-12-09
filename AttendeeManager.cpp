/**
 * AttendeeManager.cpp:
 * Implementation file for attendee management.
 * @author Zawad Zaman
 */
#include "AttendeeManager.h"
#include <iostream>
#include <limits>
using namespace std;

/** Starts attendee IDs at 1. */
AttendeeManager::AttendeeManager() : nextAttendeeId(1) {}
/**
 * Registers a person with the organization.
 * @param name Attendee name.
 * @param student Student eligibility.
 * @param senior Senior eligibility.
 * @param member Membership eligibility.
 * @return New ID, or 0 on failure.
 */
int AttendeeManager::addAttendee(const string& name, bool student, bool senior, bool member) {
    if (nextAttendeeId == 0 || name.find_first_not_of(" \t\r\n") == string::npos) return 0;
    int id = nextAttendeeId;
    return addAttendee(Attendee(id, name, student, senior, member, true)) ? id : 0;
}
/**
 * Stores a new or restored attendee without reusing IDs.
 * @param attendee Attendee record.
 * @return True if added.
 */
bool AttendeeManager::addAttendee(const Attendee& attendee) {
    int id = attendee.getId();
    if (id <= 0 || findAttendee(id) ||
        attendee.getName().find_first_not_of(" \t\r\n") == string::npos) return false;
    attendees.push_back(attendee);
    if (nextAttendeeId != 0 && id >= nextAttendeeId)
        nextAttendeeId = id == numeric_limits<int>::max() ? 0 : id + 1;
    return true;
}
/**
 * Looks up an attendee.
 * @param id Attendee ID.
 * @return Attendee pointer or nullptr.
 */
const Attendee* AttendeeManager::findAttendee(int id) const {
    for (const Attendee& attendee : attendees)
        if (attendee.getId() == id) return &attendee;
    return nullptr;
}
/**
 * Removes an attendee from active membership.
 * @param id Attendee ID.
 * @return True if deactivated.
 */
bool AttendeeManager::removeAttendee(int id) {
    for (Attendee& attendee : attendees) {
        if (attendee.getId() == id && attendee.getIsActive()) {
            attendee.deactivate();
            return true;
        }
    }
    return false;
}
/** Displays attendees and their status. */
void AttendeeManager::displayAttendees() const {
    if (attendees.empty()) cout << "No attendees registered.\n";
    for (const Attendee& attendee : attendees)
        cout << "ID: " << attendee.getId() << " | " << attendee.getName()
             << " | " << (attendee.getIsActive() ? "Active" : "Inactive") << '\n';
}
/** @return All attendee records. */
const vector<Attendee>& AttendeeManager::getAttendees() const { return attendees; }
