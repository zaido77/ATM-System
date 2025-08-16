#pragma once

#include <ctime>
#include <cstdio>  // printf
#include <iostream>
#include "Inputs.h"
#include "String.h"
using namespace std;

namespace Time
{
	struct stDate
	{
		short Day;
		short Month;
		short Year;
	};
	
	stDate GetSystemDate()
	{
		stDate DateNow;

		time_t t = time(0);
		tm* now = localtime(&t);

		DateNow.Day = now->tm_mday;
		DateNow.Month = now->tm_mon + 1;
		DateNow.Year = now->tm_year + 1900;

		return DateNow;
	}

	string GetSystemTime()
	{
		stDate DateNow;

		time_t t = time(0);
		tm* now = localtime(&t);

		int Hour = now->tm_hour;
		int Minute = now->tm_min;

		string AMorPM = (Hour >= 12) ? "PM" : "AM";
		string HourStr = (Hour == 0) ? "12" :
						 (Hour > 12 ? to_string(Hour - 12) : to_string(Hour));
		string MinuteStr = (Minute < 10) ? ("0" + to_string(Minute)) : to_string(Minute);

		return HourStr + ":" + MinuteStr + ' ' + AMorPM;
	}

	string FormatDate(stDate Date, string DateFormat = "dd/mm/yyyy")
	{
		string FormattedDateString = "";

		FormattedDateString = String::ReplaceSubStrings(DateFormat, "dd", to_string(Date.Day));
		FormattedDateString = String::ReplaceSubStrings(FormattedDateString, "mm", to_string(Date.Month));
		FormattedDateString = String::ReplaceSubStrings(FormattedDateString, "yyyy", to_string(Date.Year));

		return FormattedDateString;
	}

}