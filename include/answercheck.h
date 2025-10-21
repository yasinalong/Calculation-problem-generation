#ifndef ANSWERCHECK_H_
#define ANSWERCHECK_H_
#include "head.h"
// ==========================
//  答案检查类 AnswerChecker
// ==========================
// include/answercheck.h
#include "fraction.h"

class AnswerChecker {
public:
    static void checkAnswers(const string& exerciseFile, const string& answerFile, const string& outputFile);       //判断答案对错

//private:
//    static Fraction evaluateExpression(const string& expr);                                                         //读取一个数字
};
#endif
