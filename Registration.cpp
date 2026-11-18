/*This is the implementation file for the registration class. Created by Zawad*/
#include <iostream>
#include "Registration.h"
using namespace std;

Registration::Registration(int registrationId_, int attendeeId_,int eventNumber_,double ticketPrice_,int discountBasisPoints_, RegistrationStatus status_){
    registrationId= registrationId_;
    attendeeId=attendeeId_;                      // Setting up the constructor
    eventNumber=eventNumber_;
    ticketPrice=ticketPrice_;
    discountBasisPoints=discountBasisPoints_;
    status=status_;
};

int Registration::getRegistrationId() const{
    return registrationId;
};       // Returns this booking's unique ID.

int Registration::getAttendeeId() const{
    return attendeeId;
};           // Returns the attendee's ID.
int Registration::getEventNumber() const{
    return eventNumber;
};          // Returns the event's ID.
double Registration::getTicketPrice() const{
    return ticketPrice;
};       // Returns the original ticket price.
int Registration::getDiscountBasisPoints() const{
    return discountBasisPoints;
};  // Returns the discount rate.

RegistrationStatus Registration::getStatus() const{
    return status;
};// Returns the booking's current state

double Registration::calculateDiscountAmount() const{
    double points= static_cast<double>(discountBasisPoints);// converts the points to double from int
    double percent_discount= points/10000.0; // dividing twice by 100 converts from points to percentage, and percentage to value
    return ticketPrice*percent_discount;
}; // Calculates the money discounted.

double Registration::calculateFinalPrice() const{
    return ticketPrice-calculateDiscountAmount();
};     // Calculates the price after discount.

void Registration::markWaitlisted(){
    status= Waitlisted;
    }         ;   // Places this booking on the waitlist.
bool Registration::promoteFromWaitlist(){
    if(status==Waitlisted){
    status=Registered;
    return true;
    }
    else return false;
};          // Registers it if it was waitlisted.

double Registration::cancel(){
    if (status==Cancelled){
        return 0.0;
    }  //if someone was not registered, no refund
    double refund=0.0;
    if(status==Registered){
        refund=calculateFinalPrice();
    } // if someone was registered, will get back what that person paid.
    status=Cancelled;
    return refund;
};                    // Cancels it and returns its refund.