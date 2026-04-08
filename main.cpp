#include <iostream>
#include <cstdlib>
#include <cstdio>
using namespace std;

const int month_days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

class Date
{
private:
    int _year;
    int _month;
    int _day;

    bool isLeapYear(int year) const {
        return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    }

    int getDaysInMonth(int year, int month) const {
        if (month == 2 && isLeapYear(year)) {
            return 29;
        }
        return month_days[month];
    }

    bool isValidDate(int year, int month, int day) const {
        if (year < 1) return false;
        if (month < 1 || month > 12) return false;
        if (day < 1 || day > getDaysInMonth(year, month)) return false;
        return true;
    }

    int toDays() const {
        int y = _year - 1;
        int days = y * 365 + y / 4 - y / 100 + y / 400;
        for (int m = 1; m < _month; ++m) {
            days += getDaysInMonth(_year, m);
        }
        days += _day;
        return days;
    }

    void fromDays(int days) {
        _year = days / 366;
        if (_year == 0) _year = 1;
        
        int y = _year - 1;
        int daysUpToYear = y * 365 + y / 4 - y / 100 + y / 400;
        
        days -= daysUpToYear;
        
        while (true) {
            int daysInYear = isLeapYear(_year) ? 366 : 365;
            if (days > daysInYear) {
                days -= daysInYear;
                _year++;
            } else {
                break;
            }
        }
        
        _month = 1;
        while (true) {
            int daysInMonth = getDaysInMonth(_year, _month);
            if (days > daysInMonth) {
                days -= daysInMonth;
                _month++;
            } else {
                break;
            }
        }
        _day = days;
    }

public:
    Date() : _year(1900), _month(1), _day(1) {}

    Date(int yy, int mm, int dd) {
        if (isValidDate(yy, mm, dd)) {
            _year = yy;
            _month = mm;
            _day = dd;
        } else {
            _year = 1900;
            _month = 1;
            _day = 1;
        }
    }

    Date& operator++() {
        *this = *this + 1;
        return *this;
    }

    Date operator++(int) {
        Date temp = *this;
        *this = *this + 1;
        return temp;
    }

    Date& operator--() {
        *this = *this - 1;
        return *this;
    }

    Date operator--(int) {
        Date temp = *this;
        *this = *this - 1;
        return temp;
    }

    Date operator+(int days) const {
        Date res;
        res.fromDays(this->toDays() + days);
        return res;
    }

    Date operator-(int days) const {
        Date res;
        res.fromDays(this->toDays() - days);
        return res;
    }

    bool operator<(const Date& other) const {
        if (_year != other._year) return _year < other._year;
        if (_month != other._month) return _month < other._month;
        return _day < other._day;
    }

    int operator-(const Date& other) const {
        return abs(this->toDays() - other.toDays());
    }

    friend ostream& operator<<(ostream& os, const Date& d) {
        os << d._year << "-" << d._month << "-" << d._day;
        return os;
    }
};

void Test()
{
    int op;
    cin >> op;
    int yy, mm, dd;
    if (op == 1 || op == 0)
    {
        Date d0;
        Date d1(2000, 2, 29);
        Date d2(1900, 2, 29);
        cout << d0 << endl;
        cout << d1 << endl;
        cout << d2 << endl;
        //d0.out(); d1.out(); d2.out();
    }
    if (op == 2 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        for (int i=0;i<5;++i) cout << ++d0 << endl; //(++d0).out();
        for (int i=0;i<5;++i) cout << d0++ << endl; //(d0++).out();
        for (int i=0;i<5;++i) cout << d0-- << endl; //(d0--).out();
        for (int i=0;i<2;++i) cout << --d0 << endl; //(--d0).out();
        cout << d0 << endl;
        //d0.out();
    }
    if (op == 3 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        cout << d0 + 100 << endl;
        // (d0+100).out();
        cout << d0 - 1000 << endl;
        // (d0-1000).out();
    }
    if (op == 4 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(2020, 12, 21);
        cout << (d0 < d1) << endl;
    }
    if (op == 5 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(1912, 6, 23);
        cout << d0 - d1 << endl;
    }
}
int main()
{
	Test();
	return 0;
}