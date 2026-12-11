/**
 * DataIO.h:
 * Header file for saving and loading program data.
 * @author Zawad Zaman
 */
#ifndef DATAIO_H
#define DATAIO_H

#include "EventManager.h"
#include "Organization.h"

/** Reads a menu choice. */
bool ReadInput(int& number);

/** Saves all program records. */
bool SaveData(const Organization& Org, const EventManager& Events);
/** Restores saved records. */
bool LoadData(Organization& Org, EventManager& Events);

#endif
