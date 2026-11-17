/* This is the implementation file for the Attendee class. Created by Zawad*/
#include <iostream>
#include "Attendee.h"
using namespace std;

Attendee::Attendee(int id, const string& attendeeName, bool student, bool senior, bool member, bool activate) {
    attendeeId = id;
    name = attendeeName;
    isStudent = student;
    isSenior = senior;
    isMember = member;
    isActive = activate;
};

int Attendee::getId() const {
    return attendeeId;
};

string Attendee::getName() const {
    return name;
};


bool Attendee::getIsActive() const {
    return isActive;
};

int Attendee::getHighestDiscountBasisPoints(int daysBeforeEvent) const {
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

    int max_points = 0;
    for (int i = 0; i < 4; i++) {
        if (points[i] > max_points) {
            max_points = points[i];
        }
    }

    return max_points;
};

void Attendee::deactivate() {
    isActive = false;
};