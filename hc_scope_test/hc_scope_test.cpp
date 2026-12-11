#include <windows.h>
#include "HTMarch.h"
#pragma comment(lib, "HTMarch.lib")

#include <iostream>

int main()
{
    short result = dsoOpenDevice(0); // 0 = first scope connected
    if (result == 1)
        std::cout << "Connected to Hantek 6022BE\n";
    else
        std::cout << "Not connected\n";
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
