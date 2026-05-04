// #ATM_System.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <vector>
using namespace std;
const string ClientsFileName = "Clients.txt";
void ShowQuickWithdrawScreen();

void ShowCheckBalanceScreen();
void Login();
enum enMainMenueOptions
{
	eQuickWithdraw = 1, eNormalWithdraw = 2,
	eDeposit = 3, eCheckBalance = 4,
	 eLogOut = 5
};
enum enWithdrawValueOptions
{
	eFirstValue = 1, eSecondValue = 2, eThirdValue = 3,
	eFourthValue = 4, eFifthValue = 5, eSixthValue = 6,
	 eSeventhValue=7,eEightValue=8,
	 eExit=9

};
struct sClient
{

	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
//Global Varible
sClient CurrentClient;
void ShowMainMenue();
void ShowNormalWithdrawScreen();
void GoBackToMainMenueScreen()
{

	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();

}
short ReadMainMenueOption()
{
	cout << "Choose what do you want to do? [1 to 5]? ";
	short Choice = 0;
	cin >> Choice;
	return Choice;

}
string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "\nEnter Account Number ?\n";
	cin >> AccountNumber;
	return AccountNumber;
}
short ReadQuickWithdrawOption()
{
	short Choice = 0;
	while (Choice < 1 || Choice>9)
	{
		cout << "\nChoose what do you want to do? [1 to 9]? ";
		cin >> Choice;
	}
	return Choice;

}
int ReadWithDrawAmont()
{
	int Amount;
	cout << "\nEnter an amount multiple of 5's ? ";
	cin >> Amount;
	while (Amount % 5 != 0)
	{
		cout << "\nunValid Amount , Enter an amount multiple of 5's ? ";
		cin >> Amount;
	}
	return Amount;
}

double ReadDepositAmount()
{
	double Amount;
	cout << "\nEnter a positive Deposit Amount? ";
	cin >> Amount;
	while (Amount <= 0)
	{
		cout << "\nEnter a positive Deposit Amount? ";
		cin >> Amount;
	}
	return Amount;
}
vector<string>SplitString(string S1, string Delim)
{
	vector<string>vString;
	short Pos = 0;
	string sWord;
	while ((Pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, Pos);
		if (sWord != Delim)
		{
			vString.push_back(sWord);
		}
		S1.erase(0, Pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}
sClient ConvertLineToRecord(string Line, string Sperator = "#//#")
{
	sClient Client;
	vector<string>vClientData;
	vClientData = SplitString(Line, Sperator);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);
	return Client;
}
vector<sClient>LoadClienstDataFromFile(string FileName)
{
	vector<sClient>vClients;
	fstream MyFile;
	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		sClient Client;
		string Line;
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}
string ConvertRecordToline(sClient Client, string Delim = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Delim;
	stClientRecord += Client.PinCode + Delim;
	stClientRecord += Client.Name + Delim;
	stClientRecord += Client.Phone + Delim;
	stClientRecord += to_string(Client.AccountBalance) + Delim;
	return stClientRecord;
}
vector<sClient>SaveClientsDataToFile(string FileName, vector<sClient>& vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient& C : vClients)
		{
			if (C.MarkForDelete == false)
			{
				DataLine = ConvertRecordToline(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}
bool FindClientByAccountNumberAndPIN(string AccountNumber, string PIN, sClient& Client)
{

	vector<sClient>vClients = LoadClienstDataFromFile(ClientsFileName);

	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber && C.PinCode == PIN)
		{
			Client = C;
			return true;
		}
	}
	return false;

}
bool LoadClientInfo(string AccountNumber, string PIN)
{
	if (FindClientByAccountNumberAndPIN(AccountNumber, PIN, CurrentClient))
		return true;
	else
		return false;
}
bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector<sClient>& vClients)
{

	char Answer = 'n';
	cout << "\n\nAre you sure you want perform this transaction? y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientsDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
				return true;
			}
		}
		return false;
	}

}

short GetQuickWithDrawAmount(short QuickWithDrawOption)
{
	switch (QuickWithDrawOption)
	{
	case 1:
		return 20;
	case 2:
		return 50;
	case 3:
		return 100;
	case 4:
		return 200;
	case 5:
		return 400;
	case 6:
		return 600;
	case 7:
		return 800;
	case 8:
		return 1000;
	default:
		return 0;
	}
}
bool FindClientByAccountNumber(string AccountNumber, vector<sClient>& vClients, sClient& Client)
{


	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}
	}
	return false;

}
void ShowWithDrawScreen()
{
	int WithDrawBalance = ReadWithDrawAmont();
	if (WithDrawBalance > CurrentClient.AccountBalance)
	{
		cout << "\nThe amount exceeds your balance, make another choice.\n";
		cout << "Press any key to continue....";
		system("pause>0");
		ShowNormalWithdrawScreen();
		return;
	}
	vector<sClient>vClients = LoadClienstDataFromFile(ClientsFileName);
	DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber,
		WithDrawBalance * -1, vClients);
	CurrentClient.AccountBalance -= WithDrawBalance;

}
void PerformDepositOption()
{
	double DepositAmount = ReadDepositAmount();
	vector<sClient>vClients = LoadClienstDataFromFile(ClientsFileName);
	DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber,
		DepositAmount, vClients);
	CurrentClient.AccountBalance += DepositAmount;

}
void ShowDepositScreen()
{
	system("cls");
	cout << "===========================================================\n";
	cout << "\t\tDeposit Screen \t\t\t\n";
	cout << "===========================================================\n";
	
	PerformDepositOption();

}
void ShowNormalWithdrawScreen()
{
	system("cls");

	cout << "===========================================================\n";
	cout << "\t\tNormal Withdraw Screen \n";
	cout << "===========================================================\n";

	ShowWithDrawScreen();

}
void ShowCheckBalanceScreen()
{
	system("cls");
	cout << "===========================================================\n";
	cout << "\t\tCheck Balance Screen \n";
	cout << "===========================================================\n";
	cout << "Your Balance is " << CurrentClient.AccountBalance << "\n";
	

}
void PerformQuickWithdrawOption(short  QuickWithDrawOption)
{
	if (QuickWithDrawOption == 9)//Exit
		return;
		short WithDrawBalance = GetQuickWithDrawAmount(QuickWithDrawOption);
		if (WithDrawBalance > CurrentClient.AccountBalance)
		{
			cout << "\nThe amount exceeds your balance, make another choice.\n";
			cout << "Press any key to continue....";
			system("pause>0");
			ShowQuickWithdrawScreen();
			return;
		}
	vector<sClient>vClients = LoadClienstDataFromFile(ClientsFileName);
	DepositBalanceToClientByAccountNumber(CurrentClient.AccountNumber,
		WithDrawBalance * -1, vClients);
	CurrentClient.AccountBalance -= WithDrawBalance;

}
void PreformMainMenueOption(enMainMenueOptions MainMenueOption)
{
	switch (MainMenueOption)
	{
	case enMainMenueOptions::eQuickWithdraw:
	{
		system("cls");
		ShowQuickWithdrawScreen();
		GoBackToMainMenueScreen();
		break;
	}
	case enMainMenueOptions::eNormalWithdraw:
	{
		system("cls");
		ShowNormalWithdrawScreen();
		GoBackToMainMenueScreen();
		break;
	}
	case enMainMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToMainMenueScreen();
		break;
	}
	case enMainMenueOptions::eCheckBalance:
	{
		system("cls");
		ShowCheckBalanceScreen();
		GoBackToMainMenueScreen();
		break;
	}
	
	case enMainMenueOptions::eLogOut:
	{
		system("cls");
		
		Login();

		break;
	}

	}
}

void ShowQuickWithdrawScreen()
{
	system("cls");

	cout << "===========================================================\n";
	cout << "\t\tQuick Withdraw \t\t\t\n";
	cout << "===========================================================\n";
	cout << "===========================================================\n";
	cout << "\t[1] 20\t\t[2] 50\n";
	cout << "\t[3] 100\t\t[4] 200\n";
	cout << "\t[5] 400\t\t[6] 600\n";
	cout << "\t[7] 800\t\t[8] 1000\n";
	cout << "\t[9] Exit.\n";
	cout << "===========================================================\n";
	cout << "Your Balance is " << CurrentClient.AccountBalance;
	PerformQuickWithdrawOption(ReadQuickWithdrawOption());

}
void ShowMainMenue()
{

	system("cls");

	cout << "===========================================================\n";
	cout << "\t\t ATM Main Menue Screen \t\t\t\n";
	cout << "===========================================================\n";
	cout << "\t[1] Quick Withdraw. \n";
	cout << "\t[2] Normal Withdraw. \n";
	cout << "\t[3] Deposit. \n";
	cout << "\t[4] Check Balance. \n";
	cout << "\t[5] Logout. \n";
	cout << "===========================================================\n";

	PreformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}
void Login()
{
	bool LoginFaild = false;
	string Username, PIN;
	do
	{
		system("cls");

		cout << "\n__________________________________\n";
		cout << "\tLogin Screen";
		cout << "\n__________________________________\n";

		if (LoginFaild)
		{
			cout << "Invalid Account Number/PinCode!\n";
		}
		cout << "Enter Account Number? ";
		cin >> Username;

		cout << "Enter PIN? ";
		cin >> PIN;

		LoginFaild = !LoadClientInfo(Username, PIN);

	} while (LoginFaild);
	ShowMainMenue();
}

int main()
{
	Login();
	system("pause>0");
	return 0;
}