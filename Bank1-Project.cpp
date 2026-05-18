#include<iostream>
#include<iomanip>
#include<fstream>
#include<vector>
#include<string>

using namespace std;

string ClientsFileName = "Clients.txt";

struct stClient {

	string AccountNumber = "";
	string PINCode = "";
	string Name = "";
	string Phone = "";
	double Balance = 0;
	bool DeleteRecord = false;
};

enum enBankClient { Show = 1, Add = 2, Delete = 3, Update = 4, Find = 5, Exit = 6};

void ChooseFromMenu();

void ShowMenu() {

	cout << "============================================\n";
	cout << "\t\tMain Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1]Show Client List.\n";
	cout << "\t[2]Add New Client.\n";
	cout << "\t[3]Delete Client.\n";
	cout << "\t[4]Update Client Info.\n";
	cout << "\t[5]Find Client.\n";
	cout << "\t[6]Exit.\n";
	cout << "============================================\n";
	cout << "Choose What Do You Want To Do? [1 - 6]? ";
}

enBankClient ReadMenuChoice() {

	short Choice;

	ShowMenu();
	cin >> Choice;

	return (enBankClient)Choice;
}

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

void ShowClientsDataTable(vector <stClient> vClient) {

	system("cls");

	cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ") Client(s)\t\t\t\t";
	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "|" << setw(15) << left << "Account Number";
	cout << "|" << setw(10) << left << "PIN Code";
	cout << "|" << setw(40) << left << "Client Name";
	cout << "|" << setw(12) << left << "Phone";
	cout << "|" << setw(12) << left << "Balance";

	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	for (stClient& ClientData : vClient) {

		PrintClientTableRecord(ClientData);
		cout << endl;
	}


	cout << "\n__________________________________________________________________";
	cout << "______________________________\n";

	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ChooseFromMenu();
}

bool FindClientByAccountNumber(stClient &Client, string AccountNumber) {

	vector <stClient> vClients = LoadClientsDataFromFile();

	for (stClient& EachClient : vClients) {

		if (EachClient.AccountNumber == AccountNumber) {

			Client = EachClient;
			return true;
		}
	}

	return false;
}


stClient ReadOneClient() {

	stClient Client;

	cout << "Enter Account Number : ";

	getline(cin >> ws, Client.AccountNumber);

	while(FindClientByAccountNumber(Client, Client.AccountNumber)) {

		cout << "Client With (" << Client.AccountNumber << ") Already Exists, ";
		cout << "Enter Another Account Number? ";
		getline(cin >> ws, Client.AccountNumber);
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


string ConvertRecordToLine(stClient Client, string Separator = "#//#") {

	string RecordsLine = "";

	RecordsLine += Client.AccountNumber + Separator;
	RecordsLine += Client.PINCode + Separator;
	RecordsLine += Client.Name + Separator;
	RecordsLine += Client.Phone + Separator;
	RecordsLine += to_string(Client.Balance);

	return RecordsLine;
}


void AddLineToFile(string stringClient, string FileName) {

	fstream Client;
	Client.open(FileName, ios::out | ios::app);

	if (Client.is_open()) {

		Client << stringClient << endl;
		Client.close();

	}
}

string AddOneClientLine() {


	string stringClient = "";

	stringClient = ConvertRecordToLine(ReadOneClient());
	AddLineToFile(stringClient, ClientsFileName);

	return stringClient;

}


void AddClients() {


	char AddMore = 'y';

	do {

		system("cls");
		cout << "---------------------------------\n";
		cout << "\tAdd New Clients Screen\n";
		cout << "---------------------------------";
		cout << "\nAdding New Client : \n\n";

		AddOneClientLine();
		
		cout << "\n\nClient Added Succesfully! Do You Want To Add More Clients? ";
		cin >> AddMore;
	} while (tolower(AddMore) == 'y');


	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ChooseFromMenu();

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

vector <stClient> SaveTheUpdatedDataToFile(string FileName, vector <stClient> vClient) {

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

void PrintRecord(stClient Client) {

	cout << "\nThe Following Are The Client Detailes : \n";
	cout << "-----------------------------------------------\n";
	cout << "AccountNumber:" << Client.AccountNumber << endl;
	cout << "PIN Code     :" << Client.PINCode << endl;
	cout << "Name         :" << Client.Name << endl;
	cout << "Phone        :" << Client.Phone << endl;
	cout << "Accout Balance :" << Client.Balance << endl;
	cout << "------------------------------------------------\n";


}

string ReadString() {

	string S1;

	cout << "Please Enter Account Number : ";
	getline(cin >> ws, S1);

	return S1;
}



void DeleteClientByAccountNumber(vector <stClient> vClients) {

	stClient Client;

	system("cls");
	cout << "---------------------------------\n";
	cout << "\tDelete Client Screen\n";
	cout << "---------------------------------\n";

	string AccountNumber = ReadString();

	char SureToDelete = 'y';

	if (FindClientByAccountNumber(Client, AccountNumber)) {

		PrintRecord(Client);

		cout << "\nAre You Sure To Delete This Client ? (y or n) ? ";
		cin >> SureToDelete;

		if (tolower(SureToDelete) == 'y') {
			MarkRecordIfDelete(AccountNumber, vClients);
			SaveTheUpdatedDataToFile(ClientsFileName, vClients);

			vClients = LoadClientsDataFromFile();

			cout << "\nClient Deleted Succesfully!" << endl;
		}


	}
	else {
		cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
	}


	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ChooseFromMenu();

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


void UpdateClientByAccountNumber(vector <stClient> vClients) {

	system("cls");
	cout << "---------------------------------\n";
	cout << "\tUpdate Client Screen\n";
	cout << "---------------------------------\n";

	char UpdateData = 'n';
	stClient Client;

	string AccountNumber = ReadString();

	if (FindClientByAccountNumber(Client, AccountNumber)) {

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

		}

	}
	else {

		cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";

	}

	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ChooseFromMenu();
}


void FindClientMenuChoice() {

	system("cls");
	cout << "---------------------------------\n";
	cout << "\tFind Client Screen\n";
	cout << "---------------------------------\n";

	string AccountNumber = ReadString();
	stClient Client;

	if (FindClientByAccountNumber(Client, AccountNumber)) {

		PrintRecord(Client);
	}
	else {

		cout << "\nClient With Account Number (" << AccountNumber << ") Not Found!\n";
	}

	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ChooseFromMenu();
}

void ExitProgram() {
	system("cls");
	cout << "\n---------------------------------\n";
	cout << "\tProgram Ends :-)\n";
	cout << "---------------------------------\n";
}

void ChooseFromMenu() {

	enBankClient BankChoise;

	vector <stClient> vClients = LoadClientsDataFromFile();

	BankChoise = ReadMenuChoice();

	switch (BankChoise) {

	case(enBankClient::Show):

		ShowClientsDataTable(vClients);
		break;

	case(enBankClient::Add):
		AddClients();
		break;

	case(enBankClient::Delete):
		DeleteClientByAccountNumber(vClients);
		break;

	case(enBankClient::Update):
		UpdateClientByAccountNumber(vClients);
		break;

	case(enBankClient::Find):
		FindClientMenuChoice();
		break;

	case(enBankClient::Exit):
		ExitProgram();
		break;

	}
}


int main() {

	ChooseFromMenu();

	system("pause>0");
}