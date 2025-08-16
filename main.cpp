#pragma warning(disable: 4996)

#include <cmath>
#include <iomanip> //setw
#include <vector>  // vector
#include <cctype>  // to is upper, lower, digit, punct
#include <fstream> // Files
#include "Libraries\Inputs.h"
#include "Libraries\Utils.h"
#include "Libraries\String.h"
#include "Libraries\Time.h"
#include <iostream>
using namespace std;

enum enMainMenuOption
{
	eQuickWithdraw = 1, eNormalWithdraw = 2,
	eDeposit = 3, eCheckBalance = 4,
	eChangePinCode = 5, enViewClientDetails = 6,
	eShowClientHistory = 7, eLogout = 8
};

struct stClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
};

stClient CurrentClient;

const string ClientsFileName = "Clients.txt";
string CurrentClientHistroyFileName = "";

void ShowQuickWithdrawScreen();
void ShowNormalWithdrawScreen();
void ShowMainMenu();
void LogAction(enMainMenuOption MainMenuOption);
void Login();

string ConvertClientRecordToLine(const stClient& Client, string Delim = "#//#")
{
	string Line = "";

	Line += Client.AccountNumber + Delim;
	Line += Client.PinCode + Delim;
	Line += Client.Name + Delim;
	Line += Client.Phone + Delim;
	Line += to_string(Client.AccountBalance);

	return Line;
}

stClient ConvertLineToClientRecord(string Line, string Delim = "#//#")
{
	vector<string> vClientRecord = String::SplitString(Line, Delim);

	stClient Client;

	Client.AccountNumber = vClientRecord[0];
	Client.PinCode = vClientRecord[1];
	Client.Name = vClientRecord[2];
	Client.Phone = vClientRecord[3];
	Client.AccountBalance = stod(vClientRecord[4]);

	return Client;
}

vector<stClient> LoadClientsDataFromFile(string FileName)
{
	vector<stClient> vClients;

	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		stClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConvertLineToClientRecord(Line);
			vClients.push_back(Client);
		}
		
		MyFile.close();
	}

	return vClients;
}

void SaveClientsDataToFile(string FileName, vector<stClient>& vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	if (MyFile.is_open())
	{
		string ClientDataLine = "";

		for (const stClient& Client : vClients)
		{
			ClientDataLine = ConvertClientRecordToLine(Client);
			MyFile << ClientDataLine << "\n";
		}

		MyFile.close();
	}

}

void GoBackToMainMenu()
{
	cout << "\nPress any key to go back to Main Menu. . ." << endl;
	system("pause>0");
	ShowMainMenu();
}

short ReadMainMenuOption()
{
	short Choice;

	do
	{
		Utils::ColorScreen(Utils::Gray);
		cout << Utils::Tabs(3) << "Choose what do you want to do? [1 to 8]? ";
		Utils::ColorScreen();
		cin >> Choice;
	} while (Choice < 1 || Choice > 8);

	return Choice;
}

void ShowCheckBalanceScreen()
{
	cout << "----------------------------\n";
	cout << "    Check Balance Screen\n";
	cout << "----------------------------\n";

	cout << "\nYour Balance is: " << CurrentClient.AccountBalance << "\n";
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector<stClient>& vClients)
{
	char Answer = 'n';

	cout << "\nAre you sure you want to perform this transaction? [Y/N]? ";
	cin >> Answer;

	if (toupper(Answer) == 'Y')
	{
		for (stClient& Client : vClients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				Client.AccountBalance += Amount;
				SaveClientsDataToFile(ClientsFileName, vClients);
				cout << "\nDone Succesfully, New Balance is: " << Client.AccountBalance << "\n";
				return true;
			}
		}

	}
	return false;

}

short ReadQuickWithdrawOption()
{
	short Choice = 0;

	do
	{
		cout << "Choose what to do from [1] to [9]? ";
		cin >> Choice;
	} while (Choice < 1 || Choice > 9);

	return Choice;
}

void GoBackToQuickWithdrawScreen()
{
	cout << "\nPress any key to continue. . ." << endl;
	system("pause>0");
	ShowQuickWithdrawScreen();
}

short GetQuickWithdrawAmount(short QuickWithdrawOption)
{
	//short arrAmounts[] = {20, 50, 100, 200, 400, 600, 800, 1000};
	//return arrAmounts[QuickWithdrawOption - 1];

//==========================================================
	 
	//short Amount = 0;

	///*Amount = (QuickWithdrawOption) == 1 ? 20 :
	//	(QuickWithdrawOption) == 2 ? 50 :
	//	(QuickWithdrawOption) == 3 ? 100 :
	//	(QuickWithdrawOption) == 4 ? 200 :
	//	(QuickWithdrawOption) == 5 ? 400 :
	//	(QuickWithdrawOption) == 6 ? 600 :
	//	(QuickWithdrawOption) == 7 ? 800 :
	//	(QuickWithdrawOption) == 8 ? 1000 : 0;*/

	//return Amount;
	// 
//==========================================================

	switch (QuickWithdrawOption) 
	{
	case 1: return 20;
	case 2: return 50;
	case 3: return 100;
	case 4: return 200;
	case 5: return 400;
	case 6: return 600;
	case 7: return 800;
	case 8: return 1000;
	default: return 0;
	}
}

void PerformQuickWithdrawOption(short QuickWithdrawOption)
{
	if (QuickWithdrawOption == 9)
		return;


	short WithdrawBalance = GetQuickWithdrawAmount(QuickWithdrawOption);

	if (WithdrawBalance > CurrentClient.AccountBalance)
	{
		cout << "\nThe amount exceeds your balance, make another choice.\n";
		GoBackToQuickWithdrawScreen();
		return;
	}

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	if (DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, WithdrawBalance * -1, vClients))
	{
		CurrentClient.AccountBalance -= WithdrawBalance;
		LogAction(enMainMenuOption::eQuickWithdraw);
	}

}

void ShowQuickWithdrawScreen()
{
	system("cls");
	cout << "-------------------------------------\n";
	cout << "       Quick Withdraw Screen\n";
	cout << "-------------------------------------\n";
	cout << "      [1] 20          [2] 50\n";
	cout << "      [3] 100         [4] 200\n";
	cout << "      [5] 400         [6] 600\n";
	cout << "      [7] 800         [8] 1000\n";
	cout << "      [9] Exit\n";	   
	cout << "-------------------------------------\n";
	cout << "\nYour Balance is: " << CurrentClient.AccountBalance << "\n";

	PerformQuickWithdrawOption(ReadQuickWithdrawOption());
}

void GoBackToNormalWithdrawScreen()
{
	cout << "\nPress any key to continue. . ." << endl;
	system("pause>0");
	ShowNormalWithdrawScreen();
}

int ReadNormalWithdrawAmount()
{
	int Amount = 1;

	while (Amount % 5 != 0)
		Amount = Inputs::ReadPositiveIntNumber("\nEnter an amount multiple of 5's: ");

	return Amount;
}

void ShowNormalWithdrawScreen()
{
	system("cls");
	cout << "----------------------------\n";
	cout << "   Normal Withdraw Screen\n";
	cout << "----------------------------\n";


	int Amount = ReadNormalWithdrawAmount();
	
	if (Amount > CurrentClient.AccountBalance)
	{
		cout << "\nThe amount exceeds your balance, make another choice.\n";
		GoBackToNormalWithdrawScreen();
		return;
	}

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	if (DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, Amount * -1, vClients))
	{
		CurrentClient.AccountBalance -= Amount;
		LogAction(enMainMenuOption::eNormalWithdraw);
	}

}

void ShowDepositScreen()
{
	cout << "----------------------------\n";
	cout << "      Deposit Screen\n";
	cout << "----------------------------\n";

	double DepositAmount = Inputs::ReadPositiveDoubleNumber("\nEnter Positive Deposit Amount: ");

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	if (DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber, DepositAmount, vClients))
	{
		CurrentClient.AccountBalance += DepositAmount;
		LogAction(enMainMenuOption::eDeposit);
	}

}

string ReadOldPinCode()
{
	string OldPinCode = Inputs::ReadText("\nEnter your Pin Code: ");

	while (OldPinCode != CurrentClient.PinCode)
	{
		Utils::ColorScreen(Utils::Red);
		cout << "\nInvalid Pin Code!\n";
		Utils::ColorScreen();
		OldPinCode = Inputs::ReadText("\nEnter your Pin Code: ");
	}

	return OldPinCode;
}

bool ChangeClientPinCodeByAccountNumber(string AccountNumber, string NewPinCode, vector<stClient>& vClients)
{
	char Answer = 'n';

	cout << "\nAre you sure you want to perform this change? [Y/N]? ";
	cin >> Answer;

	if (toupper(Answer) == 'Y')
	{
		for (stClient& Client : vClients)
		{
			if (Client.AccountNumber == AccountNumber)
			{
				Client.PinCode = NewPinCode;
				SaveClientsDataToFile(ClientsFileName, vClients);
				cout << "\nDone Succesfully, New Pin Code is: " << Client.PinCode << "\n";
				return true;
			}
		}

	}
	return false;
}

void ShowChangePinCodeScreen()
{
	cout << "----------------------------\n";
	cout << "   Change Pin Code Screen\n";
	cout << "----------------------------\n";

	string OldPinCode = ReadOldPinCode();

	string NewPinCode = Inputs::ReadText("\nNew Pin Code    : ");
	string ConfirmPinCode = Inputs::ReadText("Confirm Pin Code: ");

	if (NewPinCode != ConfirmPinCode)
	{
		Utils::ColorScreen(Utils::Red);
		cout << "\nNew Pin Code does not match, Service Closed\n";
		Utils::ColorScreen();
		return;
	}

	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	if (ChangeClientPinCodeByAccountNumber(CurrentClient.AccountNumber, NewPinCode, vClients))
	{
		CurrentClient.PinCode = NewPinCode;
		LogAction(enMainMenuOption::eChangePinCode);
	}
}

void PrintClientCard(const stClient& Client)
{
	cout << "--------------------------------------------\n";
	cout << "Account Number  :" << Client.AccountNumber << "\n";
	cout << "Pin Code        :" << Client.PinCode << "\n";
	cout << "Full Name       :" << Client.Name << "\n";
	cout << "Phone           :" << Client.Phone << "\n";
	cout << "Account Balance :" << Client.AccountBalance << "\n";
	cout << "--------------------------------------------\n";
}

void ShowViewClientDetailsScreen()
{
	cout << "----------------------------\n";
	cout << " View Client Details Screen\n";
	cout << "----------------------------\n\n";

	PrintClientCard(CurrentClient);
}

string GetActionString(enMainMenuOption Action)
{
	switch (Action)
	{
	case enMainMenuOption::eQuickWithdraw:
		return " | Quick Withdraw  | New Balance : " + to_string(CurrentClient.AccountBalance);
	case enMainMenuOption::eNormalWithdraw:
		return " | Normal Withdraw | New Balance : " + to_string(CurrentClient.AccountBalance);
	case enMainMenuOption::eDeposit:
		return " | Deposit         | New Balance : " + to_string(CurrentClient.AccountBalance);
	case enMainMenuOption::eChangePinCode:
		return " | Change Pin Code | New Pin Code: " + CurrentClient.PinCode;
	case enMainMenuOption::eLogout:
		return " | Logout";
	}
}

string ConvertActionToText(enMainMenuOption Action)
{
	string TimeNow = Time::GetSystemTime();
	string DateNow = Time::FormatDate(Time::GetSystemDate());

	return "[" + TimeNow + " - " + DateNow + "]" + GetActionString(Action);
}

void LogAction(enMainMenuOption Action)
{
	fstream MyFile;

	MyFile.open(CurrentClientHistroyFileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << ConvertActionToText(Action) << "\n";

		MyFile.close();
	}
}

void InitializeHistoryFile()
{
	CurrentClientHistroyFileName = CurrentClient.AccountNumber + "_History.txt";
}

void ShowClientHistoryScreen()
{
	cout << "----------------------------\n";
	cout << "   Client History Screen\n";
	cout << "----------------------------\n\n";

	fstream MyFile;

	MyFile.open(CurrentClientHistroyFileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;

		while (getline(MyFile, Line))
		{
			cout << Line << "\n";
		}

		MyFile.close();
	}
}

void PerformMainMenuOption(enMainMenuOption MainMenuOption)
{
	switch (MainMenuOption)
	{
	case enMainMenuOption::eQuickWithdraw:
		system("cls");
		ShowQuickWithdrawScreen();
		GoBackToMainMenu();
		break;
	case enMainMenuOption::eNormalWithdraw:
		system("cls");
		ShowNormalWithdrawScreen();
		GoBackToMainMenu();
		break;
	case enMainMenuOption::eDeposit:
		system("cls");
		ShowDepositScreen();
		GoBackToMainMenu();
		break;
	case enMainMenuOption::eCheckBalance:
		system("cls");
		ShowCheckBalanceScreen();
		GoBackToMainMenu();
		break;
	case enMainMenuOption::eChangePinCode:
		system("cls");
		ShowChangePinCodeScreen();
		GoBackToMainMenu();
		break;
	case enMainMenuOption::enViewClientDetails:
		system("cls");
		ShowViewClientDetailsScreen();
		GoBackToMainMenu();
		break;
	case enMainMenuOption::eShowClientHistory:
		system("cls");
		ShowClientHistoryScreen();
		GoBackToMainMenu();
		break;
	case enMainMenuOption::eLogout:
		LogAction(enMainMenuOption::eLogout);
		Login();
		break;
	}
}

void ShowClientInfoHeader()
{
	string Date = Time::FormatDate(Time::GetSystemDate());
	string Time = Time::GetSystemTime();

	Utils::ColorScreen(Utils::Yellow);
	cout << Utils::Tabs(3) << "   ------------------------------------\n";
	cout << Utils::Tabs(3) << "          Name: " << CurrentClient.Name << "\n";
	cout << Utils::Tabs(3) << "          " << Time << " - " << Date << "\n";
	cout << Utils::Tabs(3) << "   ------------------------------------\n\n";
	Utils::ColorScreen();

}

void ShowMainMenu()
{
	system("cls");

	ShowClientInfoHeader();

	Utils::ColorScreen(Utils::Gray);
	cout << Utils::Tabs(3) << "==========================================\n";
	cout << Utils::Tabs(3) << "           ATM Main Menu Screen\n";
	cout << Utils::Tabs(3) << "==========================================\n";
	Utils::ColorScreen(Utils::LightBlue);
	cout << Utils::Tabs(3) << "         [1] Quick Withdraw.\n";
	cout << Utils::Tabs(3) << "         [2] Normal Withdraw.\n";
	cout << Utils::Tabs(3) << "         [3] Deposit.\n";
	cout << Utils::Tabs(3) << "         [4] Check Balance.\n";
	cout << Utils::Tabs(3) << "         [5] Change PinCode.\n";
	cout << Utils::Tabs(3) << "         [6] View Client Details.\n";
	cout << Utils::Tabs(3) << "         [7] Show History.\n";
	Utils::ColorScreen(Utils::Red);
	cout << Utils::Tabs(3) << "         [8] Logout.\n";
	Utils::ColorScreen(Utils::Gray);
	cout << Utils::Tabs(3) << "==========================================\n";
	Utils::ColorScreen();

	PerformMainMenuOption((enMainMenuOption)ReadMainMenuOption());
}

bool FindClientByAccountNumberAndPinCode(string AccountNumber, string PinCode, stClient& Client)
{
	vector<stClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	for (const stClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
		{
			Client = C;
			return true;
		}
	}

	return false;
}

bool LoadClientInfo(string AccountNumber, string PinCode)
{
	return FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, CurrentClient);
}

void Login()
{
	bool LoginFailed = false;

	string AccountNumber, PinCode;

	do
	{
		system("cls");
		Utils::ColorScreen(Utils::Yellow);
		cout << "----------------------------\n";
		cout << "       Login Screen\n";
		cout << "----------------------------\n";
		Utils::ColorScreen();

		if (LoginFailed)
		{
			Utils::ColorScreen(Utils::Red);
			cout << "Invalid Account Number/Pin Code\n";
			Utils::ColorScreen();
		}

		AccountNumber = Inputs::ReadText("Enter Account Number: ");
		PinCode = Inputs::ReadText("Enter Pin Code      : ");

		LoginFailed = !LoadClientInfo(AccountNumber, PinCode);

	} while (LoginFailed);

	InitializeHistoryFile();
	ShowMainMenu();
}

int main()
{
	Login();

	return 0;
}