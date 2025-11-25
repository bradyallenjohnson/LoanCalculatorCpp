#include <iostream>
#include <fstream>

using namespace std;

void validate(long double& n);


int main()
{
	long double loan_amount, interest_rate, number_of_years, total_amount, monthly_amount;
	string s = "";
	ifstream in;
	in.open("config.txt");
	cout << "Enter the loan amount: ";
	getline(cin, s);
	loan_amount = stoi(s);
	validate(loan_amount);
	cout << endl;


	cout << "Enter the interest rate: ";
	getline(cin, s);
	interest_rate = stoi(s);		//Converts string to int
	validate(interest_rate);
	cout << endl;

	cout << "The number of years: ";
	getline(cin, s);
	number_of_years = stoi(s);
	validate(number_of_years);
	cout << endl;

	total_amount = (number_of_years * loan_amount) + (number_of_years * loan_amount * (interest_rate / 100.00));
	monthly_amount = total_amount / (number_of_years * 12);

	cout << "Total amount to be paid: " << total_amount << endl;
	cout << "Total interest: " << total_amount - (number_of_years * loan_amount) << endl;
	cout << "Monthly amount to be paid: " << monthly_amount << endl;

	return 0;
}

void validate(long double& n)  //If we had to take input via cin, we might have used while loop unless valid input. But that does not make sense with file Handling
{
	if(n<0)
		cout << "Invalid years! Program Terminated";
	exit(1);

}
