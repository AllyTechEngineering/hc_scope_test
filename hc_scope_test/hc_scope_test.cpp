#include <windows.h>
#include "HTMarch.h"
#include "Scope.h"
#include <stdexcept>

#pragma comment(lib, "HTMarch.lib")

#include <iostream>

int main() {
	try {
		Scope scope; 
		std::cout << "Connected to Hantek 6022BE\n";
	}
	catch (const std::runtime_error& e) {
		std::cout << "Error: " << e.what() << "\n";
		return 1;
	}
	return 0;
}

