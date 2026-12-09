/**
 * Registration.h:
 * Header file for the Registration class.
 * @author Zawad Zaman
 */

#ifndef REGISTRATION_H
#define REGISTRATION_H

// Changes: Added payment and refund records, a constructor for loading saved
// registrations, and a cancellation function that follows the refund rules.
// The initial status now determines whether a booking is waitlisted; the old
// markWaitlisted function was removed to prevent confirmed bookings from being
// moved back to the waitlist and losing their payment history.

/**
 * Represents the current status of an event registration.
 */
enum RegistrationStatus { Registered, Waitlisted, Cancelled };

/**
 * Stores a booking, its discounted ticket price and its payment history.
 */
class Registration {
private:
    int registrationId;          // Unique ID for this booking.
    int attendeeId;              // ID of the attendee.
    int eventNumber;             // ID of the event.
    double ticketPrice;          // Original ticket price in dollars.
    int discountBasisPoints;     // Discount rate: 1000 means 10%.
    RegistrationStatus status;   // Current registration status.
    double amountPaid;           // Amount charged for the booking.
    double refundAmount;         // Amount refunded after cancellation.

public:
    /**
     * Constructor for a new registration.
     * @param registrationId_ Unique registration ID.
     * @param attendeeId_ ID of the attendee.
     * @param eventNumber_ ID of the event.
     * @param ticketPrice_ Original ticket price in dollars.
     * @param discountBasisPoints_ Highest eligible discount in basis points.
     * @param status_ Initial registration status.
     */
    Registration(int registrationId_, int attendeeId_, int eventNumber_,
                 double ticketPrice_, int discountBasisPoints_,
                 RegistrationStatus status_);

    /**
     * Constructor for restoring a saved registration and its payment history.
     * @param registrationId_ Unique registration ID.
     * @param attendeeId_ ID of the attendee.
     * @param eventNumber_ ID of the event.
     * @param ticketPrice_ Original ticket price in dollars.
     * @param discountBasisPoints_ Discount in basis points.
     * @param status_ Saved registration status.
     * @param amountPaid_ Amount originally charged.
     * @param refundAmount_ Amount already refunded.
     */
    Registration(int registrationId_, int attendeeId_, int eventNumber_,
                 double ticketPrice_, int discountBasisPoints_,
                 RegistrationStatus status_, double amountPaid_,
                 double refundAmount_);

    /**
     * Returns the registration ID.
     * @return Unique registration ID.
     */
    int getRegistrationId() const;
    /**
     * Returns the attendee ID.
     * @return ID of the attendee.
     */
    int getAttendeeId() const;
    /**
     * Returns the event number.
     * @return ID of the event.
     */
    int getEventNumber() const;
    /**
     * Returns the original price.
     * @return Ticket price before discount.
     */
    double getTicketPrice() const;
    /**
     * Returns the discount rate.
     * @return Discount in basis points.
     */
    int getDiscountBasisPoints() const;
    /**
     * Returns the current registration status.
     * @return Registered, Waitlisted or Cancelled.
     */
    RegistrationStatus getStatus() const;
    /**
     * Returns the amount originally charged.
     * @return Payment amount in dollars.
     */
    double getAmountPaid() const;
    /**
     * Returns the amount already refunded.
     * @return Refund amount in dollars.
     */
    double getRefundAmount() const;
    /**
     * Calculates revenue retained from this registration.
     * @return Payment minus refund in dollars.
     */
    double getNetRevenue() const;
    /**
     * Calculates the ticket discount.
     * @return Discount amount in dollars, rounded to cents.
     */
    double calculateDiscountAmount() const;
    /**
     * Calculates the discounted ticket price.
     * @return Final ticket price in dollars.
     */
    double calculateFinalPrice() const;
    /**
     * Confirms a waitlisted booking and records its payment.
     * @return True if the booking was promoted; otherwise false.
     */
    bool promoteFromWaitlist();
    /**
     * Cancels a booking and records the applicable refund.
     * @param daysBeforeEvent Number of full days before the event starts.
     * @param eventStarted Whether the event has started (including exact start).
     * @return Newly issued refund in dollars, or zero if none is due.
     */
    double cancel(int daysBeforeEvent, bool eventStarted);
};

#endif // REGISTRATION_H
