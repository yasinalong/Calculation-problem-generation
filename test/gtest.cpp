#include "head.h"
using namespace std;

// /*test1*/
// int main()
// {
//     ProblemGenerator h(10);
//     for(int i=0;i<10;i++)
//     {
//        auto [e,f] = h.generateProblem();
//        std::cout << e.toString() << "=" << f.toString() <<std::endl;
//     }
//     return 0;
// }

// /*test2*/
// int main()
// {
//     /*创建一棵树*/
//     /*
//                             root
//                     root1           roo2
//                 leaf1   leaf2   leaf3   leaf4
//     */
//     auto leaf1 =  make_shared<ExpressionNode> (Fraction(1));
//     auto leaf2 =  make_shared<ExpressionNode> (Fraction(2));
//     auto root1 =  make_shared<ExpressionNode> ('+',leaf1,leaf2);

//     auto leaf3 =  make_shared<ExpressionNode> (Fraction(3));
//     auto leaf4 =  make_shared<ExpressionNode> (Fraction(4));
//     auto root2 =  make_shared<ExpressionNode> ('+',leaf3,leaf4);

//     auto root = make_shared<ExpressionNode>('+',root1,root2);

//     Expression e(root);
//     std::cout << "结果:" << e.evaluate().toString() << std::endl;
//     std::cout << "表达式(带括号):" << e.toString() << std::endl;
//     std::cout << "表达式(不带括号:" << e.toNormalizedString() << std::endl;

//     return 0;
// }


/*test3*/

class ProblemGeneratorText
{
public:
    void printExrHash(ProblemGenerator& obj,Expression exr)
    {
      
        std::cout<<"表达式（未整理前）:"<< exr.toString()<<std::endl;
        exr.normalize();
        std::cout<<"表达式（整理后）:"<<exr.toString()<<std::endl;
        
        std::string str = exr.toNormalizedString();
        if(obj.generatedExpressions.find(str) != obj.generatedExpressions.end())//找得到
            std::cout<<"已经存在了这个表达式"<<std::endl;
        else
        {
            std::cout<<"加入表达式："<<std::endl;   
            obj.generatedExpressions.insert(str);
        }
    }
};
int main()
{
    /*创建一棵树*/
    /*
                            root
                    root1           leaf3
                leaf1   leaf2   
    */
    auto leaf1F =  make_shared<ExpressionNode> (Fraction(1));
    auto leaf2F =  make_shared<ExpressionNode> (Fraction(2));
    auto root1F =  make_shared<ExpressionNode> ('+',leaf1F,leaf2F);

    auto leaf3F =  make_shared<ExpressionNode> (Fraction(3));

    auto rootF = make_shared<ExpressionNode>('+',root1F,leaf3F);

    Expression e1(rootF);

    auto leaf1L =  make_shared<ExpressionNode> (Fraction(2));
    auto leaf2L =  make_shared<ExpressionNode> (Fraction(1));
    auto root1L =  make_shared<ExpressionNode> ('+',leaf1L,leaf2L);

    auto leaf3L =  make_shared<ExpressionNode> (Fraction(3));

    auto rootL = make_shared<ExpressionNode>('+',root1L,leaf3F);

    Expression e2(rootL);

    ProblemGeneratorText t;

    ProblemGenerator h(10);
    t.printExrHash(h,e1);
    t.printExrHash(h,e2);


    return 0;
}