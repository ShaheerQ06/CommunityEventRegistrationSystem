/**
 * Registration.cpp:
 * Implementation file for the Registration class.
 * @author Zawad Zaman
 */

#include "Registration.h"
#include <cmath>
#include <stdexcept>
using namespace std;

// Changes: Fixed the refund calculation to use the event date and time.
// Waitlisted bookings are not charged until promoted. Payment/refund amounts
// are stored for revenue reports and saving or loading. Added validation and
// rounding to cents to keep monetary calculations consistent.

/**
 * Rounds a nonnegative monetary amount to the nearest cent.
 * @param amount Monetary amount in dollars.
 * @return Rounded monetary amount in dollars.
 */
static double roundMoney(double amount) {
    double rounded = round(amount * 100.0) / 100.0;
    if (!isfinite(rounded) || amount < 0.0) {
        throw invalid_argument("Invalid monetary amount.");
    }
    return rounded;
}

/**
 * Constructor for a new registration.
 * @param registrationId_ Unique registration ID.
 * @param attendeeId_ ID of the attendee.
 * @param eventNumber_ ID of the event.
 * @param ticketPrice_ Original ticket price in dollars.
 * @param discountBasisPoints_ Discount rate in basis points.
 * @param status_ Initial registration status.
 */
Registration::Registration(int registrationId_, int attendeeId_, int eventNumber_,
                           double ticketPrice_, int discountBasisPoints_,
                           RegistrationStatus status_) {
    if (registrationId_ <= 0 || attendeeId_ <= 0 || eventNumber_ <= 0) {
        throw invalid_argument("Registration, attendee and event IDs must be positive.");
    }
    if (discountBasisPoints_ < 0 || discountBasisPoints_ > 10000) {
        throw invalid_argument("Invalid discount rate.");
    }
    if (status_ != Registered && status_ != Waitlisted && status_ != Cancelled) {
        throw invalid_argument("Invalid registration status.");
    }

    registrationId = registrationId_;
    attendeeId = attendeeId_;
    eventNumber = eventNumber_;
    ticketPrice = roundMoney(ticketPrice_);
    discountBasisPoints = discountBasisPoints_;
    status = status_;
    refundAmount = 0.0;
    // A waitlisted or cancelled booking does not receive a new charge.
    amountPaid = (status == Registered) ? calculateFinalPrice() : 0.0;
}

/**
 * Constructor for restoring a registration from saved data.
 * @param registrationId_ Unique registration ID.
 * @param attendeeId_ ID of the attendee.
 * @param eventNumber_ ID of the event.
 * @param ticketPrice_ Original ticket price in dollars.
 * @param discountBasisPoints_ Saved discount rate.
 * @param status_ Saved registration status.
 * @param amountPaid_ Original payment amount.
 * @param refundAmount_ Previously issued refund.
 */
Registration::Registration(int registrationId_, int attendeeId_, int eventNumber_,
                           double ticketPrice_, int discountBasisPoints_,
                           RegistrationStatus status_, double amountPaid_,
                           double refundAmount_)
    : Registration(registrationId_, attendeeId_, eventNumber_, ticketPrice_,
                   discountBasisPoints_, status_) {
    double paid = roundMoney(amountPaid_);
    double refunded = roundMoney(refundAmount_);
    double finalPrice = calculateFinalPrice();

    // Check saved amounts before restoring the original payment history.
    if (refunded > paid || (paid != 0.0 && paid != finalPrice) ||
        (status == Registered && (paid != finalPrice || refunded != 0.0)) ||
        (status == Waitlisted && (paid != 0.0 || refunded != 0.0))) {
        throw invalid_argument("Invalid saved payment or refund amount.");
    }
    amountPaid = paid;
    refundAmount = refunded;
}

/**
 * Returns the registration ID.
 * @return Unique registration ID.
 */
int Registration::getRegistrationId() const {
    return registrationId;
}

/**
 * Returns the attendee ID.
 * @return ID of the attendee.
 */
int Registration::getAttendeeId() const {
    return attendeeId;
}

/**
 * Returns the event number.
 * @return ID of the event.
 */
int Registration::getEventNumber() const {
    return eventNumber;
}

/**
 * Returns the ticket price before discount.
 * @return Original ticket price in dollars.
 */
double Registration::getTicketPrice() const {
    return ticketPrice;
}

/**
 * Returns the discount rate.
 * @return Discount rate in basis points.
 */
int Registration::getDiscountBasisPoints() const {
    return discountBasisPoints;
}

/**
 * Returns the booking's current status.
 * @return Registered, Waitlisted or Cancelled.
 */
RegistrationStatus Registration::getStatus() const {
    return status;
}

/**
 * Returns the amount originally charged.
 * @return Payment amount in dollars.
 */
double Registration::getAmountPaid() const {
    return amountPaid;
}

/**
 * Returns the refund already issued.
 * @return Refund amount in dollars.
 */
double Registration::getRefundAmount() const {
    return refundAmount;
}

/**
 * Calculates revenue retained from this registration.
 * @return Payment minus refund in dollars.
 */
double Registration::getNetRevenue() const {
    return roundMoney(amountPaid - refundAmount);
}

/**
 * Calculates the ticket discount in dollars.
 * @return Discount amount rounded to cents.
 */
double Registration::calculateDiscountAmount() const {
    double percentDiscount = static_cast<double>(discountBasisPoints) / 10000.0;
    return roundMoney(ticketPrice * percentDiscount);
}

/**
 * Calculates the ticket price after applying the discount.
 * @return Final price in dollars, rounded to cents.
 */
double Registration::calculateFinalPrice() const {
    return roundMoney(ticketPrice - calculateDiscountAmount());
}

/**
 * Promotes a waitlisted registration and charges the discounted ticket price.
 * @return True if promoted; otherwise false.
 */
bool Registration::promoteFromWaitlist() {
    if (status == Waitlisted) {
        amountPaid = calculateFinalPrice();
        status = Registered;
        return true;
    }
    return false;
}

/**
 * Cancels a registration and calculates its refund according to the event time.
 * @param daysBeforeEvent Number of full days before the event starts.
 * @param eventStarted Whether the event has started (including exact start).
 * @return Newly issued refund amount in dollars.
 */
double Registration::cancel(int daysBeforeEvent, bool eventStarted) {
    if (status == Cancelled) {
        return 0.0; // Prevent issuing the same refund twice.
    }

    double refund = 0.0;
    if (status == Registered && !eventStarted && daysBeforeEvent >= 0) {
        if (daysBeforeEvent >= 7) {
            refund = amountPaid; // Full refund at least seven days in advance.
        } else {
            refund = roundMoney(amountPaid * 0.50); // Half refund before start.
        }
    }
    // No refund is due after the event starts or for an uncharged waitlist entry.
    refundAmount = refund;
    status = Cancelled;
    return refund;
}
