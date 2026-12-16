#pragma once
#include "ScopeTypes.h"

class Scope {
public:
	Scope(); // opens device 0, reads cal levels
	~Scope(); // cleanup
	Scope(const Scope&) = delete; // no copying
	Scope& operator=(const Scope&) = delete; // no copy assign

private:
	short m_cal[32]; // cal levels from dsoGetCalLevel

};