# Community Event Registration System

## Purpose
This project automates a community event management system to make organization and event registrations easier. It handles attendee signups, waitlists, payments, discounts, refunds, and revenue reports, while allowing each event to be customized. The main goal is to make the code error-proof against invalid inputs and smoothly connect organization signups, event registrations, and refunds

## Project Flowchart

```text
[ Start ]
    │
    ▼
[ LoadAll() - Restore saved records ]
    │
    ▼
┌──────────────────────────────► [ Main Menu ]
│                                      │
│        ┌───────────────┬─────────────┼───────────────┐
│        ▼               ▼             ▼               ▼
│  [ Manage Orgs ] [ Manage Events ] [ Manage Attendees ] [ Quit ]
│   Create/remove   Create/update     Register/remove      Option 4
│   (Organization)  (EventManager)    (Org + Manager)      (Exit)
│        │               │             │               │
│        └───────────────┴─────────────┴───────────────┘
│                                      │
│                                      ▼
│                     [ SaveAll() - Write eventmanager_data.txt ]
│                                      │
│                                      ▼
└────── No (Return to menu) ── < Quit selected? > ── Yes ──► [ End ]
```

## Project Functionality
The Community Event Registration System is a C++ program that manages multiple organizations and both free and paid events.

* **Organizations and Events:** An organization must be registered first with a name and maximum capacity. Events then register under an organization with an Event Identification Number (EIN), name and category, date and start time, location, maximum capacity, standard ticket price, and current status. Organizers can edit or cancel events, and those changes update across attendee and organization records.

[Organization.h](<Organization.h>) | [Organization.cpp](<Organization.cpp>) | [Event.h](<Event.h>) | [Event.cpp](<Event.cpp>) | [EventManager.h](<EventManager.h>) | [EventManager.cpp](<EventManager.cpp>)
* **Attendees and Discounts:** Attendees must register under an organization before signing up for events. During registration, they choose their status, which cannot be changed later to prevent unfair discounts. For paid events, the program applies only the single highest discount an attendee qualifies for and shows the price before and after the discount:
  * **Organization Members:** 20% off
  * **Senior Citizens:** 15% off
  * **Students:** 10% off
  * **Early Registration (30+ days):** 5% off
  
[Attendee.h](<Attendee.h>) | [Attendee.cpp](<Attendee.cpp>) | [Money.h](<Money.h>) | [Money.cpp](<Money.cpp>)
* **Capacity, Waitlists, and Refunds:** Events cannot go over capacity. When an event is full, extra attendees go onto a waitlist. If someone cancels, the first person on the waitlist automatically takes the open spot. Refund rules for paid events:
  * **14+ days before the event:** 100% refund
  * **7 to 13 days before the event:** 50% refund
  * **Under 7 days (or after start):** No refund
* **Management Tools:** Users can add or remove attendees, create, edit, or cancel events, and search events by name, category, date, or location. The program can also show attendee lists, waitlists, all events a person is signed up for, open spots, and total revenue.

## Program Structure

| File / Component | Role |
| :--- | :--- |
| **`main`** | Runs the menu loop (*Manage Organizations, Manage Events, Manage Attendees, Quit*) and holds the `Organization` and `EventManager` objects so data is not lost between menus. Loads saved data at startup (`LoadAll`) and saves changes after every action (`SaveAll`). |
| **`Organization.cpp`** | Manages organizations (name, capacity, and linked event EINs) and the master list of all attendees (`People`). Creates/deletes organizations, registers new attendees, and links event EINs to organizations. Saves and loads before events so the attendee list is ready first. |
| **`Attendee.cpp`** | Stores one person's name, organization, active status, and locked discount status. Finds the single highest discount the person qualifies for (measured in basis points, where 100 equals 1%). |
| **`Event.cpp`** | Stores one event's details along with its registered list and waitlist. Enforces capacity limits and automatically moves the first person from the waitlist into an open spot when a registered attendee is removed. |
| **`Money.cpp`** | Handles all financial tasks: calculates discounted prices, records payments, tracks total money collected and refunded, and prints overall revenue reports. Deletes payment records upon refund so no one can be refunded twice, and saves/loads all payment records. |
| **`EventManager.cpp`** | Acts as the core of the system, holding all events (`EventBook`) and the `Money` object (`Ledger`). Handles creating, editing, deleting, and searching events, registering attendees, managing waitlists and refunds, checking open spots, and completely removing an attendee from the system. |

## How It Fits Together
`main` runs the menus and calls `Organization` and `EventManager`. `Organization` owns the organizations and master attendee list, while `EventManager` owns the events and the `Ledger`. When someone registers for an event, `Attendee` provides the discount, `Money` calculates and records the payment, `Event` adds the person, and `EventManager` coordinates all three.

## Heads Up!
* Events cannot be made before an Organization.
* The highest discount is always applied.
* Refunds depend on how early the attendee cancels.
* The program never reads the computer's clock, so refunds require the user to enter how many days are left until the event.
* **Side Notes:**
  * `Organization` stores the event's EIN, not the event itself.
  * Registering an attendee inside an organization automatically sets them as an organization member.

