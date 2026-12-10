/**
*Money.h:
*Header file for the Money class.
*
*@author Shaheer Qureshi, Dylan Oliva, Zawad Zaman
*/

#ifndef FINALPROJECT_MONEY_H
#define FINALPROJECT_MONEY_H
#include <string>
#include <vector>
#include <iostream>
using namespace std;

struct Payment {
    string name;
    int eventEIN;
    double amount;
    double refund;
    bool cancelled;
};

class Money {
private:
    vector<Payment> payments;      // payments that have not been refunded yet
    double totalCollected = 0;
    double totalRefunded = 0;

public:
    double CalculatePrice(int price, int discountBps);                         // price after discount
    void RecordPayment(const string& name, int eventEIN, double amount);       // attendee paid
    double ProcessRefund(const string& name, int eventEIN, int daysBefore);    // returns the refund
    double GetTotalRevenue();
    double GetEventRevenue(int ein) const;
    void RefundEvent(int ein);                                                  // collected - refunded
    void DisplayRevenue();

    void SaveToFile(ostream& out) const;
    bool LoadFromFile(istream& in);
};

#endif //FINALPROJECT_MONEY_H