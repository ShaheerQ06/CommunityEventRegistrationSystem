/**
*Money.h:
*Header file for the Money class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#ifndef FINALPROJECT_MONEY_H
#define FINALPROJECT_MONEY_H
#include <string>
#include <vector>
#include <iostream>
using namespace std;
/** Represents an unrefunded payment for a specific event. */
struct Payment {
    string name;
    int eventEIN;
    double amount;
};
/**
 * Calculates discounted prices, records payments and processes refunds.
 * Maintains collected and refunded totals for the system.
 */
class Money {
private:
    vector<Payment> payments;      // payments that have not been refunded yet
    double totalCollected = 0;
    double totalRefunded = 0;
public:
    double CalculatePrice(int price, int discountBps);                         // price after discount
    void RecordPayment(const string& name, int eventEIN, double amount);       // attendee paid
    double ProcessRefund(const string& name, int eventEIN, int daysBefore);    // returns the refund
    double GetTotalRevenue();                                                  // collected - refunded
    void DisplayRevenue();

    void SaveToFile(ostream& out);
    void LoadFromFile(istream& in);
};


#endif //FINALPROJECT_MONEY_H

