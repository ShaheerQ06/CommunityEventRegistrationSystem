/**
*Money.cpp:
*Header file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#include "Money.h"
#include <iostream>
#include <iomanip>
using namespace std;

/**
 * Calculates the price after a discount.
 * @param price       the original price
 * @param discountBps the discount in basis points (100 = 1%)
 * @return the price after the discount
 */
double Money::CalculatePrice(int price, int discountBps) {
   return price * (1.0 - discountBps / 10000.0);      // 2000 basis points = 20% off
}
/**
 * Records a payment and adds it to the total collected.
 * @param name     the attendee who paid
 * @param eventEIN the EIN of the event they paid for
 * @param amount   the amount paid
 */
void Money::RecordPayment(const string& name, int eventEIN, double amount) {
   Payment p;
   p.name = name;
   p.eventEIN = eventEIN;
   p.amount = amount;
   payments.push_back(p);
   totalCollected += amount;
}
/**
 * Refunds an attendee's payment for an event, based on how early they cancel.
 * 14+ days before: full refund. 7-13 days: half. Under 7 days: nothing.
 * The payment is removed so it can't be refunded twice.
 * @param name       the attendee being refunded
 * @param eventEIN   the EIN of the event
 * @param daysBefore how many days before the event the cancellation is
 * @return the refund amount, or 0 if no payment was found
 */
double Money::ProcessRefund(const string& name, int eventEIN, int daysBefore) {
   for (auto i = payments.begin(); i != payments.end(); ++i) {
       if (i->name == name && i->eventEIN == eventEIN) {
           // ---- refund policy: change these to match your assignment ----
           double percent = 0;
           if (daysBefore >= 14) percent = 1.0;        // 14+ days: full refund
           else if (daysBefore >= 7) percent = 0.5;    // 7-13 days: half back
           // under 7 days: nothing back


           double refund = i->amount * percent;
           totalRefunded += refund;
           payments.erase(i);                          // so it can't be refunded twice
           return refund;
       }
   }
   return 0;                                           // no payment found
}
/**
 * Gets the total revenue.
 * @return the total collected minus the total refunded
 */
double Money::GetTotalRevenue() {
   return totalCollected - totalRefunded;
}
/**
 * Prints the revenue report: total collected, total refunded and total
 * revenue, each shown with two decimal places.
 */
void Money::DisplayRevenue() {
   cout << fixed << setprecision(2);
   cout << "\nRevenue Report: " << endl;
   cout << "Collected: $" << totalCollected << endl;
   cout << "Refunded:  $" << totalRefunded << endl;
   cout << "Total revenue: $" << GetTotalRevenue() << endl;
}
/**
 * Writes the totals and all unrefunded payments to the save file.
 * @param out the open save file
 */
void Money::SaveToFile(ostream& out) {
   out << fixed << setprecision(2); //what setprecision does is it only shows the amount of digits we show it. Here we only want it too show two digits.
   out << totalCollected << " " << totalRefunded << " " << payments.size() << "\n";
   for (const Payment& p : payments) {
       out << p.name << "\n";
       out << p.eventEIN << " " << p.amount << "\n";
   }
}
/**
 * Reads the totals and payments back from the save file, replacing
 * whatever is stored now. Must read in the same order SaveToFile wrote.
 * @param in the open save file
 */
void Money::LoadFromFile(istream& in) {
   payments.clear();
   int count;
   in >> totalCollected >> totalRefunded >> count;
   in.ignore();
   for (int i = 0; i < count; i++) {
       Payment p;
       getline(in, p.name);
       in >> p.eventEIN >> p.amount;
       in.ignore();
       payments.push_back(p);
   }
}

