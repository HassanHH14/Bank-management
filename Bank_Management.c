#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Account{
	char first_name[20], last_name[20];
	float balance;
	char PIN[8];
	int ID, age;

	struct Account* next;

}Account;


Account* LoadAccounts(void)
{
	FILE* f = fopen("Bank_Accounts.txt", "a+");

	if (f == NULL) {
		printf("Error opening file!");
		return NULL;
	}

	rewind(f);

	Account* head = NULL;
	Account* tail = NULL;

	int ID, age;
	char first_name[20], last_name[20], PIN[8];
	float balance;

	while (fscanf(f, "%d %19s %19s %d %7s %f",
		&ID, first_name, last_name, &age, PIN, &balance) == 6)
	{
		Account* newAccount = malloc(sizeof(Account));

		if (newAccount == NULL) {
			fclose(f);
			return head;
		}

		newAccount->ID = ID;
		newAccount->age = age;
		newAccount->balance = balance;

		strcpy(newAccount->first_name, first_name);
		strcpy(newAccount->last_name, last_name);
		strcpy(newAccount->PIN, PIN);

		newAccount->next = NULL;

		if (head == NULL) {
			head = newAccount;
			tail = newAccount;
		}
		else {
			tail->next = newAccount;
			tail = newAccount;
		}
	}

	fclose(f);
	return head;
}


void AddAccount(Account** head, Account* A1)
{
	Account* newAccount = malloc(sizeof(Account));

	if (newAccount == NULL) {
		printf("Memory allocation failed!");
		return;
	}

	*newAccount = *A1;
	newAccount->next = NULL;

	if (*head == NULL) {
		*head = newAccount;
	}
	else {
		Account* current = *head;

		while (current->next != NULL)
			current = current->next;

		current->next = newAccount;
	}
}



void SaveAccounts(Account* head)
{
	FILE* f = fopen("Bank_Accounts.txt", "w");

	if (f == NULL) {
		printf("Error saving accounts!");
		return;
	}

	Account* current = head;

	while (current != NULL) {

		fprintf(f, "%d %s %s %d %s %.2f\n",
			current->ID, current->first_name, current->last_name, current->age, current->PIN, current->balance);

		current = current->next;
	}

	fclose(f);
}



void Deposit(Account* current, float amount)
{
	current->balance += amount;
}




int Withdraw(Account* current, float amount)
{

	if (current->balance - amount < 0) {
		printf("\nInsufficient balance!");
		return 1;
	}

	current->balance -= amount;
	return 0;
}

int count_acc(Account* head)
{
	int count = 0;

	while (head != NULL) {
		count++;
		head = head->next;
	}

	return count;
}



Account* ID_Check_rec(int search_ID, Account* acc)
{
	if (acc == NULL) {
		return NULL;
	}

	if (search_ID == acc->ID) {
		return acc;
	}

	return ID_Check_rec(search_ID, acc->next);
}



void BubbleSort(Account** arr, int n)
{
	Account* temp;

	for (int pass = 0; pass < n - 1; pass++) {
		for (int j = 0; j < n - pass - 1; j++) {

			if (arr[j]->balance < arr[j + 1]->balance) {
				temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}
}



void FreeAccounts(Account* head)
{
	Account* temp;

	while (head != NULL) {
		temp = head;
		head = head->next;
		free(temp);
	}
}



int main()
{
	char exist, action;
	Account A1;
	char first_name[20], last_name[20], PIN[8];
	int ID, age, error = 1, pinExist, maxID = 1000, count = 0, Podium_count;
	float balance, amount;

	Account* current = NULL;

	Account *head =LoadAccounts();

	printf("\tWelcome to The Bank! \n\nDo you have an account (y/n)?:");
	scanf(" %c", &exist);

	switch (exist) {

	case 'y': case 'Y':

		printf("\nEnter your account\'s ID: ");
		while (scanf("%d", &A1.ID) != 1) {
			printf("Invalid input! Enter a number: ");}

		current = ID_Check_rec(A1.ID, head);

		if (current == NULL) { printf("\nError: Account not found!"); FreeAccounts(head); return 1; }
		printf("\nAccount found!");

		for (int i = 0; i < 3; i++) {
			printf("\nEnter your PIN:");
			scanf("%7s", A1.PIN);

			if (strcmp(A1.PIN, current->PIN) == 0) {
				printf("\nLogged in! Welcome back %s", current->first_name); 
				error = 0; break;
			}

			else { printf("\nError: Wrong PIN!"); error = 1; }
		}
		if (error == 1) { printf("\nError: Too many wrong attempts! \nBLOCKED from logging in!\n\n"); FreeAccounts(head); return 2; }
		break;


	case 'n': case 'N':

		printf("\nEnter your first name:");
		scanf("%19s", A1.first_name);
		printf("\nEnter your last name:");
		scanf("%19s", A1.last_name);

		printf("\nEnter your age: ");
		while (scanf("%d", &A1.age) != 1) {
			printf("Invalid input! Enter a number: ");}

		if (A1.age < 18) { printf("\nUnable to proceed, user has not reached minimum age requirement."); FreeAccounts(head); return 3; }

		while (1) {
			pinExist = 0;

			printf("\nCreate a PIN-code for your account: ");
			scanf("%7s", A1.PIN);

			Account* temp = head;

			while (temp != NULL) {

				if (temp->ID > maxID) {maxID = temp->ID;}

				if (strcmp(A1.PIN, temp->PIN) == 0) {pinExist = 1;}

				temp = temp->next;
			}

			if (pinExist == 1) {printf("PIN already used! Create another one.\n");}
			else {A1.ID = maxID + 1;break;}
		}

		printf("Cogratulations your account has been created! \nYour Account\'s ID is %d", A1.ID);
		A1.balance = 0; 
		AddAccount(&head , &A1);
		SaveAccounts(head);
		current = ID_Check_rec(A1.ID, head);
		break;



	default: { printf("\nerror! Invalid input!"); FreeAccounts(head); return 4; }
	}


	printf("\n\n------------------------------------------------");

	while(1){
		printf("\n\nWhat would you like to do (Choose from 1-6): \n1- Check balance \n2- Withdraw cash \n"
			"3- Deposit Cash \n4- Transfer money \n5- Show leaderboard \n6- Exit\n\n");
		scanf(" %c", &action);

		switch (action) {
		case '1': printf("\nYour current balance is: %.2f", current->balance);break;


		case '2':
			while (1) {
				printf("\nEnter the amount you would like to withdraw:");
				while (scanf("%d", &amount) != 1) {
					printf("Invalid input! Enter a number: ");}

				if (amount > 0) { break;}
				printf("\nError: Invalid amount!");
			}

			error = Withdraw(current, amount);
			if (error == 1) { break; }

			printf("\nSuccessfully withdrawn %.2f from your balance. \nYour new balance is: %.2f", amount, current->balance); 
			SaveAccounts(head);
			break;


		case '3':
			while (1) {
				printf("\nEnter the amount you would like to deposit:");
				while (scanf("%d", &amount) != 1) {
					printf("Invalid input! Enter a number: ");}

				if (amount > 0) { break; }
				printf("\nError: Invalid amount!");
			}

			Deposit(current, amount);

			printf("\nSuccessfully deposited %.2f in your balance. \nYour new balance is: %.2f", amount, current->balance); 
			SaveAccounts(head);
			break;


		case '4':
		{
			printf("\nEnter the ID of the account you would like to transfer to:");
			while (scanf("%d", &ID) != 1) {
				printf("Invalid input! Enter a number: ");}

			Account* recipient = ID_Check_rec(ID, head);

			if (recipient == NULL) { printf("\nAccount doesn't exist!");break; }

			else if (recipient == current) { printf("\nYou cannot transfer money to yourself!");break; }

			printf("\nAccount found!");

			while (1) {
				printf("\nEnter the amount you would like to transfer:");
				while (scanf("%d", &amount) != 1) {
					printf("Invalid input! Enter a number: ");}

				if (amount > 0) { break; }
				printf("Error: Invalid amount!");
			}

			if (Withdraw(current, amount) == 1) { break; }
			Deposit(recipient, amount);
			printf("\nSuccessfully transfered %.2f to %s", amount, recipient->first_name);
			SaveAccounts(head);
			break;
		}


		case '5':
		{
			Account* podium = head;

			count = count_acc(head);

			Account** arr = malloc(count * sizeof(Account*));

			if (arr == NULL && count > 0) {
				printf("Memory allocation failed!");
				break;
			}

			for (int j = 0; j < count; j++) {
				arr[j] = podium;
				podium = podium->next;
			}

			BubbleSort(arr, count);

			printf("\n--- LEADERBOARD ---\n");

			if (count < 3) { Podium_count = count; }
			else { Podium_count = 3; }

			for (int j = 0; j < Podium_count; j++) {
				printf("\n%d- %s %s \t (%.2f)\n",j + 1, arr[j]->first_name, arr[j]->last_name, arr[j]->balance);}

			free(arr);
			break;
		}



		case '6': printf("\n\tThank you choosing our bank!\n\n"); FreeAccounts(head); return 0;

		default: printf("\nInvalid Input!");
		}

		printf("\nWould you like to do something else (y/n) ? \t");
		scanf(" %c", &action);
		if (action == 'n' || action == 'N') { printf("\n\tThank you choosing our bank!\n\n");  FreeAccounts(head); return 0; }
		else if (action == 'y' || action == 'Y') { continue; }
		else { printf("\nInvalid input!\n\n"); FreeAccounts(head); return 6; }
	}
}
