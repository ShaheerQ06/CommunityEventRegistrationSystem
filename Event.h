/**
 * Event.h:
 * Header file for the Event class.
 * @author Shaheer Qureshi, Dylan Oliva
 */
#ifndef FINALPROJECT_EVENT_H
#define FINALPROJECT_EVENT_H

#include <string>
#include <ctime>

// Added starting time, decimal prices and date validation. IDs are managed by EventManager.
/** Stores the details of one event. */
class Event {
private:
    std::string eventName;
    std::string eventType;
    std::string eventStatus;
    std::string eventDate;
    std::string location;
    std::string eventTime;
    double standardPrice;
    int eventCapacity;
    int eventNumber;

public:
    /** Creates an empty event. */
    Event();
    /**
     * Creates an event with its details.
     * @param name Event name.
     * @param type Event category.
     * @param status Open, Closed, Cancelled or Completed.
     * @param loc Event location.
     * @param date Date in MM/DD/YYYY format.
     * @param time Starting time in HH:MM (24-hour format).
     * @param price Standard ticket price in dollars.
     * @param capacity Maximum attendees.
     * @param number Unique event ID.
     */
    Event(const std::string& name, const std::string& type, const std::string& status,
          const std::string& loc, const std::string& date, const std::string& time,
          double price, int capacity, int number);

    /** @return Event name. */
    std::string GetEventName() const;
    /** @return Event category. */
    std::string GetEventType() const;
    /** @return Current status. */
    std::string GetEventStatus() const;
    /** @return Event date. */
    std::string GetEventDate() const;
    /** @return Starting time. */
    std::string GetEventTime() const;
    /** @return Event location. */
    std::string GetEventLocation() const;
    /** @return Standard ticket price. */
    double GetEventPrice() const;
    /** @return Maximum capacity. */
    int GetEventCapacity() const;
    /** @return Unique event number. */
    int GetEventNumber() const;

    /** @return Event starting time in local system time. */
    std::time_t GetStartTime() const;
    /**
     * Checks if the event has started.
     * @param now Current time.
     * @return True at or after the start time.
     */
    bool HasStarted(std::time_t now) const;
    /**
     * Finds the number of full days before the event.
     * @param now Current time.
     * @return Full 24-hour days, or -1 after the event starts.
     */
    int DaysBeforeEvent(std::time_t now) const;
    /**
     * Checks whether the event is accepting registrations.
     * @param now Current time.
     * @return True for an open event that has not started.
     */
    bool IsOpen(std::time_t now) const;
    /** Marks the event cancelled without removing its ID. */
    void CancelEvent();
};
#endif // FINALPROJECT_EVENT_H
