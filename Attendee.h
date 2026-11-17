/*This is the header file for the Attendee class. Created by Zawad*/

#include <iostream>
#include <string>
using namespace std;

#ifndef ATTENDEE_H
#define ATTENDEE_H


class Attendee {
private:
    int attendeeId;      // Unique ID for this person
    string name;   // Attendee's name
    bool isStudent;     // True if eligible for the student discount
    bool isSenior;      // True if eligible for the senior discount
    bool isMember;      // True if a member of the event organization
    bool isActive;      // False if the attendee has been deactivated

public:
    Attendee(int id, const string& attendeeName, bool student, bool senior, bool member, bool activate); // Creates an attendee and sets their information.
    int getId() const; // Returns this attendee's ID.
    string getName() const;    // Returns this attendee's name.
    bool getIsActive() const;    // Returns whether the attendee is active.
    int getHighestDiscountBasisPoints(int daysBeforeEvent) const; // Returns their highest eligible discount:
    void deactivate(); // Marks the attendee inactive while preserving their booking history.
};

#endif