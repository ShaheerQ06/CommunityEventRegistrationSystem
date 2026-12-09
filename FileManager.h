/**
 * FileManager.h:
 * Header file for saving and loading program data.
 * @author Final Project Team
 */
#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H
#include "AttendeeManager.h"
#include "EventManager.h"
#include "Organization.h"
#include "RegistrationManager.h"
#include <string>

/** Stores and restores the complete program state. */
class FileManager {
private:
    std::string fileName;
public:
    /**
     * Sets the data file location.
     * @param path File to save and load.
     */
    explicit FileManager(const std::string& path = "event_data.txt");
    /**
     * Saves all records to disk.
     * @param attendees Attendee records.
     * @param events Event records.
     * @param registrations Booking records.
     * @param organizations Organization records.
     * @return True if saved successfully.
     */
    bool saveData(const AttendeeManager& attendees, const EventManager& events,
                  const RegistrationManager& registrations, const Organization& organizations) const;
    /**
     * Loads records, or starts empty if the file does not exist.
     * @param attendees Attendee manager.
     * @param events Event manager.
     * @param registrations Registration manager.
     * @param organizations Organization list.
     * @return False if the file cannot be read or contains invalid data.
     */
    bool loadData(AttendeeManager& attendees, EventManager& events,
                  RegistrationManager& registrations, Organization& organizations) const;
};
#endif
