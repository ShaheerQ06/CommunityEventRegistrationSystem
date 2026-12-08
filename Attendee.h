/**
 * Attendee.h:
 * Header file for the Attendee class in the Community Event Registration System.
 * @author Zawad Zaman
 */

#ifndef ATTENDEE_H
#define ATTENDEE_H

#include <string>

// Changes: Added documentation comments, moved the include guard above the
// include, removed unused headers and avoided using namespace std in the header.
// Added getters for all discount eligibility attributes so that attendee
// information can be saved and restored without losing discount eligibility.

/**
 * Represents a person registered with the organization.
 */
class Attendee {
private:
    int attendeeId;      // Unique ID for this person
    std::string name;    // Attendee's name
    bool isStudent;      // True if eligible for the student discount
    bool isSenior;       // True if eligible for the senior discount
    bool isMember;       // True if a member of the organization
    bool isActive;       // False if the attendee has been deactivated

public:
    /**
     * Constructor for the Attendee class.
     * @param id The unique identification number of the attendee.
     * @param attendeeName The name of the attendee.
     * @param student Whether the attendee is a student.
     * @param senior Whether the attendee is a senior citizen.
     * @param member Whether the attendee is an organization member.
     * @param activate Whether the attendee's account is active.
     */
    Attendee(int id, const std::string& attendeeName, bool student,
             bool senior, bool member, bool activate);

    /**
     * Returns the attendee's unique identification number.
     * @return The attendee's ID.
     */
    int getId() const;

    /**
     * Returns the attendee's name.
     * @return The name of the attendee.
     */
    std::string getName() const;

    // New getters: Required to preserve eligibility when saving program state.
    /**
     * Determines whether the attendee is a student.
     * @return True if the attendee is a student; otherwise false.
     */
    bool getIsStudent() const;

    /**
     * Determines whether the attendee is a senior citizen.
     * @return True if the attendee is a senior citizen; otherwise false.
     */
    bool getIsSenior() const;

    /**
     * Determines whether the attendee is an organization member.
     * @return True if the attendee is a member; otherwise false.
     */
    bool getIsMember() const;

    /**
     * Determines whether the attendee's account is active.
     * @return True if the account is active; otherwise false.
     */
    bool getIsActive() const;

    /**
     * Determines the highest discount for which the attendee qualifies.
     * Student: 10%, senior: 15%, organization member: 20%, and early
     * registration at least 30 days in advance: 5%.
     * Only the highest eligible discount is applied.
     * @param daysBeforeEvent The number of days before the event starts.
     * @return The highest eligible discount in basis points (1000 means 10%).
     */
    int getHighestDiscountBasisPoints(int daysBeforeEvent) const;

    /**
     * Deactivates the attendee's account while preserving booking history.
     */
    void deactivate();
};

#endif // ATTENDEE_H
