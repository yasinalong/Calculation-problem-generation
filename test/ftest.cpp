#include "head.h"
int main()
{
    Fraction a(1,3),b(5,2),c("1/3"),d("2'2/3"),e("3");
    std::cout << a.toString()<< std::endl;
    std::cout << b.toString()<< std::endl;
    std::cout << c.toString()<< std::endl;
    std::cout << d.toString()<< std::endl;
    std::cout << e.toString()<< std::endl;
     
    return 0;
}