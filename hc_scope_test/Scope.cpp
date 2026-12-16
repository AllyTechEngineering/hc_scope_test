#include <windows.h>
#include <stdexcept>
#include "HTMarch.h"
#include "Scope.h"

Scope::Scope() {
	short ok = dsoOpenDevice(0); // Open the device
	if (ok != 1) {
		throw std::runtime_error("Hantek 6022BE not found");
	}
	dsoGetCalLevel(0, m_cal, 32); // fill in the values
}

Scope::~Scope() {
	// SDK has no close function; nothing to release
}