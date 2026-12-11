/**
*Money.cpp:
*Implementation file for the Money class.
*
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/
#include "Money.h"
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;


/** Initializes the payment totals. */
Money::Money() {
    totalCollected = 0;
    totalRefunded = 0;
}

/** Calculates the discounted price.
 * @param price Standard ticket price.
 * @param discountBps Discount in basis points.
 * @return Final ticket price.
 */
double Money::CalculatePrice(int price, int discountBps) {
    return round(price * (1.0 - discountBps / 10000.0) * 100) / 100.0;      // 2000 basis points = 20% off
}

/** Records a ticket payment. */
void Money::RecordPayment(const string& name, int eventEIN, double amount) {
    Payment p;
    p.name = name;
    p.eventEIN = eventEIN;
    p.amount = amount;
    p.refund = 0;
    p.cancelled = false;
    payments.push_back(p);
    totalCollected += amount;
}

/** Calculates and records a cancellation refund.
 * @param name Attendee name.
 * @param eventEIN Event number.
 * @param daysBefore Days before the event (-1 if started).
 * @return Refund amount.
 */
double Money::ProcessRefund(const string& name, int eventEIN, int daysBefore) {
    for (auto i = payments.begin(); i != payments.end(); ++i) {
        if (i->name == name && i->eventEIN == eventEIN && !i->cancelled) {
            // Refund rules from the assignment - Zawad
            double percent = 0;
            if (daysBefore >= 7) percent = 1.0;
            else if (daysBefore >= 0) percent = 0.5;
            double refund = round(i->amount * percent * 100) / 100.0;
            i->refund = refund;
            i->cancelled = true;
            totalRefunded += refund;
            return refund;
        }
    }
    return 0;                                           // no payment found
}

/** Returns net revenue. */
double Money::GetTotalRevenue() {
    return totalCollected - totalRefunded;
}

/** Displays collected revenue and refunds. */
void Money::DisplayRevenue() {
    cout << fixed << setprecision(2);
    cout << "\nRevenue Report: " << endl;
    cout << "Collected: $" << totalCollected << endl;
    cout << "Refunded:  $" << totalRefunded << endl;
    cout << "Total revenue: $" << GetTotalRevenue() << endl;
}
/** Returns net revenue for one event, including retained cancellation fees. */
double Money::GetEventRevenue(int ein) const {
    double total = 0;
    for (size_t i = 0; i < payments.size(); i++) {
        if (payments[i].eventEIN == ein)
            total += payments[i].amount - payments[i].refund;
    }
    return total;
}

/** Refunds confirmed payments when the organizer cancels an event. */
void Money::RefundEvent(int ein) {
    for (size_t i = 0; i < payments.size(); i++) {
        if (payments[i].eventEIN == ein && !payments[i].cancelled) {
            payments[i].refund = payments[i].amount;
            payments[i].cancelled = true;
            totalRefunded += payments[i].refund;
        }
    }
}

/** Saves the payment history. */
void Money::SaveToFile(ostream& out) const {
    out << "Payments: " << payments.size() << endl;
    for (size_t i = 0; i < payments.size(); i++) {
        out << "Name: " << payments[i].name << endl;
        out << "Event: " << payments[i].eventEIN << endl;
        out << "Paid: " << fixed << setprecision(2) << payments[i].amount << endl;
        out << "Refund: " << payments[i].refund << endl;
        out << "Cancelled: ";
        if (payments[i].cancelled) out << "Yes" << endl;
        else out << "No" << endl;
    }
}

/** Restores payments and recalculates totals. */
bool Money::LoadFromFile(istream& in) {
    int count;
    string label, rest;
    if (!(in >> label >> count) || label != "Payments:" || count < 0) return false;
    getline(in, rest);
    payments.clear();
    totalCollected = 0;
    totalRefunded = 0;
    for (int i = 0; i < count; i++) {
        Payment p;
        getline(in, label, ' ');
        if (label != "Name:") return false;
        getline(in, p.name);
        if (!(in >> label >> p.eventEIN) || label != "Event:") return false;
        if (!(in >> label >> p.amount) || label != "Paid:") return false;
        if (!(in >> label >> p.refund) || label != "Refund:") return false;
        string status;
        if (!(in >> label >> status) || label != "Cancelled:") return false;
        if (status == "Yes") p.cancelled = true;
        else if (status == "No") p.cancelled = false;
        else return false;
        getline(in, rest);
        if (!in || p.eventEIN <= 0 || p.amount < 0 || p.refund < 0 || p.refund > p.amount) return false;
        if (!p.cancelled && p.refund != 0) return false;
        payments.push_back(p);
        totalCollected += p.amount;
        totalRefunded += p.refund;
    }
    return true;
}
