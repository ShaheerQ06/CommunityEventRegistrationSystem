/**
 * DataIO.h:
 * Header file for saving and loading program data.
 * @author Zawad Zaman
 */
#ifndef DATAIO_H
#define DATAIO_H

#include "EventManager.h"
#include "Organization.h"

bool ReadInput(int& number);

bool SaveData(const Organization& Org, const EventManager& Events);
bool LoadData(Organization& Org, EventManager& Events);

#endif
