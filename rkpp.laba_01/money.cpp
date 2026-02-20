#include "money.h"
#include <stdexcept>
#include <cmath>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

Money::Money(long pounds, int shillings, double pence)
{
    if (pounds < 0 || shillings < 0 || pence < 0)
    {
        throw invalid_argument("Values must be non-negative.");
    }
    if (shillings >= 20)
    {
        throw invalid_argument("Shillings must be less than 20.");
    }
    if (pence >= 12)
    {
        throw invalid_argument("Pence must be less than 12.");
    }

    if (fmod(pence * 4, 1.0) != 0.0)
    {
        throw invalid_argument("Pence must be a multiple of 0.25.");
    }

    long long p_farthings = static_cast<long long>(pounds) * 20 * 12 * 4;
    long long s_farthings = static_cast<long long>(shillings) * 12 * 4;
    long long d_farthings = static_cast<long long>(round(pence * 4));

    total_farthings = p_farthings + s_farthings + d_farthings;

    if (pounds > 1000000000)
    {
        throw overflow_error("Amount cannot exceed 1 billion pounds.");
    }
}

Money::Money() : total_farthings(0) {}

Money Money::operator-() const
{
    Money result;
    result.total_farthings = -this->total_farthings;
    return result;
}

Money &Money::operator+=(const Money &other)
{
    this->total_farthings += other.total_farthings;
    long long max_farthings = 1000000000LL * 960;
    if (this->total_farthings > max_farthings || this->total_farthings < -max_farthings)
    {
        throw overflow_error("Resulting amount exceeds 1 billion pounds limit.");
    }
    return *this;
}

Money &Money::operator-=(const Money &other)
{
    this->total_farthings -= other.total_farthings;
    long long max_farthings = 1000000000LL * 960;
    if (this->total_farthings > max_farthings || this->total_farthings < -max_farthings)
    {
        throw overflow_error("Resulting amount exceeds 1 billion pounds limit.");
    }
    return *this;
}

Money operator+(Money lhs, const Money &rhs)
{
    lhs += rhs;
    return lhs;
}

Money operator-(Money lhs, const Money &rhs)
{
    lhs -= rhs;
    return lhs;
}

bool operator==(const Money &lhs, const Money &rhs)
{
    return lhs.total_farthings == rhs.total_farthings;
}

bool operator!=(const Money &lhs, const Money &rhs)
{
    return !(lhs == rhs);
}

bool operator<(const Money &lhs, const Money &rhs)
{
    return lhs.total_farthings < rhs.total_farthings;
}

bool operator>(const Money &lhs, const Money &rhs)
{
    return rhs < lhs;
}

bool operator<=(const Money &lhs, const Money &rhs)
{
    return !(rhs < lhs);
}

bool operator>=(const Money &lhs, const Money &rhs)
{
    return !(lhs < rhs);
}

ostream &operator<<(ostream &os, const Money &money)
{
    if (money.total_farthings == 0)
    {
        os << "0p.";
        return os;
    }

    long long temp_farthings = money.total_farthings;
    if (temp_farthings < 0)
    {
        os << "-";
        temp_farthings = -temp_farthings;
    }

    long pounds = temp_farthings / (20 * 12 * 4);
    long shillings = (temp_farthings % (20 * 12 * 4)) / (12 * 4);
    double pence = static_cast<double>(temp_farthings % (12 * 4)) / 4.0;

    string result_str = "";
    if (pounds > 0)
    {
        result_str += to_string(pounds) + "pd.";
    }
    if (shillings > 0)
    {
        result_str += to_string(shillings) + "sh.";
    }
    if (pence > 0)
    {
        stringstream pence_ss;
        pence_ss << pence;
        result_str += pence_ss.str() + "p.";
    }

    if (!result_str.empty())
    {
        result_str.pop_back(); 
    }

    os << result_str;
    return os;
}
