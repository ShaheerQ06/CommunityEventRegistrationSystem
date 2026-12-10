/**
 * DataIO.h: Functions for saving and loading the project.
 * @author Zawad Zaman
 */
#ifndef DATAIO_H
#define DATAIO_H

#include "EventManager.h"
#include "Organization.h"

bool SaveData(const Organization& Org, const EventManager& Events);
bool LoadData(Organization& Org, EventManager& Events);

#endif
