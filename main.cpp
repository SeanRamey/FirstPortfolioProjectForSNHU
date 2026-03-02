
#include "investment_account_sim.h"
#include <iostream>

void mainLoop();
void displayWelcomeScreen();
void getUserInput(InvestmentAccountSimulator &t_account);

using std::cout;
using std::cin;
using std::endl;

int main() {

	mainLoop();

	return 0;
}


void mainLoop() {
	displayWelcomeScreen();

	char continueSimulation = 'y';
	while (continueSimulation == 'y' or continueSimulation == 'Y') {
        InvestmentAccountSimulator account;
        getUserInput(account);

        // Display both reports
        account.displayReportWithoutDeposits();
        account.displayReportWithDeposits();

        // Ask if user wants to try another scenario
        cout << endl;
        cout << "Would you like to test another scenario? (y/n): ";
        cin >> continueSimulation;
        cout << endl;
    }
}


void getUserInput(InvestmentAccountSimulator &t_account) {
    double initialAmount;
    double monthlyDeposit;
    double interestRate;
    int years;

    cout << "**********************************" << endl;
    cout << "*        Data Input              *" << endl;
    cout << "**********************************" << endl;
    cout << "Initial Investment Amount: $";
    cin >> initialAmount;

    cout << "Monthly Deposit: $";
    cin >> monthlyDeposit;

    cout << "Annual Interest: %";
    cin >> interestRate;

    cout << "Number of years: ";
    cin >> years;

    // Set values in account object
    t_account.setInitialInvestment(initialAmount);
    t_account.setMonthlyDeposit(monthlyDeposit);
    t_account.setAnnualInterestRate(interestRate);
    t_account.setNumberOfYears(years);

    // Display entered values
    cout << endl;
    cout << "**********************************" << endl;
    cout << "*        Data Input              *" << endl;
    cout << "**********************************" << endl;
    cout << "Initial Investment Amount: $" << t_account.getInitialInvestment() << endl;
    cout << "Monthly Deposit: $" << t_account.getMonthlyDeposit() << endl;
    cout << "Annual Interest: %" << t_account.getAnnualInterestRate() << endl;
    cout << "Number of years: " << t_account.getNumberOfYears() << endl;
    cout << "Press any key to continue..." << endl;
    // Wait for keypress
	cin.ignore(1000, '\n');  // Ignore up to 1000 chars or until newline
    cin.get();
}


void displayWelcomeScreen() {
    cout << "**********************************" << endl;
    cout << "*   Airgead Banking              *" << endl;
    cout << "*   Investment Calculator        *" << endl;
    cout << "**********************************" << endl;
    cout << endl;
}