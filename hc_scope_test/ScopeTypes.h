#pragma once
#include <vector>

struct ScopeSettings {
	int ch1VoltDiv = 5; // 0..7, 5 = 1 V/div (probe x1)
	int ch2VoltDiv = 5; // 0..7, 5 = 1 V/div (probe x1)
	int timeDiv = 14; // sample-rate code, default 14 (1 MSa/s)
	int trigSource = 0; // 0 is CH1 and is default
	int trigLevel = 128; // range is 0 - 255 and the default is 128
	int trigSlope = 0; // 0 is rising, default 0
};

struct Capture {
	ScopeSettings settings; 
	std::vector<short> ch1;
	std::vector<short> ch2;
	int trigPoint = 0;
};