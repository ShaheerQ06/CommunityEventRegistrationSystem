/**
 * Attendee.cpp:
 * Implementation file for the Attendee class.
 * @author Zawad Zaman
 */

#include "Attendee.h"
using namespace std;

// Changes: Implemented the three new getters for saving/loading, added
// documentation comments, and removed unnecessary includes and semicolons.
// The original highest-discount logic has been preserved.

/**
 * Constructor for the Attendee class.
 * @param id The attendee's unique identification number.
 * @param attendeeName The name of the attendee.
 * @param student Whether the attendee is a student.
 * @param senior Whether the attendee is a senior citizen.
 * @param member Whether the attendee is an organization member.
 * @param activate Whether the attendee's account is active.
 */
Attendee::Attendee(int id, const string& attendeeName, bool student,
                   bool senior, bool member, bool activate) {
    attendeeId = id;
    name = attendeeName;
    isStudent = student;
    isSenior = senior;
    isMember = member;
    isActive = activate;
}

/**
 * Returns the attendee's identification number.
 * @return The attendee's ID.
 */
int Attendee::getId() const {
    return attendeeId;
}

/**
 * Returns the attendee's name.
 * @return The name of the attendee.
 */
string Attendee::getName() const {
    return name;
}

/**
 * Checks student discount eligibility.
 * @return True if the attendee is a student.
 */
bool Attendee::getIsStudent() const {
    return isStudent;
}

/**
 * Checks senior discount eligibility.
 * @return True if the attendee is a senior citizen.
 */
bool Attendee::getIsSenior() const {
    return isSenior;
}

/**
 * Checks organization membership.
 * @return True if the attendee is an organization member.
 */
bool Attendee::getIsMember() const {
    return isMember;
}

/**
 * Checks whether the attendee is active.
 * @return True if the attendee's account is active.
 */
bool Attendee::getIsActive() const {
    return isActive;
}

/**
 * Finds the highest eligible discount without combining discounts.
 * @param daysBeforeEvent Number of full days before the event starts.
 * @return Highest eligible discount in basis points (1000 means 10%).
 */
int Attendee::getHighestDiscountBasisPoints(int daysBeforeEvent) const {
    // Senior, student, member and early registration discounts, respectively.
    int points[4] = {0};

    if (isSenior) {
        points[0] = 1500;
    }
    if (isStudent) {
        points[1] = 1000;
    }
    if (isMember) {
        points[2] = 2000;
    }
    if (daysBeforeEvent >= 30) {
        points[3] = 500;
    }

    int maxPoints = 0;
    for (int i = 0; i < 4; i++) {
        if (points[i] > maxPoints) {
            maxPoints = points[i];
        }
    }
    return maxPoints;
}

/**
 * Deactivates the attendee without deleting their registration history.
 */
void Attendee::deactivate() {
    isActive = false;
}
