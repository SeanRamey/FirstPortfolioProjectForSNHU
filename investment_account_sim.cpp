#include "investment_account_sim.h"
#include "yearly_account_statement.h"
#include <vector>
#include <iostream>
#include <iomanip>

using std::vector;


void InvestmentAccountSimulator::setInitialInvestment(double t_initialInvestment) {
	m_initialInvestment = t_initialInvestment;
}


void InvestmentAccountSimulator::setMonthlyDeposit(double t_monthyDeposit) {
	m_monthlyDeposit = t_monthyDeposit;
}


void InvestmentAccountSimulator::setAnnualInterestRate(double t_annualInterestRate) {
	m_annualInterestRate = t_annualInterestRate;
}


void InvestmentAccountSimulator::setNumberOfYears(int t_numberOfYears) {
	m_numberOfYears = t_numberOfYears;
}


double InvestmentAccountSimulator::getInitialInvestment() {
	return m_initialInvestment;
}


double InvestmentAccountSimulator::getMonthlyDeposit() {
	return m_monthlyDeposit;
}


double InvestmentAccountSimulator::getAnnualInterestRate() {
	return m_annualInterestRate;
}


int InvestmentAccountSimulator::getNumberOfYears() {
	return m_numberOfYears;
}



void InvestmentAccountSimulator::displayReportWithoutDeposits() {
	// Calculate the data
	vector<YearlyAccountStatement> yearlyStatements = calculateBalanceWithoutDeposits();

	// Display report header
	using std::cout;
	using std::endl;
	cout << endl;
	cout << "   Balance and Interest Without Additional Monthly Deposits" << endl;
	cout << "================================================================" << endl;
	cout << " Year          Year End Balance          Year End Earned Interest" << endl;
	cout << "----------------------------------------------------------------" << endl;

	// Display each year's data
	using std::setw;
	using std::setprecision;
	for (size_t i = 0; i < yearlyStatements.size(); i++) {
		cout << setw(2) << std::right << yearlyStatements.at(i).year;
		cout << std::fixed << setprecision(2) << setw(20) << "$" << yearlyStatements.at(i).endBalance;
		cout << setw(20) << "$" << yearlyStatements.at(i).earnedInterest << endl;
	}

	cout << "================================================================" << endl;
	cout << endl;
}


void InvestmentAccountSimulator::displayReportWithDeposits() {
	// Calculate the data
	vector<YearlyAccountStatement> yearlyStatements = calculateBalanceWithDeposits();

	// Display report header
	using std::cout;
	using std::endl;
	cout << endl;
	cout << "   Balance and Interest With Additional Monthly Deposits" << endl;
	cout << "================================================================" << endl;
	cout << " Year          Year End Balance          Year End Earned Interest" << endl;
	cout << "----------------------------------------------------------------" << endl;

	// Display each year's data
	using std::setw;
	using std::setprecision;
	for (size_t i = 0; i < yearlyStatements.size(); i++) {
		cout << setw(2) << std::right << yearlyStatements.at(i).year;
		cout << std::fixed << setprecision(2) << setw(20) << "$" << yearlyStatements.at(i).endBalance;
		cout << setw(20) << "$" << yearlyStatements.at(i).earnedInterest << endl;
	}

	cout << "================================================================" << endl;
	cout << endl;
}


std::vector<YearlyAccountStatement> InvestmentAccountSimulator::calculateBalanceWithoutDeposits() {
	vector<YearlyAccountStatement> yearlyStatements; // list of account statements to keep track of the balance each year
	YearlyAccountStatement yearStatement;

	double currentBalance;

	for (int year = 1; year <= m_numberOfYears; year++) {
		double yearEndInterest = 0;
		
		// for the first year, current balance is the initial investment
		if (year == 1) {
			currentBalance = m_initialInvestment;
		}

		double openingBalance = currentBalance; // keep the start of year balance stored for later

		// Calculate month by month for this year
		double monthlyInterest; // keep track of cumulative monthly interest
		for (int month = 1; month <= 12; month++) {
			// Interest formula: Opening Amount * ((Annual Interest / 100) / 12)
			monthlyInterest = currentBalance * ((m_annualInterestRate / 100) / 12);
			yearEndInterest += monthlyInterest;
			currentBalance += monthlyInterest;
		}

		// Store year data in YearlyAccountStatement object
		yearStatement.year = year;
		yearStatement.openBalance = openingBalance;
		yearStatement.endBalance = currentBalance;
		yearStatement.earnedInterest = yearEndInterest;

		// Add this year's statement to the list of yearly statements
		yearlyStatements.push_back(yearStatement);
	}

	return yearlyStatements;
}


std::vector<YearlyAccountStatement> InvestmentAccountSimulator::calculateBalanceWithDeposits() {
	vector<YearlyAccountStatement> yearlyStatements; // list of account statements to keep track of the balance each year
	YearlyAccountStatement yearStatement;

	double currentBalance;

	for (int year = 1; year <= m_numberOfYears; year++) {
		double yearEndInterest = 0;
		
		// for the first year, current balance is the initial investment
		if (year == 1) {
			currentBalance = m_initialInvestment;
		}

		double openingBalance = currentBalance; // keep the start of year balance stored for later

		// Calculate month by month for this year
		double monthlyInterest; // keep track of cumulative monthly interest
		for (int month = 1; month <= 12; month++) {
			currentBalance += m_monthlyDeposit; // make monthly deposit
			// Interest formula: Opening Amount * ((Annual Interest / 100) / 12)
			monthlyInterest = currentBalance * ((m_annualInterestRate / 100) / 12);
			yearEndInterest += monthlyInterest;
			currentBalance += monthlyInterest;
		}

		// Store year data in YearlyAccountStatement object
		yearStatement.year = year;
		yearStatement.openBalance = openingBalance;
		yearStatement.endBalance = currentBalance;
		yearStatement.earnedInterest = yearEndInterest;

		// Add this year's statement to the list of yearly statements
		yearlyStatements.push_back(yearStatement);
	}

	return yearlyStatements;
}

