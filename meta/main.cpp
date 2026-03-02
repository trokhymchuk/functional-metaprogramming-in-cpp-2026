#include <iostream>
#include <string>

int main_type_list();
int main_pattern_matcher();
int main_lazy();

int main()
{
    while (true) {
        std::cout << "Select which part to test: ([t]ype list|[p]attern matcher|[l]azy): ";
        std::string option;
        std::cin >> option;
        if (option.front() == 't') {
            main_type_list();
        }
        else if (option.front() == 'p') {
            main_pattern_matcher();
        }
        else if (option.front() == 'l') {
            main_lazy();
        }
        else {
            std::cout << "Unknown option!\n";
        }
    }
}
