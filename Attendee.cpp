/**
*Attendee.cpp:
*Implementation file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#include <iostream>
#include "Attendee.h"
using namespace std;
/**
 * Constructor. Creates an attendee and sets their information.
 * New attendees always start out active.
 *
 * @param attendeeName     the attendee's name
 * @param student          true if eligible for the student discount
 * @param senior           true if eligible for the senior discount
 * @param member           true if a member of the organization
 * @param organizationName the name of the organization they belong to
 */
Attendee::Attendee(const string& attendeeName, bool student, bool senior, bool member, const string& organizationName) {
   //attendeeId = id;
   name = attendeeName;
   isStudent = student;
   isSenior = senior;
   isMember = member;
   isActive = true;
   orgName = organizationName;
}
/**
 * Gets the attendee's name. The name is how the rest of the program
 * identifies an attendee.
 *
 * @return the attendee's name
 */
string Attendee::getName() const {
   return name; // returns attendee's name
}
/**
 * Tells whether the attendee is still active.
 *
 * @return true if active, false if the attendee has been deactivated
 */
bool Attendee::getIsActive() const {
   return isActive; //tells if the attendee is still active or not
}
/**
 * Finds the biggest discount this attendee qualifies for, in basis points
 * (100 basis points = 1%, so 1500 = 15% off).
 *
 * Discounts:  student = 1000, senior = 1500, organization member = 2000,
 *             early registration (at least 30 days before the event) = 500.
 * Only the highest one is returned, not a combined discount.
 *
 * @param daysBeforeEvent how many days before the event the attendee is registering
 * @return the highest eligible discount in basis points, or 0 if none apply
 */
int Attendee::getHighestDiscountBasisPoints(int daysBeforeEvent) const {// this finds out how much discount an attendee is eligible for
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
   if (isMember) {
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
/**
 * Marks the attendee as inactive. The attendee is kept in the system, so
 * their booking history is preserved.
 */
void Attendee::deactivate() {
   isActive = false;   //deactivates an attendee's account
}
/**
 * Gets the attendee's name. Does the same thing as getName(), but is not
 * const, so it can't be used on a const Attendee.
 *
 * @return the attendee's name
 */
string Attendee::getAttendeeName() {
   return name;
}
/**
 * Writes this attendee to the save file as one record: the name on one line,
 * the organization name on the next, then the four flags
 * (student, senior, member, active) on a third line as 0 or 1.
 *
 * @param out the output stream (the open save file)
 */
void Attendee::SaveToFile(ostream& out) const {
   out << name << "\n";
   out << orgName << "\n";
   out << isStudent << " " << isSenior << " " << isMember << " " << isActive << "\n";
}
/**
 * Reads one attendee record from the save file and builds an Attendee from it.
 * Must read in the same order that SaveToFile wrote. Attendees saved as
 * inactive are deactivated again after being rebuilt.
 *
 * @param in the input stream (the open save file)
 * @return the Attendee that was read
 */
Attendee Attendee::LoadFromFile(istream& in) {
   string name, org;
   bool student, senior, member, active;
   getline(in, name);
   getline(in, org);
   in >> student >> senior >> member >> active;
   in.ignore();                              // newline after the flags line
   Attendee a(name, student, senior, member, org);
   if (!active) {
       a.deactivate();                       // restore inactive attendees
   }
   return a;
}

