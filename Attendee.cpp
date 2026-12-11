/**
*Attendee.cpp:
*Implementation file for the Attendee class.
*
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/
#include <iostream>
#include "Attendee.h"
using namespace std;

/** Creates an attendee.
 * @param attendeeName Name of the attendee.
 * @param student Student eligibility.
 * @param senior Senior eligibility.
 * @param member Membership eligibility.
 * @param organizationName Organization name.
 */
Attendee::Attendee(const string& attendeeName, bool student, bool senior, bool member, const string& organizationName) {
    name = attendeeName;
    isStudent = student;
    isSenior = senior;
    isMember = member;
    isActive = true;
    orgName = organizationName;
}

/** Returns the attendee name. */
string Attendee::getName() const {
    return name; // returns attendee's name
}

/** Returns the active status. */
bool Attendee::getIsActive() const {
    return isActive; //tells if the attendee is still active or not
}

/** Finds the highest discount.
 * @param daysBeforeEvent Days before the event.
 * @param eventOrg Organization hosting the event.
 * @return Discount in basis points.
 */
int Attendee::getHighestDiscountBasisPoints(int daysBeforeEvent, const string& eventOrg) const {// this finds out how much discount an attendee is eligible for
    //Discount points:  student = 1000, senior = 1500, organization member = 2000,
    //early registration (at least 30 days) = 500.
    // Returns only the highest discount, not a combined discount.
    // points[0]=Senior, points[1] =student,  points[2]=organization  member
    int points[4] = {0};

    if (isSenior) {
        points[0] = 1500;
    }
    if (isStudent) {
        points[1] = 1000;
    }
    if (isMember && orgName == eventOrg) {
        points[2] = 2000;
    }
    if (daysBeforeEvent >= 30) {
        points[3] = 500;
    }
    int max_points = 0; // only the highest discount is counted
    for (int i = 0; i < 4; i++) {
        if (points[i] > max_points) {
            max_points = points[i];
        }
    }

    return max_points;
}

/** Marks the attendee inactive. */
void Attendee::deactivate() {
    isActive = false;   //deactivates an attendee's account
}

/** Returns the attendee name. */
string Attendee::getAttendeeName() {
    return name;
}

// Moved function definitions from the header - Zawad
/** Returns the organization name. */
string Attendee::getOrganizationName() const {
    return orgName;
}

/** Default constructor used when loading an attendee. */
Attendee::Attendee() {
    name = "";
    orgName = "";
    isStudent = false;
    isSenior = false;
    isMember = false;
    isActive = true;
}
