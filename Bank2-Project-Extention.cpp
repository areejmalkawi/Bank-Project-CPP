#include<iostream>
#include<iomanip>
#include<fstream>
#include<vector>
#include<string>

using namespace std;

string ClientsFileName = "Clients.txt";

void ShowMainMenu();
void ShowTransactionsMenu();

struct stClient {

	string AccountNumber = "";
	string PINCode = "";
	string Name = "";
	string Phone = "";
	double Balance = 0;
	bool DeleteRecord = false;
};

enum enMainMenuOptions {
	eListClients = 1, eAddNewClient = 2,
	eDeleteClient = 3, eUpdateClient = 4,
	eFindClient = 5, eTransactions = 6, 
	eExit = 7
};

enum enTransactionsMenuOptions {
	eDeposit = 1, eWithDraw = 2, 
	eTotalBalances = 3, eBackToMainMenu = 4 
};

vector <string> SplitText(string S1, string dilem) {

	vector <string> vString;

	short pos = 0;
	string sWord;

	while ((pos = S1.find(dilem)) != std::string::npos) {

		sWord = S1.substr(0, pos);

		if (sWord != "") {

			vString.push_back(sWord);
		}

		S1.erase(0, pos + dilem.length());
	}

	if (S1 != "") {

		vString.push_back(S1);
	}

	return vString;
}


stClient ConvertLineToRecord(string stLine, string Separator = "#//#") {

	stClient Client;
	vector <string> vLine = SplitText(stLine, Separator);

	Client.AccountNumber = vLine[0];
	Client.PINCode = vLine[1];
	Client.Name = vLine[2];
	Client.Phone = vLine[3];
	Client.Balance = stod(vLine[4]);

	return Client;

}

vector <stClient> LoadClientsDataFromFile() {

	vector <stClient> vClients;
	stClient MyClient;

	fstream Clients;
	Clients.open("Clients.txt", ios::in);

	if (Clients.is_open()) {

		string Line;

		while (getline(Clients, Line)) {

			MyClient = ConvertLineToRecord(Line, "#//#");
			vClients.push_back(MyClient);
		}

		Clients.close();
	}

	return vClients;
}

void PrintClientTableRecord(stClient ClientData) {

	cout << "|" << setw(15) << left << ClientData.AccountNumber;
	cout << "|" << setw(10) << left << ClientData.PINCode;
	cout << "|" << setw(40) << left << ClientData.Name;
	cout << "|" << setw(12) << left << ClientData.Phone;
	cout << "|" << setw(12) << left << ClientData.Balance;

}

void ShowClientsDataTable() {

	vector <stClient> vClients = LoadClientsDataFromFile();

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)\t\t\t\t";
	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "|" << setw(15) << left << "Account Number";
	cout << "|" << setw(10) << left << "PIN Code";
	cout << "|" << setw(40) << left << "Client Name";
	cout << "|" << setw(12) << left << "Phone";
	cout << "|" << setw(12) << left << "Balance";

	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	for (stClient& ClientData : vClients) {

		PrintClientTableRecord(ClientData);
		cout << endl;
	}


	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";


}

bool CheckIfAccountNumberExistsInFile(string FileName, string AccountNumber) {

	vector <stClient> vClients;
	fstream Clients;
	Clients.open(FileName, ios::in);

	if (Clients.is_open()) {

		string Line;
		while (getline(Clients, Line)) {
			stClient Client;
			Client = ConvertLineToRecord(Line);

			if (Client.AccountNumber == AccountNumber) {

				return true;

			}
			vClients.push_back(Client);
		}

		Clients.close();
	}

	return false;
}

string ConvertRecordToLine(stClient Client, string Separator = "#//#") {

	string RecordsLine = "";

	RecordsLine += Client.AccountNumber + Separator;
	RecordsLine += Client.PINCode + Separator;
	RecordsLine += Client.Name + Separator;
	RecordsLine += Client.Phone + Separator;
	RecordsLine += to_string(Client.Balance);

	return RecordsLine;
}


stClient ReadNewClientData() {

	stClient Client;

	cout << "Enter Account Number : ";
	getline(cin >> ws, Client.AccountNumber);

	while (CheckIfAccountNumberExistsInFile(ClientsFileName, Client.AccountNumber)) {

		cout << "\nClient With [" << Client.AccountNumber << "] Already Exisits ";
		cout << "Enter Another Account Number : ";
		getline(cin, Client.AccountNumber);
	}


	cout << "Enter PIN Code : ";
	getline(cin, Client.PINCode);

	cout << "Enter your Name : ";
	getline(cin, Client.Name);

	cout << "Enter Your Phone : ";
	getline(cin, Client.Phone);

	cout << "Enter Your Balance : ";
	cin >> Client.Balance;

	return Client;
}

void AddLineToFile(string stringClient, string FileName) {

	fstream Client;
	Client.open(FileName, ios::out | ios::app);

	if (Client.is_open()) {

		Client << stringClient << endl;
		Client.close();

	}
}

string AddNewClient() {


	string stringClient = "";

	stringClient = ConvertRecordToLine(ReadNewClientData());
	AddLineToFile(stringClient, ClientsFileName);

	return stringClient;

}

void AddNewClients() {

	char AddMore = 'y';

	do {

		cout << "\nAdding New Client : \n\n";

		AddNewClient();

		cout << "\n\nClient Added Succesfully! Do You Want To Add More Clients? ";
		cin >> AddMore;
	} while (tolower(AddMore) == 'y');

}

string ReadString() {

	string S1;

	cout << "Please Enter Account Number : ";
	getline(cin >> ws, S1);

	return S1;
}

void PrintRecord(stClient Client) {

	cout << "\nThe Following Are The Client Detailes : \n";
	cout << "------------------------------------------------\n";
	cout << "AccountNumber:" << Client.AccountNumber << endl;
	cout << "PIN Code     :" << Client.PINCode << endl;
	cout << "Name         :" << Client.Name << endl;
	cout << "Phone        :" << Client.Phone << endl;
	cout << "Accout Balance :" << Client.Balance << endl;


}


bool FindClientByAccountNumber(stClient& Client, string AccountNumber, vector <stClient> vClient) {


	for (stClient& EachClient : vClient) {

		if (EachClient.AccountNumber == AccountNumber) {

			Client = EachClient;
			return true;
		}
	}

	return false;
}

bool MarkRecordIfDelete(string AccountNumber, vector <stClient>& vClient) {



	for (stClient& Line : vClient) {

		if (Line.AccountNumber == AccountNumber) {

			Line.DeleteRecord = true;
			return true;
		}

	}

	return false;
}

vector <stClient> DeleteRecordFromFile(string FileName, vector <stClient> vClient) {

	fstream MyClient;
	MyClient.open(FileName, ios::out);

	if (MyClient.is_open()) {

		string Line;
		for (stClient& Client : vClient) {

			if (Client.DeleteRecord != true) {

				MyClient << ConvertRecordToLine(Client) << endl;
			}
		}

		MyClient.close();
	}

	return vClient;
}

bool DeleteClientByAccountNumber(stClient Client, string AccountNumber) {

	char SureToDelete = 'n';
	vector <stClient> vClient = LoadClientsDataFromFile();

	if (FindClientByAccountNumber(Client, AccountNumber, vClient)) {

		PrintRecord(Client);

		cout << "\nAre You Sure To Delete This Client ? (y or n) ? ";
		cin >> SureToDelete;

		if (tolower(SureToDelete) == 'y') {
			MarkRecordIfDelete(AccountNumber, vClient);
			DeleteRecordFromFile(ClientsFileName, vClient);

			vClient = LoadClientsDataFromFile();

			cout << "\nClient Deleted Succesfully!" << endl;
		}

		return true;

	}
	else {
		cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
	}

	return false;
}

void ReadTheUpdatedRecord(stClient& EachClient, string AccountNumber) {

	EachClient.AccountNumber = AccountNumber;

	cout << "Enter PIN Code : ";
	getline(cin >> ws, EachClient.PINCode);


	cout << "Enter Name : ";
	getline(cin, EachClient.Name);


	cout << "Enter Phone : ";
	getline(cin, EachClient.Phone);


	cout << "Enter Balance : ";
	cin >> EachClient.Balance;


}


vector <stClient> SaveTheUpdatedDataToFile(string FileName, vector <stClient> vClients) {

	fstream MyClient;
	MyClient.open(FileName, ios::out);

	if (MyClient.is_open()) {

		for (stClient& Client : vClients) {

			MyClient << ConvertRecordToLine(Client) << endl;
		}

		MyClient.close();
	}

	return vClients;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <stClient> vClients) {

	char UpdateData = 'n';
	stClient Client;

	if (FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		PrintRecord(Client);

		cout << "\nAre You Sure You Want To Update This Client Data ? (y/n) ";
		cin >> UpdateData;

		if (tolower(UpdateData) == 'y') {

			for (stClient& EachClient : vClients) {

				if (EachClient.AccountNumber == AccountNumber) {

					ReadTheUpdatedRecord(EachClient, AccountNumber);
					break;
				}
			}

			SaveTheUpdatedDataToFile(ClientsFileName, vClients);

			vClients = LoadClientsDataFromFile();

			cout << "\nClient Updated Succesfully!\n";

			return true;
		}

	}
	else {

		cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
		return false;
	}
}

double ReadAmount(string Message) {

	double Amount;
	cout << Message << " ";
	cin >> Amount;

	return Amount;
}

void DepositByAccountNumber(stClient &Client, string AccountNumber, vector <stClient> vClients) {

	double DepositAmount = ReadAmount("\nPlease enter Deposit Amount?");

	char SureToDeposit = 'n';
	cout << "\nAre You Sure To Perform This Transacton ? (y/n)? ";
	cin >> SureToDeposit;

	if (tolower(SureToDeposit) == 'y') {

		for (stClient& EachClient : vClients) {

			if (EachClient.AccountNumber == AccountNumber) {
				EachClient.Balance += DepositAmount;
				Client = EachClient;
				break;
			}
		}
		SaveTheUpdatedDataToFile(ClientsFileName, vClients);
	}

}


void ShowDepositScreen() {

	cout << "\n------------------------------------------\n";
	cout << "\t\tDeposit Screen";
	cout << "\n------------------------------------------\n";

	string AccountNumber = ReadString();
	stClient Client;
	vector <stClient> vClients = LoadClientsDataFromFile();

	while(!FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		cout << "\nClient with [" << AccountNumber << "] Does Not Exist!\n";
		AccountNumber = ReadString();
	}

	PrintRecord(Client);

	DepositByAccountNumber(Client ,AccountNumber, vClients);

	cout << "\nDone Succesfully. The Updated Balance Is : " << Client.Balance << endl;
}


void WithdrawByAccountNumber(stClient& Client, string AccountNumber, vector <stClient> vClients) {

	double WithdrawAmount = ReadAmount("\nPlease enter withdraw Amount?");

	char SureToWithdraw = 'n';

	while (Client.Balance < WithdrawAmount) {
		cout << "Amount Exceeds The Balance, You Can Withdraw Up To "
			<< Client.Balance << endl;
		WithdrawAmount = ReadAmount("\nPlease Enter Another Amount? ");
	}
	
	cout << "\nAre You Sure To Perform This Transacton ? (y/n)? ";
	cin >> SureToWithdraw;

	if (tolower(SureToWithdraw) == 'y') {
		for (stClient& EachClient : vClients) {

			if (EachClient.AccountNumber == AccountNumber) {

				EachClient.Balance -= WithdrawAmount;
				Client = EachClient;
				SaveTheUpdatedDataToFile(ClientsFileName, vClients);
				break;

			}

		}
	}

}

void ShowWhithdrawScreen() {

	cout << "\n------------------------------------------\n";
	cout << "\t\tDeposit Screen";
	cout << "\n------------------------------------------\n";

	string AccountNumber = ReadString();
	stClient Client;
	vector <stClient> vClients = LoadClientsDataFromFile();

	while (!FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		cout << "\nClient with [" << AccountNumber << "] Does Not Exist!\n";
		AccountNumber = ReadString();
	}

	PrintRecord(Client);

	WithdrawByAccountNumber(Client, AccountNumber, vClients);

	cout << "\nDone Succesfully. The Updated Balance Is : " << Client.Balance << endl;
}




void PrintTotalBalanceRecord(stClient ClientData) {

	cout << "|" << setw(15) << left << ClientData.AccountNumber;
	cout << "|" << setw(40) << left << ClientData.Name;
	cout << "|" << setw(12) << left << ClientData.Balance;

}

double CalculateTotalBalancesSum(vector <stClient> vClients) {

	double Sum = 0;

	for (stClient& EachClient : vClients) {

		Sum += EachClient.Balance;
	}

	return Sum;
}

void ShowTotalBlalancesTable() {

	vector <stClient> vClients = LoadClientsDataFromFile();

	cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s)\t\t\t\t";
	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "|" << setw(15) << left << "Account Number";
	cout << "|" << setw(40) << left << "Client Name";
	cout << "|" << setw(12) << left << "Balance";

	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	for (stClient& ClientData : vClients) {

		PrintTotalBalanceRecord(ClientData);
		cout << endl;
	}


	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "\n\t\t\t\t\tTotalBalances = " << CalculateTotalBalancesSum(vClients) << endl;

}


void GoBackToTransactionsMenu() {

	cout << "\nPress Any Key To Go Back To Transactions Menu ... ";
	system("pause>0");
	system("cls");
	ShowTransactionsMenu();
}

short ReadTransactionsMenuOption() {

	short TChoice = 0;
	cout << "Choose What do You Want to Do ? ";
	cin >> TChoice;

	return TChoice;
}

void PerformTransactionsMenuOption(enTransactionsMenuOptions TransactionOption) {

	switch (TransactionOption) {

	case(enTransactionsMenuOptions::eDeposit):
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionsMenu();
		break;

	case(enTransactionsMenuOptions::eWithDraw):
		system("cls");
		ShowWhithdrawScreen();
		GoBackToTransactionsMenu();
		break;

	case(enTransactionsMenuOptions::eTotalBalances):
		system("cls");
		ShowTotalBlalancesTable();
		GoBackToTransactionsMenu();
		break;

	case(enTransactionsMenuOptions::eBackToMainMenu):
		system("cls");
		ShowMainMenu();
		break;
	}
}

void ShowTransactionsMenu() {

	system("cls");
	cout << "============================================\n";
	cout << "\tTransactions Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] Withdraw.\n";
	cout << "\t[3] Total Balances.\n";
	cout << "\t[4] Main Menu.\n";
	cout << "============================================\n";

	PerformTransactionsMenuOption((enTransactionsMenuOptions)ReadTransactionsMenuOption());
}

void ShowAddNewClientsScreen() {

	cout << "-----------------------------------\n";
	cout << "\tAdd New Client Screen\n";
	cout << "-----------------------------------\n";

	AddNewClients();

}

void ShowDeleteClientScreen() {

	cout << "-----------------------------------\n";
	cout << "\tDelete Client Screen\n";
	cout << "-----------------------------------\n";

	stClient Client;
	string AccountNumber = ReadString();

	DeleteClientByAccountNumber(Client, AccountNumber);

}

void ShowUpdateClientScreen() {

	cout << "-----------------------------------\n";
	cout << "\tUpdate Client Screen\n";
	cout << "-----------------------------------\n";

	vector <stClient> vClients = LoadClientsDataFromFile();
	string AccountNumber = ReadString();

	UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowFindClientScreen() {

	cout << "-----------------------------------\n";
	cout << "\tUpdate Client Screen\n";
	cout << "-----------------------------------\n";

	string AccountNumber = ReadString();
	stClient Client;
	vector <stClient> vClients = LoadClientsDataFromFile();

	if (FindClientByAccountNumber(Client, AccountNumber, vClients)) {

		PrintRecord(Client);
	}
	else {
		cout << "Client Not Found!\n";
	}

}

void ShowEndScreen() {

	cout << "-----------------------------------\n";
	cout << "\tProgram Ends :-)\n";
	cout << "-----------------------------------\n";
}


void GoBackToMainMenu() {

	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ShowMainMenu();
}

short ReadMainMenuOption() {

	short Choice = 0;
	cout << "Choose What Do You Want to Do : ";
	cin >> Choice;

	return Choice;
}


void PerformMainMenuOption(enMainMenuOptions MainMenuOption) {

	switch (MainMenuOption) {

	case(enMainMenuOptions::eListClients):
		system("cls");
		ShowClientsDataTable();
		GoBackToMainMenu();
		break;


	case(enMainMenuOptions::eAddNewClient):

		system("cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenu();
		break;

	case(enMainMenuOptions::eDeleteClient):

		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenu();
		break;

	case(enMainMenuOptions::eUpdateClient):

		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenu();
		break;

	case(enMainMenuOptions::eFindClient):

		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenu();
		break;

	case(enMainMenuOptions::eTransactions):
		system("cls");
		ShowTransactionsMenu();
		break;

	case(enMainMenuOptions::eExit):
		system("cls");
		ShowEndScreen();
		break;
	}
}

void ShowMainMenu() {

	system("cls");
	cout << "============================================\n";
	cout << "\t\tMain Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1]Show Client List.\n";
	cout << "\t[2]Add New Client.\n";
	cout << "\t[3]Delete Client.\n";
	cout << "\t[4]Update Client Info.\n";
	cout << "\t[5]Find Client.\n";
	cout << "\t[6]Transactions.\n";
	cout << "\t[7]Exit.\n";
	cout << "============================================\n";

	PerformMainMenuOption((enMainMenuOptions)ReadMainMenuOption());
}

int main() {

	ShowMainMenu();
	system("pause>0");
	return 0;
}