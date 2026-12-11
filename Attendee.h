/**
*Attendee.h:
*Header file for the Attendee class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#ifndef ATTENDEE_H
#define ATTENDEE_H
#include <iostream>
#include <string>
using namespace std;
/**
 * Represents a person registered with an organization.
 * Stores name, organization, discount eligibility and active status.
 */
class Attendee {
private:
    int attendeeId;      // Reserved ID field; attendees are currently identified by name
    string name;   // Attendee's name
    bool isStudent;     // True if eligible for the student discount
    bool isSenior;      // True if eligible for the senior discount
    bool isMember;      // True if a member of the event organization
    bool isActive;      // False if the attendee has been deactivated
    string orgName;
public:
    Attendee(const string& attendeeName, bool student, bool senior, bool member, const string& organizationName); // Creates an attendee and sets their information.
    void SaveToFile(ostream& out) const;
    static Attendee LoadFromFile(istream& in);   // static: builds and returns a new Attendee
    string getName() const;    // Returns this attendee's name.
    bool getIsActive() const;    // Returns whether the attendee is active.
    int getHighestDiscountBasisPoints(int daysBeforeEvent) const; // Returns their highest eligible discount:
    void deactivate(); // Marks the attendee inactive while preserving their booking history.
    string getAttendeeName();
};


#endif



