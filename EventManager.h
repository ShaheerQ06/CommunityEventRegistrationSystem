/**
 * EventManager.h:
 * Header file for the EventManager class.
 * @author Shaheer Qureshi, Dylan Oliva
 */
#ifndef FINALPROJECT_EVENTMANAGER_H
#define FINALPROJECT_EVENTMANAGER_H
#include <string>
#include <vector>
#include "Event.h"

// Added event lookup, unique IDs, updates and cancellation. Kept the event vector.
/** Manages the list of events. */
class EventManager {
private:
    std::vector<Event> EventBook;
    int nextEventNumber;
public:
    /** Creates an empty event manager. */
    EventManager();
    /** @return True if an event was created through the menu. */
    bool CreateEvent();
    /**
     * Displays all events matching a search.
     * @param searchType 1=name, 2=category, 3=date, 4=location, 5=all.
     */
    void DisplayEvent(int searchType) const;
    /**
     * Marks an event cancelled. The registration manager handles its bookings.
     * @param eventNumber Event ID.
     * @return True if the status changed.
     */
    bool CancelEvent(int eventNumber);
    /**
     * Reads updated details from the user.
     * @param eventNumber Event ID.
     * @param registeredCount Current confirmed bookings.
     * @return True if updated.
     */
    bool UpdateEvent(int eventNumber, int registeredCount);
    /**
     * Replaces event details without changing its ID.
     * @param updated New event details.
     * @param registeredCount Current confirmed bookings.
     * @return True if the update is valid.
     */
    bool updateEvent(const Event& updated, int registeredCount);
    /**
     * Adds an event, including events restored from a file.
     * @param event Event to add.
     * @return True if the ID is valid and unique.
     */
    bool addEvent(const Event& event);
    /**
     * Finds an event by its ID.
     * @param eventNumber Event ID.
     * @return Pointer to the event, or nullptr if not found.
     */
    const Event* findEvent(int eventNumber) const;
    /** @return All events, including cancelled events. */
    const std::vector<Event>& getEvents() const;
    /** @return Next available event ID, or 0 if IDs are exhausted. */
    int getNextEventNumber() const;
};
#endif // FINALPROJECT_EVENTMANAGER_H
