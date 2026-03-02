#ifndef PROJECT2_INVESTMENT_ACCOUNT_SIM_H
#define PROJECT2_INVESTMENT_ACCOUNT_SIM_H

#include <vector>

struct YearlyAccountStatement;

class InvestmentAccountSimulator {
private:
	double m_initialInvestment;
	double m_monthlyDeposit;
	double m_annualInterestRate;
	int m_numberOfYears;

public:
	void setInitialInvestment(double initialInvestment);
	void setMonthlyDeposit(double monthlyDeposit);
	void setAnnualInterestRate(double annualInterestRate);
	void setNumberOfYears(int numberOfYears);
	double getInitialInvestment();
	double getMonthlyDeposit();
	double getAnnualInterestRate();
	int getNumberOfYears();
	void displayReportWithoutDeposits();
	void displayReportWithDeposits();
	std::vector<YearlyAccountStatement> calculateBalanceWithoutDeposits();
	std::vector<YearlyAccountStatement> calculateBalanceWithDeposits();
};

#endif