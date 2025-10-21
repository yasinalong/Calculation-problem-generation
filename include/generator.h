#ifndef GENERATOR_H_
#define GENERATOR_H_
#include "head.h"
#include "fraction.h"
// ==========================
//  题目生成类 ProblemGenerator
// ==========================

enum class NodeType { NUMBER, OPERATOR, EXPRESSION };

//表达数的节点
struct ExpressionNode {
    NodeType type;                      //节点类型
    Fraction value;                     //分数节点值
    char op;                            //运算符节点值
    shared_ptr<ExpressionNode> left;    //左子树
    shared_ptr<ExpressionNode> right;   //右子树

    /*构造函数*/
    ExpressionNode(Fraction val);                                                               //一个值的树节点可以没有左右子树 
    ExpressionNode(char operation, shared_ptr<ExpressionNode> l, shared_ptr<ExpressionNode> r); //一个符号必须要有左右子树
};

class Expression {
private:
    shared_ptr<ExpressionNode> root;                                                            //表达式树
    Fraction evaluate(shared_ptr<ExpressionNode> node) const;                                   //递归计算表述式值
    string toString(shared_ptr<ExpressionNode> node, bool needParentheses = false) const;       //递归转化为字符床
    void normalize(shared_ptr<ExpressionNode> node);                                            //规范化表达式(数字从小到大排，在没有顺序要求的符号中（+，*）)
    string toNormalizedString(shared_ptr<ExpressionNode> node) const;                           //转化为没有括号的字符串表达式
    pair<bool, Fraction> evaluateNonNegative(shared_ptr<ExpressionNode> node) const;            //判断中间值有没有负数
public:
    Expression(shared_ptr<ExpressionNode> r = nullptr);                                 
    Expression(const string& exprStr);                                                          // 新增构造函数

    Fraction evaluate() const;                                                                  //计算表达式的值    
    string toString() const;                                                                    //转化为字符串
    string toNormalizedString() const;                                                          //没有括号的字符串
    void normalize();                                                                           //规范化表达式
    pair<bool, Fraction> evaluateNonNegative() const;                                           //判断中间值有没有负数并计算
};
#ifdef TestPro 
class ProblemGeneratorText;
#endif
class ProblemGenerator {
private:
    int range;                                                      //数字范围
    mt19937 rng;                                                    //随机数生成器
    set<string> generatedExpressions;                               //存储 hash 值
    Fraction generateNumber();                                      //生成随机的分数
    char generateOperator();                                        //生成随机的运算符
    shared_ptr<ExpressionNode> generateExpressionTree(int depth);   //表达式树
    #ifdef TestPro
    friend class ProblemGeneratorText;
    #endif
public: 
    ProblemGenerator(int r);                                        //构造函数
    pair<Expression, Fraction> generateProblem();                   //生成一个表达式

};

#endif