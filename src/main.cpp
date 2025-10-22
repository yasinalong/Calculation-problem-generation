#include "head.h"
using namespace std;
void change_dir(char* d)
{
    int n = strlen(d);
    #ifdef _WIN32
        char sep = '\\';
    #else
        char sep = '/';
    #endif

    if(d[n-1]==sep)
    {
        n--;
    }
    while(1)
    {
        if(d[n-1]==sep)
        break;
        n--;
    }
    d[n-1]='\0';
    int ret = chdir(d);
    if(ret == -1)
    {
        std::cerr<<"chdir error"<<std::endl;
        exit(1);
    }
    return ;
}

int main(int argc, char* argv[]) 
{
    if (argc < 2) {
        std::cerr << "用法:\n"
                  << "生成题目: " << argv[0] << " -n <题目数量> -r <数值范围>\n"
                  << "检查答案: " << argv[0] << " -e <题目文件> -a <答案文件>\n"
                  << "注意: 必须要有-r 参数\n";   
        return 1;
    }
    #ifdef PowerView
    auto start = std::chrono::high_resolution_clock::now();
    #endif
    //改变工作目录
    change_dir(argv[0]);
    std::string mode;
    int n = 10, r = 0;
    std::string exerciseFile, answerFile;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-n" && i + 1 < argc) {
            n = std::stoi(argv[++i]);
        } else if (arg == "-r" && i + 1 < argc) {
            r = std::stoi(argv[++i]);
        } else if (arg == "-e" && i + 1 < argc) {
            exerciseFile = argv[++i];
        } else if (arg == "-a" && i + 1 < argc) {
            answerFile = argv[++i];
        }
    }
    
    if (!exerciseFile.empty() && !answerFile.empty()) 
    {
        // 检查答案模式
        AnswerChecker::checkAnswers(exerciseFile, answerFile, "Grade.txt");
        std::cout << "答案检查完成，结果已保存到 Grade.txt" << std::endl;
    } 
    else if ( r > 0) 
    {
        // 生成题目模式
        ProblemGenerator generator(r);
        std::ofstream exFile("Exercises.txt");//打开题目文件
        std::ofstream ansFile("Answers.txt"); //打开答案文件
        
        if (!exFile.is_open() || !ansFile.is_open()) {
            std::cerr << "无法创建输出文件" << std::endl;
            return 1;
        }
        //生成 n 到题目 
        /*
        std::vector<std::string> problems;
        std::vector<std::string> answers;
        problems.reserve(n);    // 预分配空间
        answers.reserve(n);     // 预分配空间
        for (int i = 0; i < n; ++i) {
            auto [problem, answer] = generator.generateProblem();
            problems.push_back(problem.toString());
            answers.push_back(answer.toString());
        }    
        for(int i=0;i<n;i++)
        {
            exFile << problems[i] << std::endl;
            ansFile << answers[i] << std::endl;
        }
        */
        for (int i = 0; i < n; ++i) {
            auto [problem, answer] = generator.generateProblem();
            exFile << problem.toString() << std::endl;
            ansFile << answer.toString() << std::endl;
        }    
        exFile.close();
        ansFile.close();
        std::cout << "生成 " << n << " 道题目完成，已保存到 Exercises.txt 和 Answers.txt" << std::endl;
    } 
    else {
        std::cerr << "参数错误！使用 -n 和 -r 生成题目，或使用 -e 和 -a 检查答案" << std::endl;
        return 1;
    }
    #ifdef PowerView
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(stop - start).count();
    std::cout << "运行时间: " << duration << " ms\n";   
    #endif
    return 0;
}