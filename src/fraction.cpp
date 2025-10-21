#include "head.h"
#include "fraction.h"
int Fraction::gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

void Fraction::reduce() {
    if (denominator < 0) {
        numerator = -numerator;
        denominator = -denominator;
    }
    int g = gcd(abs(numerator), denominator);
    numerator /= g;
    denominator /= g;
}

/*直接的构造函数*/
Fraction::Fraction(int n, int d) : numerator(n), denominator(d) {
    if (denominator == 0) denominator = 1;//分母是 0 的话看成是 1（因此在构造的时候，如要构造一个整数就只用写 n 也就是分子就可以）
    reduce();
}
/*字符串构造函数*/
Fraction::Fraction(const string& str) {
    size_t apostrophe = str.find('\'');
    size_t slash = str.find('/');
    //2'1/3
    if (apostrophe != string::npos) 
    {
        int whole = stoi(str.substr(0, apostrophe));//2
        int num = stoi(str.substr(apostrophe + 1, slash - apostrophe - 1));//1
        int den = stoi(str.substr(slash + 1));//3
        numerator = whole * den + (whole >= 0 ? num : -num);
        denominator = den;
    } 
    else if (slash != string::npos) 
    {
        numerator = stoi(str.substr(0, slash));
        denominator = stoi(str.substr(slash + 1));
    } 
    else 
    {
        numerator = stoi(str);
        denominator = 1;
    }
    reduce();
}

string Fraction::toString() const {
    if (denominator == 1)
        return to_string(numerator);
    //输出的时候必须是真分数，因此这步把假的分数转化为真分数
    if (abs(numerator) > denominator) 
    {
        int whole = numerator / denominator;
        int num = abs(numerator) % denominator;
        return to_string(whole) + "'" + to_string(num) + "/" + to_string(denominator);
    }
    return to_string(numerator) + "/" + to_string(denominator);
}

// 算术运算
Fraction Fraction::operator+(const Fraction& o) const { return Fraction(numerator * o.denominator + o.numerator * denominator, denominator * o.denominator); }
Fraction Fraction::operator-(const Fraction& o) const { return Fraction(numerator * o.denominator - o.numerator * denominator, denominator * o.denominator); }
Fraction Fraction::operator*(const Fraction& o) const { return Fraction(numerator * o.numerator, denominator * o.denominator); }
Fraction Fraction::operator/(const Fraction& o) const { return Fraction(numerator * o.denominator, denominator * o.numerator); }

// 比较运算
bool Fraction::operator==(const Fraction& o) const { return numerator == o.numerator && denominator == o.denominator; }
bool Fraction::operator!=(const Fraction& o) const { return !(*this == o); }
bool Fraction::operator<(const Fraction& o) const { return numerator * o.denominator < o.numerator * denominator; }
bool Fraction::operator>(const Fraction& o) const { return numerator * o.denominator > o.numerator * denominator; }
bool Fraction::operator<=(const Fraction& o) const { return !(*this > o); }
bool Fraction::operator>=(const Fraction& o) const { return !(*this < o); }

bool Fraction::isNegative() const { return numerator < 0; }
bool Fraction::isZero() const { return numerator == 0; }