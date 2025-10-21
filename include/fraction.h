#ifndef FRACTION_H_
#define FRACTION_H_
#include "head.h"
// ==========================
//      分数类 Fraction
// ==========================
//把所有数都表示成分数
using namespace std;
class Fraction {
private:
    int numerator;                          //分子
    int denominator;                        //分母

    int gcd(int a, int b);                  //计算最大的公约数
    void reduce();                          //约分

public:
    /*构造函数*/
    Fraction(int n = 0, int d = 1);
    Fraction(const string& str);

    /*把分数转化为字符串*/
    string toString() const;

    /*运算符重载*/
    Fraction operator+(const Fraction& other) const;
    Fraction operator-(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
    Fraction operator/(const Fraction& other) const;

    /*算数运算符重载*/
    bool operator==(const Fraction& other) const;
    bool operator!=(const Fraction& other) const;
    bool operator<(const Fraction& other) const;
    bool operator>(const Fraction& other) const;
    bool operator<=(const Fraction& other) const;
    bool operator>=(const Fraction& other) const;

    /*是否为负数*/
    bool isNegative() const;
    /*是否为 0*/
    bool isZero() const;

    /*友元声明*/
    friend class Expression; // 允许 Expression 访问 numerator/denominator
};
#endif