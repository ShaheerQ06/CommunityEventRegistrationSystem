/**
*Attendee.cpp:
*Implementation file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#include <iostream>
#include "Attendee.h"

using namespace std;

Attendee::Attendee(const string& attendeeName, bool student, bool senior, bool member, const string& organizationName) {
    //attendeeId = id;
    name = attendeeName;
    isStudent = student;
    isSenior = senior;
    isMember = member;
    isActive = true;
    orgName = organizationName;
};

string Attendee::getName() const {
    return name; // returns attendee's name
};

bool Attendee::getIsActive() const {
    return isActive; //tells if the attendee is still active or not
};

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
};

void Attendee::deactivate() {
    isActive = false;   //deactivates an attendee's account
};

string Attendee::getAttendeeName() {
    return name;
}
void Attendee::SaveToFile(ostream& out) const {
    out << name << "\n";
    out << orgName << "\n";
    out << isStudent << " " << isSenior << " " << isMember << " " << isActive << "\n";
}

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
