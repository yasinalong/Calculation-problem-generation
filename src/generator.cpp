#include "head.h"
#include "generator.h"

// ======================= ExpressionNode =======================

ExpressionNode::ExpressionNode(Fraction val)
    : type(NodeType::NUMBER), value(val), op(0), left(nullptr), right(nullptr) {}

ExpressionNode::ExpressionNode(char operation, shared_ptr<ExpressionNode> l, shared_ptr<ExpressionNode> r)
    : type(NodeType::OPERATOR), value(0), op(operation), left(l), right(r) {}


// ======================= Expression =======================
//构造函数
Expression::Expression(shared_ptr<ExpressionNode> r) : root(r) {}
// 字符串构造函数：解析成树
Expression::Expression(const std::string& expr) {
    struct Parser {
        std::string s;
        size_t pos;
        Parser(const std::string& str) : s(str), pos(0) {}

        void skipSpaces() { while (pos < s.size() && isspace(s[pos])) pos++; }

        std::shared_ptr<ExpressionNode> parseExpression() {
            auto left = parseTerm();
            while (true) {
                skipSpaces();
                if (pos >= s.size()) break;
                char op = s[pos];
                if (op != '+' && op != '-') break;
                pos++;
                auto right = parseTerm();
                left = std::make_shared<ExpressionNode>(op, left, right);
            }
            return left;
        }

        std::shared_ptr<ExpressionNode> parseTerm() {
            auto left = parseFactor();
            while (true) {
                skipSpaces();
                if (pos >= s.size()) break;
                char op = s[pos];
                if (op != '*' && op != '/') break;
                pos++;
                auto right = parseFactor();
                left = std::make_shared<ExpressionNode>(op, left, right);
            }
            return left;
        }

        std::shared_ptr<ExpressionNode> parseFactor() {
            skipSpaces();
            if (pos >= s.size()) throw std::runtime_error("意外结束");

            if (s[pos] == '(') {
                pos++;
                auto node = parseExpression();
                skipSpaces();
                if (pos >= s.size() || s[pos] != ')') throw std::runtime_error("缺少右括号");
                pos++;
                return node;
            } else if (s[pos] == '-') {
                pos++;
                return std::make_shared<ExpressionNode>('-', std::make_shared<ExpressionNode>(Fraction(0)), parseFactor());
            } else {
                return std::make_shared<ExpressionNode>(parseNumber());
            }
        }

        Fraction parseNumber() {
            skipSpaces();
            size_t start = pos;
            while (pos < s.size() && (isdigit(s[pos]) || s[pos]=='/' || s[pos]=='\'')) pos++;
            if (start == pos) throw std::runtime_error("数字解析失败");
            return Fraction(s.substr(start, pos - start));
        }
    };

    Parser parser(expr);
    root = parser.parseExpression();
}

// 递归求值
Fraction Expression::evaluate(shared_ptr<ExpressionNode> node) const 
{
    if (!node) return Fraction(0);
    if (node->type == NodeType::NUMBER) return node->value;

    Fraction leftVal = evaluate(node->left);
    Fraction rightVal = evaluate(node->right);

    switch (node->op) {
        case '+': return leftVal + rightVal;
        case '-': return leftVal - rightVal;
        case '*': return leftVal * rightVal;
        case '/': 
            if (rightVal == Fraction(0))
                throw runtime_error("除数不能为 0");
            return leftVal / rightVal;
        default:
            throw runtime_error("未知运算符");
    }
}

/*暴露接口*/
Fraction Expression::evaluate() const 
{
    return evaluate(root);
}

// 将表达式转为字符串（带括号）
string Expression::toString(shared_ptr<ExpressionNode> node, bool needParentheses) const 
{
    if (!node) return "";

    if (node->type == NodeType::NUMBER)
        return node->value.toString();

    string leftStr = toString(node->left, true);
    string rightStr = toString(node->right, true);
    string expr = leftStr + " " + node->op + " " + rightStr;

    return needParentheses ? "(" + expr + ")" : expr;
}
/*暴露接口*/
string Expression::toString() const 
{
    return toString(root, false);
}

// 递归规范化表达式（排序 + 消除冗余括号）
void Expression::normalize(shared_ptr<ExpressionNode> node) 
{
    if (!node || node->type == NodeType::NUMBER) return;
    normalize(node->left);
    normalize(node->right);

    // 对 + 和 * 操作进行左右子树排序（a+b == b+a）
    if (node->op == '+' || node->op == '*') {
        string leftStr = toString(node->left, false);
        string rightStr = toString(node->right, false);
        if (leftStr > rightStr)
            swap(node->left, node->right);
    }
}

void Expression::normalize() 
{
    normalize(root);
}

// 输出规范化字符串（用于去重）
string Expression::toNormalizedString(shared_ptr<ExpressionNode> node) const 
{
    if (!node) return "";
    if (node->type == NodeType::NUMBER)
        return node->value.toString();

    string leftStr = toNormalizedString(node->left);
    string rightStr = toNormalizedString(node->right);
    string expr = leftStr + node->op + rightStr;
    return expr;
}

string Expression::toNormalizedString() const 
{
    return toNormalizedString(root);
}

pair<bool, Fraction> Expression::evaluateNonNegative(shared_ptr<ExpressionNode> node) const
{
    if(!node) return {true,Fraction(0)};
    if(node->type==NodeType::NUMBER) return {!node->value.isNegative(),node->value};
    auto [leftv,leftr] = evaluateNonNegative(node->left);
    auto [rightv,rightr] = evaluateNonNegative(node->right);
    if(!leftv || !rightv)
        return {false,Fraction(0)};
    // 根据运算符计算和验证
    Fraction result;
    bool valid = true;
    
    switch (node->op) 
    {
        case '+':
            result = leftr + rightr;
            break;
        case '-':
            result = leftr - rightr;
            valid = !result.isNegative();
            break;
        case '*':
            result = leftr * rightr;
            break;
        case '/':
            if (rightr == Fraction(0)) 
            {
                return {false, Fraction(0)};  // 除零检查
            }
            result = leftr / rightr;
            // 可以添加除法结果是否为真分数的检查
            break;
        default:
            return {false, Fraction(0)};
    }
    
    return {valid, result};
}
 pair<bool, Fraction> Expression::evaluateNonNegative() const
 {
    return evaluateNonNegative(root);
 }


// ======================= ProblemGenerator =======================

ProblemGenerator::ProblemGenerator(int r)
    : range(r), rng(static_cast<unsigned int>(time(nullptr))) {}

// 生成随机分数（真分数或整数）
Fraction ProblemGenerator::generateNumber() 
{
    //随机生成是整数还是分数
    uniform_int_distribution<int> typeDist(0, 1);
    if (typeDist(rng) == 0) {
        // 整数
        uniform_int_distribution<int> numDist(0, range);
        return Fraction(numDist(rng));
    } else {
        // 真分数
        uniform_int_distribution<int> numeratorDist(1, range);
        uniform_int_distribution<int> denominatorDist(2, range + 1);
        int num = numeratorDist(rng);
        int den = denominatorDist(rng);
        while (num >= den)
            num = numeratorDist(rng);
        return Fraction(num, den);
    }
}

// 随机生成运算符
char ProblemGenerator::generateOperator() 
{
    static const vector<char> ops = {'+', '-', '*', '/'};
    uniform_int_distribution<int> dist(0, 3);
    return ops[dist(rng)];
}

// 递归生成表达式树
/*简单点生成树，都是满二叉树（其实），但是表达式一定会是一个完全二叉树，因此其实也就是层高可能不一样罢了
                    符号3
        符号1                 符号2
    数字 1   数字 2     数字 3      数字 4
*/
shared_ptr<ExpressionNode> ProblemGenerator::generateExpressionTree(int depth) 
{
    if (depth == 0) {
        return make_shared<ExpressionNode>(generateNumber());
    }

    char op = generateOperator();
    auto left = generateExpressionTree(depth - 1);
    auto right = generateExpressionTree(depth - 1);

    // 防止除以零
    if (op == '/' && right->type == NodeType::NUMBER && right->value == Fraction(0)) {
        right = make_shared<ExpressionNode>(generateNumber());
    }

    return make_shared<ExpressionNode>(op, left, right);
}

// 生成一道题目
pair<Expression, Fraction> ProblemGenerator::generateProblem() 
{
    while (true) {
        auto root = generateExpressionTree(2);  // 生成一个满 2 叉树
        Expression expr(root);
        expr.normalize();

        string norm = expr.toNormalizedString();
        if (generatedExpressions.find(norm) != generatedExpressions.end())//找得到
            continue; // 去重

        try {
            auto [enable,result] = expr.evaluateNonNegative();
            if(!enable)
            continue;
            generatedExpressions.insert(norm);
            return {expr, result};
        } catch (...) {
            continue;
        }
    }
}