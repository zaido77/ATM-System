#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

namespace String
{
	enum enWhatToCount {
		SmallLetters = 0, CapitalLetters = 1, Digits = 2,
		Punctuations = 3, All = 4
	};

	void PrintFirstLetterOfEachWord(string Str)
	{
		bool isFirstLetter = true;

		for (short i = 0; i < Str.length(); i++)
		{
			if (Str[i] != ' ' && isFirstLetter)
			{
				cout << Str[i] << "\n";
			}

			isFirstLetter = (Str[i] == ' ') ? true : false;
		}
	}

	string UpperFirstLetterOfEachWord(string Str)
	{
		bool isFirstLetter = true;

		for (short i = 0; i < Str.length(); i++)
		{
			if (Str[i] != ' ' && isFirstLetter)
			{
				Str[i] = toupper(Str[i]);
			}

			isFirstLetter = (Str[i] == ' ') ? true : false;
		}

		return Str;
	}

	string LowerFirstLetterOfEachWord(string Str)
	{
		bool isFirstLetter = true;

		for (short i = 0; i < Str.length(); i++)
		{
			if (Str[i] != ' ' && isFirstLetter)
			{
				Str[i] = tolower(Str[i]);
			}

			isFirstLetter = (Str[i] == ' ') ? true : false;
		}

		return Str;
	}

	string UpperAllString(string Str)
	{
		for (short i = 0; i < Str.length(); i++)
		{
			Str[i] = toupper(Str[i]);
		}

		return Str;
	}

	string LowerAllString(string Str)
	{
		for (short i = 0; i < Str.length(); i++)
		{
			Str[i] = tolower(Str[i]);
		}

		return Str;
	}

	char InvertLetterCase(char Letter)
	{
		return isupper(Letter) ? tolower(Letter) : toupper(Letter);
	}

	string InvertAllStringLettersCase(string Str)
	{
		for (short i = 0; i < Str.length(); i++)
		{
			Str[i] = InvertLetterCase(Str[i]);
		}

		return Str;
	}

	short CountCapitalLetters(string Str)
	{
		short Count = 0;

		for (short i = 0; i < Str.length(); i++)
		{
			if (isupper(Str[i]))
			{
				Count++;
			}
		}

		return Count;
	}

	short CountSmallLetters(string Str)
	{
		short Count = 0;

		for (short i = 0; i < Str.length(); i++)
		{
			if (islower(Str[i]))
			{
				Count++;
			}
		}

		return Count;
	}

	short CountCharacters(string Str, enWhatToCount WhatToCount = enWhatToCount::All)
	{
		if (WhatToCount == enWhatToCount::All)
			return Str.length();

		short Count = 0;

		for (short i = 0; i < Str.length(); i++)
		{
			if (WhatToCount == enWhatToCount::CapitalLetters && isupper(Str[i]))
				Count++;

			else if (WhatToCount == enWhatToCount::SmallLetters && islower(Str[i]))
				Count++;

			else if (WhatToCount == enWhatToCount::Digits && isdigit(Str[i]))
				Count++;

			else if (WhatToCount == enWhatToCount::Punctuations && ispunct(Str[i]))
				Count++;
		}

		return Count;
	}

	short CountLetterInString(string Str, char Letter, bool CaseSensitive = true)
	{
		short Count = 0;

		for (short i = 0; i < Str.length(); i++)
		{
			if (CaseSensitive)
			{
				if (Str[i] == Letter)
				{
					Count++;
				}
			}
			else
			{
				if (tolower(Str[i]) == tolower(Letter))
				{
					Count++;
				}
			}
		}

		return Count;
	}

	bool IsVowel(char Letter)
	{
		Letter = tolower(Letter);

		return (Letter == 'a' || Letter == 'e' || Letter == 'i' || Letter == 'o' || Letter == 'u');
	}

	short CountVowels(string Str)
	{
		short Count = 0;

		for (short i = 0; i < Str.length(); i++)
		{
			if (IsVowel(Str[i]))
			{
				Count++;
			}
		}

		return Count;
	}

	void PrintAllVowelsInString(string Str)
	{
		cout << "\nVowels in string are: ";

		for (short i = 0; i < Str.length(); i++)
		{
			if (IsVowel(Str[i]))
			{
				cout << Str[i] << "  ";
			}
		}

		cout << "\n";
	}

	void PrintEachWordInString(string Str)
	{
		cout << "Word In String are:\n";

		string delim = " ";
		short pos = 0;
		string Word;

		while ((pos = Str.find(delim)) != string::npos)
		{
			Word = Str.substr(0, pos);

			if (Word != "")
				cout << Word << "\n";

			Str.erase(0, pos + delim.length());
		}

		if (Str != "")
			cout << Str << "\n";

	}

	short CountWords(string Str)
	{
		string delim = " ";
		short pos = 0;
		string Word;
		short Count = 0;

		while ((pos = Str.find(delim)) != string::npos)
		{
			Word = Str.substr(0, pos);

			if (Word != "")
				Count++;

			Str.erase(0, pos + delim.length());
		}

		if (Str != "")
			Count++;

		return Count;
	}

	vector<string> SplitString(string Str, string Delim)
	{
		vector<string> vString;

		short pos = 0;
		string Word;

		while ((pos = Str.find(Delim)) != string::npos)
		{
			Word = Str.substr(0, pos);

			if (Word != "")
				vString.push_back(Word);

			Str.erase(0, pos + Delim.length());
		}

		if (Str != "")
			vString.push_back(Str);

		return vString;
	}

	string TrimLeft(string Str)
	{
		for (short i = 0; i < Str.length(); i++)
		{
			if (Str[i] != ' ')
			{
				return Str.substr(i, Str.length() - i);
			}
		}

		return "";
	}

	string TrimRight(string Str)
	{
		for (short i = Str.length() - 1; i >= 0; i--)
		{
			if (Str[i] != ' ')
			{
				return Str.substr(0, i + 1);
			}
		}

		return "";
	}

	string Trim(string Str)
	{
		return TrimLeft(TrimRight(Str));
	}

	string JoinString(vector<string> vString, string Delim)
	{
		string Str = "";

		for (const string& Element : vString)
		{
			Str += Element + Delim;
		}

		return Str.substr(0, Str.length() - Delim.length());
	}

	string JoinString(string arr[], short arrLength, string Delim)
	{
		string Str = "";

		for (short i = 0; i < arrLength; i++)
		{
			Str += arr[i] + Delim;
		}

		return Str.substr(0, Str.length() - Delim.length());
	}

	// Mine: using index
	string ReverseWords(string Str)
	{
		vector<string> vString = SplitString(Str, " ");
		string NewStr = "";

		for (short i = vString.size() - 1; i >= 0; i--)
		{
			NewStr += vString[i] + " ";
		}

		return NewStr.substr(0, NewStr.length() - 1);
	}

	// Doctor: using iterator
	string ReverseWordsInString(string Str)
	{
		vector<string> vString;
		vString = SplitString(Str, " ");

		vector<string>::iterator iter = vString.end();

		string NewStr = "";
		while (iter != vString.begin())
		{
			iter--;

			NewStr += *iter + " ";
		}

		NewStr = NewStr.substr(0, NewStr.length() - 1);

		return NewStr;
	}

	// Using Built-In
	string ReplaceSubStrings(string Str, string StrToReplace, string ReplaceTo)
	{
		short pos = 0;

		while ((pos = Str.find(StrToReplace, pos)) != string::npos)
		{
			Str.replace(pos, StrToReplace.length(), ReplaceTo);
			pos += ReplaceTo.length();
		}

		return Str;
	}

	// Custom
	string ReplaceWords(string Str, string StrToReplace, string ReplaceTo, bool CaseSensitive = true)
	{

		vector<string> vString = SplitString(Str, " ");

		for (string& Element : vString)
		{
			if (CaseSensitive)
			{
				if (Element == StrToReplace)
				{
					Element = ReplaceTo;
				}
			}
			else
			{
				if (LowerAllString(Element) == LowerAllString(StrToReplace))
				{
					Element = ReplaceTo;
				}
			}
		}

		return JoinString(vString, " ");
	}

	string RemovePunctuations(string Str)
	{
		string NewStr = "";

		for (short i = 0; i < Str.length(); i++)
		{
			if (!ispunct(Str[i]))
			{
				NewStr += Str[i];
			}
		}

		return NewStr;
	}

}