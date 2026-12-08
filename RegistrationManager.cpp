/**
 * RegistrationManager.cpp:
 * Implementation file for event registration management.
 * @author Zawad Zaman
 */
#include "RegistrationManager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <limits>
using namespace std;

/** Starts booking IDs at 1. */
RegistrationManager::RegistrationManager() : nextRegistrationId(1) {}
/**
 * Checks for duplicate active bookings.
 * @param attendeeId Attendee ID.
 * @param eventNumber Event ID.
 * @return True if already registered or waitlisted.
 */
bool RegistrationManager::hasBooking(int attendeeId, int eventNumber) const {
    for (const Registration& booking : registrations)
        if (booking.getAttendeeId() == attendeeId && booking.getEventNumber() == eventNumber &&
            booking.getStatus() != Cancelled) return true;
    return false;
}
/**
 * Looks up a booking by ID.
 * @param id Booking ID.
 * @return Booking pointer or nullptr.
 */
const Registration* RegistrationManager::findRegistration(int id) const {
    for (const Registration& booking : registrations)
        if (booking.getRegistrationId() == id) return &booking;
    return nullptr;
}
/**
 * Adds a booking after checking its references and capacity.
 * @param registration Booking record.
 * @param attendees Attendee manager.
 * @param events Event manager.
 * @return True if added.
 */
bool RegistrationManager::addRegistration(const Registration& registration,
                                          const AttendeeManager& attendees, const EventManager& events) {
    int id = registration.getRegistrationId();
    const Event* event = events.findEvent(registration.getEventNumber());
    const Attendee* attendee = attendees.findAttendee(registration.getAttendeeId());
    if (id <= 0 || findRegistration(id) || !event || !attendee) return false;
    if (registration.getStatus() != Cancelled &&
        (hasBooking(attendee->getId(), event->GetEventNumber()) ||
         event->GetEventStatus() == "Cancelled")) return false;
    if (registration.getStatus() == Registered && getRegisteredCount(event->GetEventNumber()) >=
        event->GetEventCapacity()) return false;
    if (registration.getStatus() == Waitlisted && !attendee->getIsActive()) return false;
    registrations.push_back(registration);
    // IDs record the order in which people joined, even after loading.
    sort(registrations.begin(), registrations.end(), [](const Registration& a, const Registration& b) {
        return a.getRegistrationId() < b.getRegistrationId();
    });
    if (nextRegistrationId != 0 && id >= nextRegistrationId)
        nextRegistrationId = id == numeric_limits<int>::max() ? 0 : id + 1;
    return true;
}
/**
 * Registers an active attendee or adds them to the waitlist if full.
 * @param attendees Attendee manager.
 * @param events Event manager.
 * @param attendeeId Attendee ID.
 * @param eventNumber Event ID.
 * @param joinWaitlist Whether the attendee agrees to wait.
 * @param now Current time.
 * @return Booking ID, or 0 on failure.
 */
int RegistrationManager::registerAttendee(const AttendeeManager& attendees, const EventManager& events,
                                           int attendeeId, int eventNumber, bool joinWaitlist, time_t now) {
    const Attendee* attendee = attendees.findAttendee(attendeeId);
    const Event* event = events.findEvent(eventNumber);
    if (!attendee || !attendee->getIsActive() || !event || !event->IsOpen(now)) {
        cout << "Attendee or event is not available.\n";
        return 0;
    }
    if (hasBooking(attendeeId, eventNumber) || nextRegistrationId == 0) {
        cout << "Duplicate booking or no IDs remaining.\n";
        return 0;
    }
    // Give people already waiting priority over new registrations.
    promoteFromWaitlist(eventNumber, attendees, events, now);
    bool full = getAvailableSpaces(*event) == 0;
    if (full && !joinWaitlist) {
        cout << "Event is full. No booking made.\n";
        return 0;
    }
    int discount = attendee->getHighestDiscountBasisPoints(event->DaysBeforeEvent(now));
    int id = nextRegistrationId;
    Registration booking(id, attendeeId, eventNumber, event->GetEventPrice(), discount,
                         full ? Waitlisted : Registered);
    if (!addRegistration(booking, attendees, events)) return 0;
    cout << fixed << setprecision(2) << "Booking ID: " << id
         << " | " << (full ? "Waitlisted" : "Registered")
         << "\nOriginal price: $" << booking.getTicketPrice()
         << "\nDiscount: " << discount / 100.0 << "%"
         << "\nFinal price: $" << booking.calculateFinalPrice()
         << "\nAmount charged: $" << booking.getAmountPaid() << '\n';
    return id;
}
/**
 * Cancels a booking, issues its refund and fills any vacant seat.
 * @param registrationId Booking ID.
 * @param attendees Attendee manager.
 * @param events Event manager.
 * @param now Current time.
 * @return True if cancelled.
 */
bool RegistrationManager::cancelRegistration(int registrationId, const AttendeeManager& attendees,
                                              const EventManager& events, time_t now) {
    for (Registration& booking : registrations) {
        if (booking.getRegistrationId() != registrationId || booking.getStatus() == Cancelled) continue;
        const Event* event = events.findEvent(booking.getEventNumber());
        if (!event) return false;
        int eventNumber = event->GetEventNumber();
        double refund = booking.cancel(event->DaysBeforeEvent(now), event->HasStarted(now));
        cout << fixed << setprecision(2) << "Booking cancelled. Refund: $" << refund << '\n';
        promoteFromWaitlist(eventNumber, attendees, events, now);
        return true;
    }
    cout << "Active booking not found.\n";
    return false;
}
/**
 * Promotes eligible attendees in first-come, first-served order.
 * @param eventNumber Event ID.
 * @param attendees Attendee manager.
 * @param events Event manager.
 * @param now Current time.
 * @return Number promoted.
 */
int RegistrationManager::promoteFromWaitlist(int eventNumber, const AttendeeManager& attendees,
                                              const EventManager& events, time_t now) {
    const Event* event = events.findEvent(eventNumber);
    if (!event || !event->IsOpen(now)) return 0;
    int spaces = getAvailableSpaces(*event), promoted = 0;
    for (Registration& booking : registrations) {
        if (spaces == 0) break;
        if (booking.getEventNumber() != eventNumber || booking.getStatus() != Waitlisted) continue;
        const Attendee* attendee = attendees.findAttendee(booking.getAttendeeId());
        if (!attendee || !attendee->getIsActive()) {
            booking.cancel(0, false); // Skip inactive people without charging them.
            continue;
        }
        if (booking.promoteFromWaitlist()) {
            --spaces;
            ++promoted;
            cout << "Promoted " << attendee->getName() << " (booking " << booking.getRegistrationId()
                 << "). Charged $" << fixed << setprecision(2) << booking.getAmountPaid() << '\n';
        }
    }
    return promoted;
}
/**
 * Removes an attendee and cancels their upcoming bookings.
 * @param attendeeId Attendee ID.
 * @param attendees Attendee manager.
 * @param events Event manager.
 * @param now Current time.
 * @return True if removed.
 */
bool RegistrationManager::removeAttendee(int attendeeId, AttendeeManager& attendees,
                                          const EventManager& events, time_t now) {
    if (!attendees.removeAttendee(attendeeId)) return false;
    vector<int> affected;
    for (Registration& booking : registrations) {
        if (booking.getAttendeeId() != attendeeId || booking.getStatus() == Cancelled) continue;
        const Event* event = events.findEvent(booking.getEventNumber());
        if (!event) continue;
        // Keep past confirmed bookings for the roster and revenue history.
        if (event->HasStarted(now) && booking.getStatus() == Registered) continue;
        double refund = booking.cancel(event->DaysBeforeEvent(now), event->HasStarted(now));
        cout << "Booking " << booking.getRegistrationId() << " cancelled. Refund: $"
             << fixed << setprecision(2) << refund << '\n';
        affected.push_back(event->GetEventNumber());
    }
    for (int number : affected) promoteFromWaitlist(number, attendees, events, now);
    return true;
}
/**
 * Cancels an event and its bookings. Organizer cancellation receives a full refund.
 * @param eventNumber Event ID.
 * @param events Event manager.
 * @return True if cancelled.
 */
bool RegistrationManager::cancelEvent(int eventNumber, EventManager& events) {
    if (!events.CancelEvent(eventNumber)) return false;
    for (Registration& booking : registrations) {
        if (booking.getEventNumber() == eventNumber && booking.getStatus() != Cancelled) {
            double refund = booking.cancel(7, false);
            cout << "Booking " << booking.getRegistrationId() << " cancelled. Refund: $"
                 << fixed << setprecision(2) << refund << '\n';
        }
    }
    return true;
}
/**
 * Counts confirmed bookings.
 * @param eventNumber Event ID.
 * @return Confirmed count.
 */
int RegistrationManager::getRegisteredCount(int eventNumber) const {
    int count = 0;
    for (const Registration& booking : registrations)
        if (booking.getEventNumber() == eventNumber && booking.getStatus() == Registered) ++count;
    return count;
}
/**
 * Finds unfilled seats.
 * @param event Event record.
 * @return Available spaces.
 */
int RegistrationManager::getAvailableSpaces(const Event& event) const {
    if (event.GetEventStatus() == "Cancelled") return 0;
    return max(0, event.GetEventCapacity() - getRegisteredCount(event.GetEventNumber()));
}
/**
 * Adds payments and subtracts refunds.
 * @param eventNumber Event ID.
 * @return Net revenue.
 */
double RegistrationManager::calculateRevenue(int eventNumber) const {
    double revenue = 0;
    for (const Registration& booking : registrations)
        if (booking.getEventNumber() == eventNumber) revenue += booking.getNetRevenue();
    return revenue;
}
/**
 * Displays confirmed attendees.
 * @param eventNumber Event ID.
 * @param attendees Attendee manager.
 */
void RegistrationManager::displayEventRoster(int eventNumber, const AttendeeManager& attendees) const {
    cout << "Confirmed roster for event " << eventNumber << ":\n";
    bool found = false;
    for (const Registration& booking : registrations) {
        if (booking.getEventNumber() != eventNumber || booking.getStatus() != Registered) continue;
        const Attendee* attendee = attendees.findAttendee(booking.getAttendeeId());
        if (attendee) {
            cout << attendee->getName() << " | Attendee " << attendee->getId()
                 << " | Booking " << booking.getRegistrationId() << '\n';
            found = true;
        }
    }
    if (!found) cout << "No confirmed attendees.\n";
}
/**
 * Displays the waitlist in joining order.
 * @param eventNumber Event ID.
 * @param attendees Attendee manager.
 */
void RegistrationManager::displayWaitlist(int eventNumber, const AttendeeManager& attendees) const {
    cout << "Waitlist for event " << eventNumber << ":\n";
    int position = 0;
    for (const Registration& booking : registrations) {
        if (booking.getEventNumber() != eventNumber || booking.getStatus() != Waitlisted) continue;
        const Attendee* attendee = attendees.findAttendee(booking.getAttendeeId());
        if (attendee) cout << ++position << ". " << attendee->getName()
                           << " | Booking " << booking.getRegistrationId() << '\n';
    }
    if (position == 0) cout << "Waitlist is empty.\n";
}
/**
 * Displays an attendee's booking history and current registrations.
 * @param attendeeId Attendee ID.
 * @param events Event manager.
 */
void RegistrationManager::displayAttendeeEvents(int attendeeId, const EventManager& events) const {
    bool found = false;
    for (const Registration& booking : registrations) {
        if (booking.getAttendeeId() != attendeeId) continue;
        const Event* event = events.findEvent(booking.getEventNumber());
        if (!event) continue;
        const char* status = booking.getStatus() == Registered ? "Registered" :
                             booking.getStatus() == Waitlisted ? "Waitlisted" : "Cancelled";
        cout << event->GetEventName() << " | " << event->GetEventDate() << ' ' << event->GetEventTime()
             << " | Booking " << booking.getRegistrationId() << " | " << status << '\n';
        found = true;
    }
    if (!found) cout << "No bookings found.\n";
}
/**
 * Displays spaces and revenue for every event.
 * @param events Event manager.
 */
void RegistrationManager::displayEventReport(const EventManager& events) const {
    if (events.getEvents().empty()) cout << "No events to report.\n";
    for (const Event& event : events.getEvents())
        cout << event.GetEventNumber() << " | " << event.GetEventName() << " | " << event.GetEventStatus()
             << " | Confirmed: " << getRegisteredCount(event.GetEventNumber())
             << " | Available spaces: " << getAvailableSpaces(event)
             << " | Net revenue: $" << fixed << setprecision(2) << calculateRevenue(event.GetEventNumber()) << '\n';
}
/** @return All booking records. */
const vector<Registration>& RegistrationManager::getRegistrations() const { return registrations; }
