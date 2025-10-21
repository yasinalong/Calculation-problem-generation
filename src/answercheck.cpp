#include "head.h"
#include "answercheck.h"

void AnswerChecker::checkAnswers(const string& exerciseFile, const string& answerFile, const string& outputFile) {
    //打开文件
    ifstream exFile(exerciseFile);
    ifstream ansFile(answerFile);
    ofstream gradeFile(outputFile);

    if (!exFile.is_open() || !ansFile.is_open()) {
        cerr << "无法打开文件" << endl;
        return;
    }

    //对此的行号数组
    vector<int> correct, wrong;

    string exercise, answer;
    int index = 1;

    while (getline(exFile, exercise) && getline(ansFile, answer))//读取一行题目，一行
    {
        //截断=号后面的内容
        size_t equalPos = exercise.find('=');
        if (equalPos != string::npos)
            exercise = exercise.substr(0, equalPos);

        try {
            Fraction expected = Expression(exercise).evaluate(); 
            Fraction actual(answer);

            if (expected == actual)
                correct.push_back(index);
            else
                wrong.push_back(index);
        } catch (...) {
            wrong.push_back(index);
        }
        index++;
    }

    gradeFile << "Correct: " << correct.size() << " (";
    for (size_t i = 0; i < correct.size(); ++i) {
        gradeFile << correct[i];
        if (i < correct.size() - 1) gradeFile << ", ";
    }
    gradeFile << ")\n";

    gradeFile << "Wrong: " << wrong.size() << " (";
    for (size_t i = 0; i < wrong.size(); ++i) {
        gradeFile << wrong[i];
        if (i < wrong.size() - 1) gradeFile << ", ";
    }
    gradeFile << ")\n";
}