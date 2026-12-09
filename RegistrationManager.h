/**
 * RegistrationManager.h:
 * Header file for event registration management.
 * @author Zawad Zaman
 */
#ifndef REGISTRATION_MANAGER_H
#define REGISTRATION_MANAGER_H
#include "AttendeeManager.h"
#include "EventManager.h"
#include "Registration.h"
#include <vector>
#include <ctime>

// Connects the attendee and event lists. Registration IDs keep waitlists in order.
/** Handles bookings, waitlists, refunds and event reports. */
class RegistrationManager {
private:
    std::vector<Registration> registrations;
    int nextRegistrationId;
    /**
     * Finds a booking that has not been cancelled.
     * @param attendeeId Attendee ID.
     * @param eventNumber Event ID.
     * @return True if a booking exists.
     */
    bool hasBooking(int attendeeId, int eventNumber) const;
public:
    /** Creates an empty booking list. */
    RegistrationManager();
    /**
     * Registers an attendee or offers a waitlist place.
     * @param attendees Attendee manager.
     * @param events Event manager.
     * @param attendeeId Attendee ID.
     * @param eventNumber Event ID.
     * @param joinWaitlist Whether to join if full.
     * @param now Current time.
     * @return Booking ID, or 0 on failure.
     */
    int registerAttendee(const AttendeeManager& attendees, const EventManager& events,
                         int attendeeId, int eventNumber, bool joinWaitlist,
                         std::time_t now = std::time(nullptr));
    /**
     * Cancels a booking and promotes the next eligible attendee.
     * @param registrationId Booking ID.
     * @param attendees Attendee manager.
     * @param events Event manager.
     * @param now Current time.
     * @return True if cancelled.
     */
    bool cancelRegistration(int registrationId, const AttendeeManager& attendees,
                            const EventManager& events, std::time_t now = std::time(nullptr));
    /**
     * Fills vacant spaces in waitlist order.
     * @param eventNumber Event ID.
     * @param attendees Attendee manager.
     * @param events Event manager.
     * @param now Current time.
     * @return Number of promoted attendees.
     */
    int promoteFromWaitlist(int eventNumber, const AttendeeManager& attendees,
                            const EventManager& events, std::time_t now = std::time(nullptr));
    /**
     * Deactivates an attendee and cancels their future bookings.
     * @param attendeeId Attendee ID.
     * @param attendees Attendee manager.
     * @param events Event manager.
     * @param now Current time.
     * @return True if removed.
     */
    bool removeAttendee(int attendeeId, AttendeeManager& attendees, const EventManager& events,
                        std::time_t now = std::time(nullptr));
    /**
     * Cancels an event and refunds confirmed bookings in full.
     * @param eventNumber Event ID.
     * @param events Event manager.
     * @return True if cancelled.
     */
    bool cancelEvent(int eventNumber, EventManager& events);
    /**
     * Counts confirmed registrations for an event.
     * @param eventNumber Event ID.
     * @return Confirmed count.
     */
    int getRegisteredCount(int eventNumber) const;
    /**
     * Counts remaining spaces.
     * @param event Event to check.
     * @return Unfilled spaces, or zero for a cancelled event.
     */
    int getAvailableSpaces(const Event& event) const;
    /**
     * Calculates net ticket revenue.
     * @param eventNumber Event ID.
     * @return Payments minus refunds.
     */
    double calculateRevenue(int eventNumber) const;
    /**
     * Displays confirmed attendees for an event.
     * @param eventNumber Event ID.
     * @param attendees Attendee manager.
     */
    void displayEventRoster(int eventNumber, const AttendeeManager& attendees) const;
    /**
     * Displays the waiting list in joining order.
     * @param eventNumber Event ID.
     * @param attendees Attendee manager.
     */
    void displayWaitlist(int eventNumber, const AttendeeManager& attendees) const;
    /**
     * Displays an attendee's bookings and statuses.
     * @param attendeeId Attendee ID.
     * @param events Event manager.
     */
    void displayAttendeeEvents(int attendeeId, const EventManager& events) const;
    /**
     * Displays capacity and revenue for every event.
     * @param events Event manager.
     */
    void displayEventReport(const EventManager& events) const;
    /**
     * Finds a booking by ID.
     * @param id Booking ID.
     * @return Booking pointer or nullptr.
     */
    const Registration* findRegistration(int id) const;
    /**
     * Restores a booking from saved data.
     * @param registration Saved booking.
     * @param attendees Attendee manager.
     * @param events Event manager.
     * @return True if accepted.
     */
    bool addRegistration(const Registration& registration, const AttendeeManager& attendees,
                         const EventManager& events);
    /** @return All bookings for saving. */
    const std::vector<Registration>& getRegistrations() const;
};
#endif
