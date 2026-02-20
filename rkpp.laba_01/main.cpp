#include <iostream>
#include <stdexcept>
#include "money.h"

using namespace std;

inline void print_test_header(const string &title)
{
    cout << "\n--- " << title << " ---\n";
}

enum Error
{
    SUCCESS,
    INVALID
};

int main()
{
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    print_test_header("Constructors and Output");
    try
    {
        Money m1(2, 0, 0);
        cout << "m1 (2pd.): " << m1 << endl;

        Money m2(3, 5, 0);
        cout << "m2 (3pd.5sh.): " << m2 << endl;

        Money m3(0, 6, 3.5);
        cout << "m3 (6sh.3.5p.): " << m3 << endl;

        Money m4(0, 0, 5);
        cout << "m4 (5p.): " << m4 << endl;

        Money m5(10, 0, 2);
        cout << "m5 (10pd.2p.): " << m5 << endl;

        Money m6;
        cout << "m6 (default 0p.): " << m6 << endl;

        Money m7(0, 0, 0.25);
        cout << "m7 (0.25p.): " << m7 << endl;

        Money m8(1, 1, 1.75);
        cout << "m8 (1pd.1sh.1.75p.): " << m8 << endl;
    }

    catch (const exception &e)
    {
        cerr << "Caught exception during construction: " << e.what() << endl;
    }

    print_test_header("Invalid Constructor Arguments");
    try
    {
        Money invalid_sh(1, 25, 0);
    }
    catch (const exception &e)
    {
        cerr << "Caught expected exception for invalid shillings: " << e.what() << endl;
    }
    try
    {
        Money invalid_p(1, 0, 15);
    }
    catch (const exception &e)
    {
        cerr << "Caught expected exception for invalid pence: " << e.what() << endl;
    }
    try
    {
        Money invalid_f(1, 0, 5.1);
    }
    catch (const exception &e)
    {
        cerr << "Caught expected exception for invalid farthing: " << e.what() << endl;
    }

    print_test_header("Unary Minus");
    Money m_pos(5, 10, 6);
    Money m_neg = -m_pos;
    cout << "Positive: " << m_pos << endl;
    cout << "Negative: " << m_neg << endl;
    cout << "Zero negated: " << -Money() << endl;

    print_test_header("Arithmetic Operators");
    Money a(10, 15, 6.5);
    Money b(3, 8, 8.5);

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;

    Money sum = a + b;
    cout << "a + b = " << sum << " (Expected: 14pd.4sh.3p.)" << endl;

    Money diff = a - b;
    cout << "a - b = " << diff << " (Expected: 7pd.6sh.10p.)" << endl;

    Money diff2 = b - a;
    cout << "b - a = " << diff2 << " (Expected: -7pd.6sh.10p.)" << endl;

    a += b;
    cout << "a += b; a is now " << a << " (Expected: 14pd.4sh.3p.)" << endl;

    a -= b;
    a -= b;
    cout << "a -= b; a is now " << a << " (Expected: 7pd.6sh.10p.)" << endl;

    print_test_header("Comparison Operators");
    Money c1(5, 0, 0);
    Money c2(5, 0, 0);
    Money c3(4, 19, 11.75);
    Money c4(5, 0, 0.25);

    cout << c1 << " == " << c2 << " : " << boolalpha << (c1 == c2) << " (true)" << endl;
    cout << c1 << " != " << c3 << " : " << boolalpha << (c1 != c3) << " (true)" << endl;
    cout << c3 << " < " << c1 << " : " << boolalpha << (c3 < c1) << " (true)" << endl;
    cout << c1 << " < " << c3 << " : " << boolalpha << (c1 < c3) << " (false)" << endl;
    cout << c1 << " < " << c4 << " : " << boolalpha << (c1 < c4) << " (true)" << endl;
    cout << c4 << " > " << c1 << " : " << boolalpha << (c4 > c1) << " (true)" << endl;
    cout << c1 << " <= " << c2 << " : " << boolalpha << (c1 <= c2) << " (true)" << endl;
    cout << c1 << " >= " << c2 << " : " << boolalpha << (c1 >= c2) << " (true)" << endl;

    return SUCCESS;
}