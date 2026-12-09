/**
 * AttendeeManager.h:
 * Header file for attendee management.
 * @author Zawad Zaman
 */
#ifndef ATTENDEE_MANAGER_H
#define ATTENDEE_MANAGER_H
#include "Attendee.h"
#include <vector>

// Keeps attendee IDs unique and retains inactive accounts for booking history.
/** Manages the organization's registered attendees. */
class AttendeeManager {
private:
    std::vector<Attendee> attendees;
    int nextAttendeeId;
public:
    /** Creates an empty attendee list. */
    AttendeeManager();
    /**
     * Registers a new attendee.
     * @param name Attendee name.
     * @param student Student eligibility.
     * @param senior Senior eligibility.
     * @param member Membership eligibility.
     * @return New ID, or 0 if unsuccessful.
     */
    int addAttendee(const std::string& name, bool student, bool senior, bool member);
    /**
     * Restores an attendee from saved data.
     * @param attendee Attendee record.
     * @return True if added.
     */
    bool addAttendee(const Attendee& attendee);
    /**
     * Finds an attendee by ID.
     * @param id Attendee ID.
     * @return Attendee pointer or nullptr.
     */
    const Attendee* findAttendee(int id) const;
    /**
     * Deactivates an attendee. RegistrationManager handles their bookings.
     * @param id Attendee ID.
     * @return True if deactivated.
     */
    bool removeAttendee(int id);
    /** Displays all attendees and account statuses. */
    void displayAttendees() const;
    /** @return All attendees, including inactive accounts. */
    const std::vector<Attendee>& getAttendees() const;
};
#endif
