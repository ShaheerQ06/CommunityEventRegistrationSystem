
#ifndef ATTENDEE_H
#define ATTENDEE_H

#include <iostream>
#include <string>

using namespace std;





class Attendee {
private:
    int attendeeId;      // Unique ID for this person
    string name;   // Attendee's name
    bool isStudent;     // True if eligible for the student discount
    bool isSenior;      // True if eligible for the senior discount
    bool isMember;      // True if a member of the event organization
    bool isActive;      // False if the attendee has been deactivated
    string orgName;



public:
    Attendee(const string& attendeeName, bool student, bool senior, bool member, string& organizationName); // Creates an attendee and sets their information.
    int getId() const; // Returns this attendee's ID.
    string getName() const;    // Returns this attendee's name.
    bool getIsActive() const;    // Returns whether the attendee is active.
    int getHighestDiscountBasisPoints(int daysBeforeEvent) const; // Returns their highest eligible discount:
    void deactivate(); // Marks the attendee inactive while preserving their booking history.
};


#endif

