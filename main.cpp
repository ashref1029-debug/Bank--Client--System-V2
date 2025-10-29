#include<iostream>
#include<iomanip>
#include<fstream>
#include<vector>
#include<string>
using namespace std;
const string ClientsFileName = "File.text";
const string UsersFileName = "FUsers.text";

enum  enMainMenueOptions 
{
	  eListClients = 1, eFindClient =  2, eAddClient =   3
	, eUpdateClient = 4, eDeleteClient = 5, eTransactionMenue = 6
	, eManageUsers = 7
};
enum enUserOption {ListUsers=1,AddUser=2,DeleteUser=3,UpdateUser=4,FindUser=5};
enum enMainMenuePermitions
{
	eAll = -1, pListClients = 2, pAddNewClient = 2, pDeleteClient = 4,
	pUpdateClents = 8, pFindClient = 16, pTransactions = 32, ManageUsers = 64
};

struct stClient
{
	string AccountNumber;
	string PinCode;
	string name;
	string phone;
	float AccountBalance;
	bool MarkeForDelete = false;
};
struct stUsers
{
	string UserName;
	string Passowrd;
	short Permitions;
	bool MarkForDelete = false;
};
stUsers  CurrentUser;


short ReadMainMenueOption()
{
	short Option; cout << "\n\t\t\tChoose  ? [1] to [8] ?"; cin >> Option;

	while (Option < 1 || Option >8)
	{
		cout << "\t\t\t-***! This Option not exist ?  "; cin >> Option;
	}

	return Option;
}
short ReadTransactionMenueOption()
{
	short Option; cout << "\n\t\t\tChoose  ? [1] to [4] ?"; cin >> Option;

	while (Option < 1 || Option >4)
	{
		cout << "\t\t\t-***! This Option not exist ?  "; cin >> Option;
	}

	return Option;
}

void FillClientsFileWithDummyData(string FileName)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);
	vector<stClient> vClients; string Line;


	if (MyFile.is_open())
	{
		MyFile << "A101|#|1234|#|Ahmed Ali|#|777123456|#|2500.75\n";
		MyFile << "A102|#|4321|#|Mona Saleh|#|778654321|#|1830.50\n";
		MyFile << "A103|#|5678|#|Khaled Omar|#|733987654|#|920.00\n";
		MyFile << "A104|#|8765|#|Sara Nasser|#|735112233|#|10450.25\n";
		MyFile << "A105|#|9999|#|Yousef Hassan|#|711445566|#|570.10\n";
		MyFile << "A106|#|1111|#|Laila Ahmed|#|734778899|#|2100.00\n";
		MyFile << "A107|#|2222|#|Omar Saeed|#|736990011|#|4899.99\n";
		MyFile << "A108|#|3333|#|Hana Fares|#|739002244|#|120.75\n";
		MyFile << "A109|#|4444|#|Nour Al-Harbi|#|737665544|#|845.00\n";
		MyFile << "A110|#|5555|#|Tariq Zaid|#|738776655|#|30000.00\n";
	}
	MyFile.close();

}
void FillUsersFileWithDummyData(string FileName)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);
	vector<stClient> vClients; string Line;


	if (MyFile.is_open())
	{
		MyFile << "User1|#|1234|#|-1\n";
		MyFile << "User2|#|1234|#|-1\n";
		MyFile << "User3|#|1234|#|-1\n";
		MyFile << "User4|#|1234|#|-1\n";

	}
	MyFile.close();

}


vector<string> SplitString(string st, string delim = " ")
{

	short pos = 0;
	string word = "";
	vector<string> v_st;

	while ((pos = st.find(delim)) != string::npos)
	{

		word = st.substr(0, pos);

		if (word != "")
			v_st.push_back(word);
		st.erase(0, pos + delim.length());

	}

	if (st != "")
		v_st.push_back(st);

	return v_st;
}
stClient ConvertLineToRecord(string Line)
{
	vector<string> vLine = SplitString(Line, "|#|");
	stClient client;

	client.AccountNumber = vLine[0];
	client.PinCode = vLine[1];
	client.name = vLine[2];
	client.phone = vLine[3];
	client.AccountBalance = stof(vLine[4]);

	return client;
}
vector<stClient> LoadClientsFromFile(string FileName)
{
	fstream MyFile;
	vector<stClient> vClients; string Line;


	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		while (getline(MyFile, Line))
		{
			vClients.push_back(ConvertLineToRecord(Line));
		}

    MyFile.close();
	return vClients;
	}
	
}
string ConvertRecordToLine(stClient Client, string sep = "|#|")
{
	string Record = "";

	Record += Client.AccountNumber + sep;
	Record += Client.PinCode + sep;
	Record += Client.name + sep;
	Record += Client.phone + sep;
	Record += to_string(Client.AccountBalance);

	return Record;

}
bool CheckIsClientExistByAccountNumber(string AccNumber, string ClientsFileName)
{
	fstream MyFile;
	vector<stClient> vClients = LoadClientsFromFile(ClientsFileName);

	MyFile.open(ClientsFileName, ios::in);


		for (stClient& C : vClients)
		{
			if (C.AccountNumber == AccNumber)
			{
				return true;
			}
		}


	return false;
}
stClient ReadNewClient()
{
	stClient Client;

	cout << "Please enter Client Data: \n\n";

	cout << "Acc. Number  :"; getline(cin >> ws, Client.AccountNumber);

	while (CheckIsClientExistByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "Client with [" << Client.AccountNumber << "] already exists, Enter another Account Number \n";
		getline(cin >> ws, Client.AccountNumber);
	}

	cout << "PinCode      :"; getline(cin, Client.PinCode);
	cout << "Name         :"; getline(cin, Client.name);
	cout << "Phone        :"; getline(cin, Client.phone);
	cout << "Acc.Balance :"; cin >> Client.AccountBalance;

	return Client;
}
bool CheckAccessPermitions(enMainMenuePermitions Permi)
{
	if (CurrentUser.Permitions==-1 || Permi & CurrentUser.Permitions== Permi)
		return true;
	else
	{
		system("cls");
		cout << "------------------------------------------" << endl;
		cout << "Access Denied,\n";
		cout << "You don't Have Permition to Do this,\n";
		cout << "Please Conact your Admin,\n";
		cout << "------------------------------------------\n" << endl;
		return false;

	}
}


void MainMenueScreen();
void MangeUsersMenue();
void TransactionsMenue();

void GoBackToUsersMenue()
{
	cout << "\n\n Go Back to User Menue ...";
	system("pause>o");
	MangeUsersMenue();
}
void GoBackToMainMenue()
{
	cout << "\n\n Go Back to Main Menue ...";
	system("pause>o");
	MainMenueScreen();
}
void BackToTransactionsMenue()
{
	cout << "\n\n Go Back ToTransactions Menue ...";
	system("pause>o");
	TransactionsMenue();
}


void PrintClientRecord(stClient Client)
{
	cout << "\t\t\t" <<
		"| " << setw(13) << left << Client.AccountNumber <<
		"| " << setw(9) << left << Client.PinCode <<
		"| " << setw(15) << left << Client.name <<
		"| " << setw(9) << left << Client.phone <<
		"| " << setw(9) << left << Client.AccountBalance << endl;
}
void ClientsListScreen()
{

	if (!CheckAccessPermitions(enMainMenuePermitions::pListClients)) return;

	vector<stClient> Clients = LoadClientsFromFile(ClientsFileName);

	cout << "\n \t\t\t           Clients List  (" << Clients.size() << ")  Client(s).";

	cout << "\n\t\t\t____________________________________________________________________________\n" << endl;
	cout << "\t\t\t"
		"| " << setw(13) << left << "Acc.Number" <<
		"| " << setw(9) << left << "PinCode" <<
		"| " << setw(15) << left << "FullName" <<
		"| " << setw(9) << left << "Phone" <<
		"| " << setw(9) << left << "Acc.Balance" << endl;
	cout << "\t\t\t____________________________________________________________________________" << endl;


	if (Clients.size() != 0)
	{
		for (stClient& C : Clients)
		{
			PrintClientRecord(C);
		}
		cout << "\t\t\t____________________________________________________________________________" << endl;
	}
	else
	{
		cout << "\n\t\t\tThers is not any Client in File :-( " << endl;
	}

}

void PrintClientCard(stClient Client)
{
	cout << "\nThe folowing are the Client details: ";
	cout << "\n---------------------------------------";
	cout << "Acc. Number  :" << Client.AccountNumber << endl;

	cout << "PinCode      :" << Client.PinCode << endl;
	cout << "Name         :" << Client.name << endl;
	cout << "Phone        :" << Client.phone << endl;
	cout << "Acc.Balance :" << Client.AccountBalance << endl;
	cout << "---------------------------------------\n";

}
bool FindClientByAccNumber(string AccNumber, vector<stClient> vClients, stClient& Client)
{

		for (stClient& C : vClients)
		{
			if (C.AccountNumber == AccNumber)
			{
				Client = C;
				return true;
			}
		}
	return false;
}
void FindClientScreen()
{
	if (!CheckAccessPermitions(enMainMenuePermitions::pFindClient)) return;

	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Find Client Screen\n";
	cout << "------------------------------------------\n" << endl;


	cout << "Enter Account Number :"; string AccNumber; cin >> AccNumber;

	vector<stClient> vClients = LoadClientsFromFile(ClientsFileName); stClient Client;


	if (FindClientByAccNumber(AccNumber, vClients, Client))
		PrintClientCard(Client);
	else
		cout << "Client with Account Number [" << AccNumber << "] is not found !" << endl;
}

void AddLineToFile(string FileName, string Line)
{
	fstream MyFile;

	MyFile.open(FileName, ios::app);

	if (MyFile.is_open())
	{
		MyFile << Line << endl;

		MyFile.close();
	}

}
void AddNewClient()
{
	stClient client = ReadNewClient();
	AddLineToFile(ClientsFileName, ConvertRecordToLine(client));
}
void AddClients()
{
	char AddMore = 'Y';

	do
	{
		cout << "Adding New Client :\n\n";
		AddNewClient();
		cout << "\nClient Added Successfully , do you want to add more clients? Y/N ? ";
		cin >> AddMore;

	} while (AddMore == 'y' || AddMore == 'Y');
}
void AddClientsScreen()
{
	if (!CheckAccessPermitions(enMainMenuePermitions::pAddNewClient)) return;

	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Add Clients Screen\n";
	cout << "------------------------------------------\n" << endl;

	AddClients();
}


stClient ReadUpdatingOfClient(string AccNumber)
{
	stClient Client;
	Client.AccountNumber = AccNumber;

	cout << "\nPlease enter Client Data: \n\n";
	cout << "PinCode      :"; getline(cin >> ws, Client.PinCode);
	cout << "Name         :"; getline(cin, Client.name);
	cout << "Phone        :"; getline(cin, Client.phone);
	cout << "Acc.Balance :"; cin >> Client.AccountBalance;

	return Client;
}
void SaveClientsInFile(vector<stClient> vClients)
{
	fstream MyFile;


	MyFile.open(ClientsFileName, ios::out);

	if (MyFile.is_open())
	{
		for (stClient& C : vClients)
		{
			if (C.MarkeForDelete != true)
				MyFile << ConvertRecordToLine(C) << endl;
		}

	}
	MyFile.close();

}
bool UpdateClientByAccountanumber(vector<stClient>& vClients, string AccNumber)
{
	stClient Client;

	if (FindClientByAccNumber(AccNumber, vClients, Client))
	{

		PrintClientCard(Client);

		cout << "\nAre you sure you want to update this client Y/N ? "; char Answer = 'Y'; cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{

			for (stClient& C : vClients)
			{
				if (C.AccountNumber == Client.AccountNumber)
				{
					C = ReadUpdatingOfClient(AccNumber);
					break;
				}

			}
			SaveClientsInFile(vClients);
			cout << "\nClient Updated Sucessfully :-) " << endl;
			return true;
		}
	

	}
	else
	{
		cout << "\nClient with this Account Number not Exist" << endl;
		return false;
	}

}
void UpdateClietsScreen()
{
	if (!CheckAccessPermitions(enMainMenuePermitions::pUpdateClents)) return;
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Update Client Screen\n";
	cout << "------------------------------------------\n" << endl;


	vector<stClient> vClients = LoadClientsFromFile(ClientsFileName); stClient Client;
	cout << "Enter Account Number :"; string AccNumber; cin >> AccNumber;

	UpdateClientByAccountanumber(vClients, AccNumber);

}


void MarkForDelete(vector<stClient>& vClients, string AccNumber)
{
	for (stClient& C : vClients)
	{
		if (C.AccountNumber == AccNumber)
		{
			C.MarkeForDelete = true;
		}
	}
}
void DeletClientFromFile(vector<stClient>& vClients, string AccNumber)
{
	stClient Client;

	if (FindClientByAccNumber(AccNumber, vClients, Client))
	{
		PrintClientCard(Client);
		cout << "Are you sure you want delete this Accont ? "; char Answer = 'Y'; cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			MarkForDelete(vClients, AccNumber);
			SaveClientsInFile(vClients);

			vector<stClient> vClients = LoadClientsFromFile(ClientsFileName);
			cout << "\nClient Deleted Sucessfully :-) " << endl;
		}
		else
		{
			cout << "\nOperation Failed  " << endl;
		}




	}
	else
	{
		cout << "\nClient with this Account Number not Exist" << endl;

	}


}
void DeletClientScreen()
{
	if (!CheckAccessPermitions(enMainMenuePermitions::pDeleteClient)) return;
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Delete Client Screen\n";
	cout << "------------------------------------------\n" << endl;

	vector<stClient> vClients = LoadClientsFromFile(ClientsFileName); stClient Client;
	cout << "Enter Account Number :"; string AccNumber; cin >> AccNumber;

	DeletClientFromFile(vClients, AccNumber);
}

enum enTransactionOptions { Deposidte = 1, Withdraw = 2, TatalBalance = 3, MainMenue = 4 };


bool DepositeToClientBalanceByAccNumber(string AccNumber,float Amount ,vector<stClient> vClients)
{

	cout << "Are you sure you want perform this transaction? y/n ? "; char Answer = 'Y'; cin >> Answer;

	if (Answer == 'Y' || Answer == 'y')
	{

		for (stClient& C : vClients)
		{
			if (C.AccountNumber == AccNumber)
			{
				 C.AccountBalance += Amount;

            SaveClientsInFile(vClients);
		    cout << "\nDone deposite Transaction, your Balancence is :" << C.AccountBalance << endl;

			return true;
			}

		}
	}
	return false;

}
void DepositeScreen()
{
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Deposite Screen\n";
	cout << "------------------------------------------\n" << endl;


	vector<stClient> vClients = LoadClientsFromFile(ClientsFileName);

	cout << "Enter Account Number :"; string AccNumber; cin >> AccNumber;
	stClient Client;


	while (!FindClientByAccNumber(AccNumber, vClients, Client))
	{
		cout << "Client with Account Number [" << AccNumber << "] is not exist ? ";
		cin >> AccNumber;
	}
	PrintClientCard(Client);


	cout << "Please enter deposit amount? "; float Amount; cin >> Amount;
	DepositeToClientBalanceByAccNumber(AccNumber,Amount,vClients);

}
void WithdrawScreen()
{
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Withdraw Screen\n";
	cout << "------------------------------------------\n" << endl;

	cout << "Enter Account Number :"; string AccNumber; cin >> AccNumber;
	vector<stClient> vClients = LoadClientsFromFile(ClientsFileName);
	                     stClient Client;

	while (!FindClientByAccNumber(AccNumber, vClients, Client))
	{
		cout << "Client with Account Number [" << AccNumber << "] is not exist ? ";
		cin >> AccNumber;
	}
                     	PrintClientCard(Client);

	cout << "Please enter withdraw amount? "; float WithdrawAmount; cin >> WithdrawAmount;
	while (WithdrawAmount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter another amount ? "; cin >> WithdrawAmount;
	}

	cout << "Please enter deposit amount? "; float Amount; cin >> Amount;
	DepositeToClientBalanceByAccNumber(AccNumber, Amount*-1, vClients);
	
}


void PrintBalanceRecord(stClient Client)
{
	cout << "\t\t\t" <<
		"| " << setw(20) << left << Client.AccountNumber <<
		"| " << setw(35) << left << Client.name <<
		"| " << setw(20) << left << Client.AccountBalance << endl;
}
void ClientsBalancesScreen()
{

	vector<stClient> Clients = LoadClientsFromFile(ClientsFileName);

	cout << "\n\n \t\t\t              Clients List  (" << Clients.size() << ")  Client(s).";

	cout << "\n\t\t\t____________________________________________________________________________\n" << endl;
	cout << "\t\t\t"
		"| " << setw(20) << left << "Acc.Number" <<
		"| " << setw(35) << left << "Name" <<
		"| " << setw(20) << left << "Balance" << endl;
	cout << "\t\t\t____________________________________________________________________________" << endl;


	if (Clients.size() != 0)
	{
		double TatalBalances = 0;
		for (stClient& C : Clients)
		{
			PrintBalanceRecord(C);
			TatalBalances += C.AccountBalance;
		}
		cout << "\t\t\t____________________________________________________________________________" << endl;
		cout << "\n\nTatalBalances = " << TatalBalances << endl;
	}
	else
	{
		cout << "\n\t\t\tThers is not any Client in File :-( " << endl;
	}

}

void PerformTransactionsMenueOption(enTransactionOptions TransactionOptions)
{
	switch (TransactionOptions)
	{
	case enTransactionOptions::Deposidte:DepositeScreen(); BackToTransactionsMenue(); break;
	case enTransactionOptions::Withdraw:WithdrawScreen(); BackToTransactionsMenue(); break;
	case enTransactionOptions::TatalBalance: ClientsBalancesScreen(); BackToTransactionsMenue(); break;
	default:MainMenueScreen();break;
	}
}
void TransactionsMenue()
{
	if (!CheckAccessPermitions(enMainMenuePermitions::pTransactions)) return;

	system("cls");
	cout << "\t\t\t " << "==========================================" << endl;
	cout << "\t\t\t " << "\t    Transactions Menue Screen\n";
	cout << "\t\t\t " << "==========================================" << endl;
	cout << "\t\t\t " << " [1] Doposite" << endl;
	cout << "\t\t\t " << " [2] Withdraw" << endl;
	cout << "\t\t\t " << " [3] Total Balances " << endl;
	cout << "\t\t\t " << " [4] Main Menue" << endl;
	cout << "\t\t\t " << "==========================================" << endl;
	PerformTransactionsMenueOption((enTransactionOptions)ReadTransactionMenueOption());
}

short ReadUserMenueOption()
{//kop

	short Option; cout << "\n\t\t\tWhat do you want ? 1>>>6 ?"; cin >> Option;

	while (Option < 1 || Option >6)
	{
		cout << "\t\t\t-***! This Option not exist ?  "; cin >> Option;
	}

	return Option;
}
stUsers ConvertUserLineToRecord(string Line)
{
	vector<string> vLine = SplitString(Line, "|#|");
	stUsers user;

	user.UserName = vLine[0];
	user.Passowrd = vLine[1];
	user.Permitions = stoi(vLine[2]);


	return user;
}
string ConvertRecordToLine(stUsers User, string sep = "|#|")
{
	string Record = "";
	Record += User.UserName + sep;
	Record += User.Passowrd + sep;
	Record += to_string(User.Permitions);
	return Record;

}
vector <stUsers> LoadUsersFromFile(string FileName)
{
	fstream MyFile;
    vector<stUsers> vUsers;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{	
		 string Line;

		 while (getline(MyFile, Line))
		 {
		   vUsers.push_back(ConvertUserLineToRecord(Line));
		 }

		 MyFile.close();
		 return vUsers;
	}

}
bool CheckIsUserExistByName(string UserName, string UsersFileName)
{
	fstream MyFile;
	vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);

	MyFile.open(UsersFileName, ios::in);
	
		for (stUsers& C : vUsers)
		{
			if (C.UserName == UserName)
			{
				return true;
			}
		}
	return false;
}
short GetPermitions()
{
	char Answer; cout << "Do you want to Give Full Access Y/N ? "; cin >> Answer;
	if (Answer=='Y' || Answer=='y') return -1;

	else
	{
		short Permis = 0;

		 cout << "Do you want to Give Access to : \n"; 
		
		 cout << "Show Client List ? Y/N ? "; cin >> Answer; if (Answer == 'Y' || Answer == 'y') Permis += enMainMenuePermitions::pListClients;
		
		 cout << "Add New Client   ? Y/N ? "; cin >> Answer; if (Answer == 'Y' || Answer == 'y') Permis += enMainMenuePermitions::pAddNewClient;
		 cout << "Delete Client    ? Y/N ? "; cin >> Answer; if (Answer == 'Y' || Answer == 'y') Permis += enMainMenuePermitions::pDeleteClient;
		 cout << "Update Client    ? Y/N ? "; cin >> Answer; if (Answer == 'Y' || Answer == 'y') Permis += enMainMenuePermitions::pUpdateClents;
		 cout << "Find Client      ? Y/N ? "; cin >> Answer; if (Answer == 'Y' || Answer == 'y') Permis += enMainMenuePermitions::pFindClient;
		 cout << "Transactions     ? Y/N ? "; cin >> Answer; if (Answer == 'Y' || Answer == 'y') Permis += enMainMenuePermitions::pTransactions;
		 cout << "Manage Users     ? Y/N ? "; cin >> Answer; if (Answer == 'Y' || Answer == 'y') Permis += enMainMenuePermitions::ManageUsers;

	    return Permis;
	}

}
stUsers ReadNewUser()
{
	stUsers User;

	cout << "Please enter User Data: \n\n";
	cout << "User Name :"; getline(cin >> ws, User.UserName);

	while (CheckIsUserExistByName(User.UserName, UsersFileName))
	{
		cout << "User with [" << User.UserName << "] already exists, Enter another  \n";
		getline(cin >> ws, User.UserName);
	}

	cout << "Passowrd  :"; getline(cin, User.Passowrd);
    User.Permitions= GetPermitions();

	return User;
}
void PrintUserCard(stUsers User)
{
	cout << "\nThe folowing are the User details: ";
	cout << "\n---------------------------------------\n";
	cout << "UserName  :" << User.UserName << endl;
	cout << "Passowrd  :" << User.Passowrd << endl;
	cout << "Permition :" << User.Permitions << endl;
	cout << "---------------------------------------\n";
}
stUsers ReadUpdatingOfUser(string UserName)
{
	stUsers User;
	User.UserName = UserName;
	cout << "\nPlease enter User Data: \n\n";
	cout << "Passowrd    :"; getline(cin >> ws, User.Passowrd);
	 User.Permitions= GetPermitions();

	return User;
}
void SaveUsersInFile(vector<stUsers> vUsers)
{
	fstream MyFile;


	MyFile.open(UsersFileName, ios::out);

	if (MyFile.is_open())
	{
		for (stUsers& C : vUsers)
		{
			if (C.MarkForDelete != true)
				MyFile << ConvertRecordToLine(C) << endl;
		}

	}
	MyFile.close();

}
void MarkForDelete(vector<stUsers>& vUsers, string UserName)
{
	for (stUsers& C : vUsers)
	{
		if (C.UserName == UserName)
		{
			C.MarkForDelete = true;
		}
	}
}

void PrintUseserRecord(stUsers Users)
{
	cout << "\t\t\t" <<
		"| " << setw(13) << left << Users.UserName <<
		"| " << setw(9) << left << Users.Passowrd <<
		"| " << setw(22) << left << Users.Permitions << endl;
}
void UsersListScreen()
{
	

	vector<stUsers> Users = LoadUsersFromFile("FUsers.text");

	cout << "\n \t\t\t           Users List  (" << Users.size() << ")  User(s).";

	cout << "\n\t\t\t____________________________________________________________________________\n" << endl;
	cout << "\t\t\t"
		"| " << setw(13) << left << "UserName" <<
		"| " << setw(9)  << left << "Passowrd" <<
		"| " << setw(22) << left << "Permition" << endl;
	cout << "\t\t\t____________________________________________________________________________" << endl;


	if (Users.size() != 0)
	{
		for (stUsers& C : Users)
		{
			PrintUseserRecord(C);
		}
		cout << "\t\t\t____________________________________________________________________________" << endl;
	}
	else
	{
		cout << "\n\t\t\tThers is no any User in File :-( " << endl;
	}

}

bool FindUserByHisName(string UserName, vector<stUsers> vUsers, stUsers& User)
{
	fstream MyFile;
	MyFile.open(UsersFileName);

	if (MyFile.is_open())
	{
		for (stUsers& C : vUsers)
		{
			if (C.UserName == UserName)
			{
				User = C;
				return true;
			}
		}

	}
	MyFile.close();

	return false;
}
void FindUserScreen()
{
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Find User Screen\n";
	cout << "------------------------------------------\n" << endl;


	cout << "Enter User Name :"; string UserName; cin >> UserName;

	vector<stUsers> vUsers = LoadUsersFromFile("FUsers.text"); stUsers User;


	if (FindUserByHisName(UserName, vUsers, User))
		PrintUserCard(User);
	else
		cout << "Client with Name [" << UserName << "] is not found !" << endl;
}

void AddNewUser()
{
	stUsers User = ReadNewUser();
	AddLineToFile(UsersFileName,ConvertRecordToLine(User));
}
void AddUsers()
{
	char AddMore = 'Y';

	do
	{
		cout << "Adding New User :\n\n";
		AddNewUser();
		cout << "\nUser Added Successfully , do you want to add more ? Y/N ? ";
		cin >> AddMore;

	} while (AddMore == 'y' || AddMore == 'Y');
}
void AddUsersScreen()
{
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Add Users Screen\n";
	cout << "------------------------------------------\n" << endl;

	AddUsers();
}



bool UpdateUserByName(vector<stUsers>& vUsers, string UserName)
{
	stUsers User;

	if (FindUserByHisName(UserName, vUsers, User))
	{

		PrintUserCard(User);

		cout << "\nAre you sure you want to update this User Y/N ? "; char Answer = 'Y'; cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{

			for (stUsers & C : vUsers)
			{
				if (C.UserName == UserName)
				{
					C = ReadUpdatingOfUser(UserName);
					break;
				}

			}
			SaveUsersInFile(vUsers);
			cout << "\nUser Updated Sucessfully :-) " << endl;
			return true;
		}

	}
	else
	{
		cout << "\nUser with this Name not Exist" << endl;
		return false;
	}

}
void UpdateUsersScreen()
{
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Update Users Screen\n";
	cout << "------------------------------------------\n" << endl;


	vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName); stUsers User;

	cout << "Enter UserName :"; string UserName; cin >> UserName;

	UpdateUserByName(vUsers, UserName);


}

void DeleteUserFromFile(vector<stUsers>& vUsers, string UserName)
{
	stUsers User;

	if (FindUserByHisName(UserName,vUsers,User))
	{
		PrintUserCard(User);
		cout << "Are you sure you want delete this User ? "; char Answer = 'Y'; cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			MarkForDelete(vUsers, UserName);
			SaveUsersInFile(vUsers);

			vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);
			cout << "\nUser Deleted Sucessfully :-) " << endl;
		}
		else
		{
			cout << "\nOperation Failed  " << endl;
		}
	 }
	 else
	 {
	 	cout << "\nUser with this Name not Exist" << endl;
	 }


}
void DeleteUserScreen()
{
	system("cls");
	cout << "------------------------------------------" << endl;
	cout << "\t    Delete User Screen\n";
	cout << "------------------------------------------\n" << endl;

	vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName); 
	cout << "Enter User Name :"; string UserName; cin >> UserName;

	if (UserName=="Admin") cout << "You can't Delete Admin  *#*#*#*#* \n";
	else DeleteUserFromFile(vUsers,UserName);
	
}

void PerformUserMenueOption(enUserOption ope)
{
	switch (ope)
	{
	case enUserOption::ListUsers:system("cls");    UsersListScreen();   GoBackToUsersMenue(); break;
	case enUserOption::AddUser:system("cls");       FindUserScreen();     GoBackToUsersMenue(); break;
	case enUserOption::DeleteUser:system("cls");    AddUsersScreen();  GoBackToUsersMenue(); break;
	case enUserOption::UpdateUser:system("cls");    UpdateUsersScreen();  GoBackToUsersMenue(); break;
	case enUserOption::FindUser:system("cls");    DeleteUserScreen();    GoBackToUsersMenue(); break;
	default: GoBackToMainMenue(); break;
	}
}
void MangeUsersMenue()
{
	system("cls");
	cout << "\t\t\t " << "==========================================" << endl;
	cout << "\t\t\t " << "\t    Manage Users Menue \n";
	cout << "\t\t\t " << "==========================================" << endl;
	cout << "\t\t\t " << " [1] List Users" << endl;
	cout << "\t\t\t " << " [2] Find User" << endl;
	cout << "\t\t\t " << " [3] Add New User " << endl;
	cout << "\t\t\t " << " [4] Update User" << endl;
	cout << "\t\t\t " << " [5] Delete User" << endl;
	cout << "\t\t\t " << " [6] Main Menue" << endl;
	cout << "\t\t\t " << "==========================================" << endl;
	PerformUserMenueOption((enUserOption)ReadUserMenueOption());
}

void Logion();
void PerformMainMenueOption(enMainMenueOptions ope)
{
	switch (ope)
	{
	case enMainMenueOptions::eListClients:      system("cls");      ClientsListScreen();     GoBackToMainMenue(); break;
	case enMainMenueOptions::eFindClient:	    system("cls");      FindClientScreen();      GoBackToMainMenue(); break;
	case enMainMenueOptions::eAddClient:        system("cls");      FindClientScreen();       GoBackToMainMenue(); break;
	case enMainMenueOptions::eUpdateClient:  	system("cls");        UpdateClietsScreen();     GoBackToMainMenue(); break;
	case enMainMenueOptions::eDeleteClient:  	system("cls");        DeletClientScreen();     GoBackToMainMenue(); break;
	case enMainMenueOptions::eTransactionMenue: system("cls");    TransactionsMenue();     BackToTransactionsMenue(); break;
	case enMainMenueOptions::eManageUsers:      system("cls");          MangeUsersMenue();     BackToTransactionsMenue(); break;
	default: system("cls"); Logion(); break;//Circular call
// I think this might cause stack overflow if used too many times, 
// but it works for now to show the new features.
	}
}
void MainMenueScreen()
{
	system("cls");
	cout << "\t\t\t " << "==========================================" << endl;
	cout << "\t\t\t " << "\t    Main Menue Screen\n";
	cout << "\t\t\t " << "==========================================" << endl;
	cout << "\t\t\t " << " [1] Show Client List" << endl;
	cout << "\t\t\t " << " [2] Fine Client" << endl;
	cout << "\t\t\t " << " [3] Add New Client " << endl;
	cout << "\t\t\t " << " [4] Update Client ifo" << endl;
	cout << "\t\t\t " << " [5] Delete Client" << endl;
	cout << "\t\t\t " << " [6] Transactions" << endl;
	cout << "\t\t\t " << " [7] Mange Users" << endl;
	cout << "\t\t\t " << " [8] Logout" << endl;
	cout << "\t\t\t " << "==========================================" << endl;
	PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}

bool FindUserByNameAndPassowrd(string UserName,string Passowrd,stUsers &User)
{
	vector<stUsers> vUsers = LoadUsersFromFile(UsersFileName);
		for (stUsers& C : vUsers)
		{
			if (C.UserName == UserName && C.Passowrd== Passowrd)
			{
				User = C;
				return true;
			}
		}
	return false;
}
bool LoadUserinfo(string UserName, string Passowrd)
{
	return FindUserByNameAndPassowrd(UserName, Passowrd, CurrentUser);
}

void Logion() 
{
	bool LogionFail = false;
	string UserName;
	string Passowrd;

       
        do
		{
        	system("cls");
        	cout << "------------------------------------------" << endl;
        	cout << "\t   Logion Screen  :-------)  \n";
        	cout << "------------------------------------------\n" << endl;
        
			if (LogionFail)
                  cout << "Invalid UserName/Passowrd\n";	       	
        

        	 cout << "Enter:-    User Name : "; cin >> UserName;
        	 cout << "           Passowrd  : "; cin >> Passowrd;
        
        
			LogionFail = !LoadUserinfo(UserName, Passowrd);

		} while (LogionFail);

        	MainMenueScreen();
}


int main()
{
	Logion();
}

