/*this is the header file for the registration class. Created by Zawad*/
#include <iostream>
using namespace std;
#ifndef REGISTRATION_H
#define REGISTRATION_H


enum  RegistrationStatus {    Registered,  Waitlisted, Cancelled }; // This enum contains the registration status of an attendee.

class Registration {
private:
    int registrationId;                 // Unique ID for this booking.
    int attendeeId;                      // ID of the attendee who booked.
    int eventNumber;                    // ID of the event being booked.
    double ticketPrice;                  // Original price before the discount.
    int discountBasisPoints;             // Discount rate: 1000 means 10%.
    RegistrationStatus status;            // Current state of this booking.
public:
    Registration(int registrationId_, int attendeeId_,int eventNumber_,double ticketPrice_,int discountBasisPoints_, RegistrationStatus status_);
    // Creates a booking with its attendee, event, price, discount, and status.
    int getRegistrationId() const;       // Returns this booking's unique ID.
    int getAttendeeId() const;           // Returns the attendee's ID.
    int getEventNumber() const;          // Returns the event's ID.
    double getTicketPrice() const;       // Returns the original ticket price.
    int getDiscountBasisPoints() const;  // Returns the discount rate.
    RegistrationStatus getStatus() const;// Returns the booking's current state
    double calculateDiscountAmount() const; // Calculates the money discounted.
    double calculateFinalPrice() const;     // Calculates the price after discount.
    void markWaitlisted();              // Places this booking on the waitlist.
    bool promoteFromWaitlist();          // Registers it if it was waitlisted.
    double cancel();                    // Cancels it and returns its refund.
};

#endif // REGISTRATION_H