/**
*Money.cpp:
*Implementation file for the EventManager class.
*
*@author Shaheer Qureshi, Dylan Oliva
*/
#include "Money.h"
#include <iostream>
#include <iomanip>
using namespace std;

double Money::CalculatePrice(int price, int discountBps) {
    return price * (1.0 - discountBps / 10000.0);      // 2000 basis points = 20% off
}

void Money::RecordPayment(const string& name, int eventEIN, double amount) {
    Payment p;
    p.name = name;
    p.eventEIN = eventEIN;
    p.amount = amount;
    payments.push_back(p);
    totalCollected += amount;
}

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

double Money::GetTotalRevenue() {
    return totalCollected - totalRefunded;
}

void Money::DisplayRevenue() {
    cout << fixed << setprecision(2);
    cout << "\nRevenue Report: " << endl;
    cout << "Collected: $" << totalCollected << endl;
    cout << "Refunded:  $" << totalRefunded << endl;
    cout << "Total revenue: $" << GetTotalRevenue() << endl;
}
void Money::SaveToFile(ostream& out) {
    out << fixed << setprecision(2); //what setprecision does is it only shows the amount of digits we show it. Here we only want it too show two digits.
    out << totalCollected << " " << totalRefunded << " " << payments.size() << "\n";
    for (const Payment& p : payments) {
        out << p.name << "\n";
        out << p.eventEIN << " " << p.amount << "\n";
    }
}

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