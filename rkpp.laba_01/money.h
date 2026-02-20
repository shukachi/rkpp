#ifndef MONEY_H
#define MONEY_H

#include <iostream>

using namespace std;

class Money {
private:
    long long total_farthings;

public:
    Money(long pounds, int shillings, double pence);
    Money();

    Money operator-() const;

    Money& operator+=(const Money& other);
    Money& operator-=(const Money& other);

    friend Money operator+(Money lhs, const Money& rhs);
    friend Money operator-(Money lhs, const Money& rhs);

    friend bool operator==(const Money& lhs, const Money& rhs);
    friend bool operator<(const Money& lhs, const Money& rhs);
    friend bool operator!=(const Money& lhs, const Money& rhs);
    friend bool operator>(const Money& lhs, const Money& rhs);
    friend bool operator<=(const Money& lhs, const Money& rhs);
    friend bool operator>=(const Money& lhs, const Money& rhs);

    friend ostream& operator<<(ostream& os, const Money& money);
};

#endif