// invest.cpp
//
// Date: 11/22/2026
// Author: Justin White
//
// Academic Integrity Disclosure:
// This program was written by hand. All core logic and program architecture
// were authored independently. Generative AI was used strictly for inline
// autocompletion, syntax guidance, and code review. Traditional documentation
// sources, including SNHU CS-210 course materials, W3Schools, Microsoft Learn,
// and Stack Overflow, were referenced solely for language specification lookup.
//

#include "types.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

InvestmentCalculator::InvestmentCalculator(double t_initialInvestment,
                                           double t_monthlyDeposit,
                                           double t_annualInterest,
                                           int t_numberOfYears)
    : m_initialInvestment(t_initialInvestment),
      m_monthlyDeposit(t_monthlyDeposit),
      m_annualInterest(t_annualInterest),
      m_numberOfYears(t_numberOfYears) {}

// Prints the year-by-year growth table assuming no extra monthly deposits are added.
void InvestmentCalculator::displayReportWithoutDeposits() const {
    vector<YearReport> rows = calculateReport(false);
    printReportTable("     Balance and Interest Without Additional Monthly Deposits", rows);
}

// Prints the year-by-year growth table including the user's monthly deposits.
void InvestmentCalculator::displayReportWithDeposits() const {
    vector<YearReport> rows = calculateReport(true);
    printReportTable("      Balance and Interest With Additional Monthly Deposits", rows);
}

double InvestmentCalculator::getInitialInvestment() const {
    return m_initialInvestment;
}

double InvestmentCalculator::getMonthlyDeposit() const {
    return m_monthlyDeposit;
}

double InvestmentCalculator::getAnnualInterest() const {
    return m_annualInterest;
}

int InvestmentCalculator::getNumberOfYears() const {
    return m_numberOfYears;
}

// Computes each year's ending balance and total interest earned, returning
// a list of yearly summaries (one row per year).
vector<YearReport> InvestmentCalculator::calculateReport(bool t_includeMonthlyDeposits) const {
    vector<YearReport> rows;
    rows.reserve(static_cast<size_t>(m_numberOfYears));

    double openingAmount = m_initialInvestment;
    double depositedAmount = t_includeMonthlyDeposits ? m_monthlyDeposit : 0.0;
    double monthlyRate = (m_annualInterest / 100.0) / MONTHS_IN_YEAR;

    for (int year = 1; year <= m_numberOfYears; ++year) {
        double yearEndEarnedInterest = 0.0;

        for (int month = 1; month <= MONTHS_IN_YEAR; ++month) {
            double total = openingAmount + depositedAmount;
            double monthlyInterest = total * monthlyRate;
            openingAmount = total + monthlyInterest;
            yearEndEarnedInterest += monthlyInterest;
        }

        YearReport row;
        row.year = year;
        row.yearEndBalance = openingAmount;
        row.yearEndEarnedInterest = yearEndEarnedInterest;
        rows.push_back(row);
    }

    return rows;
}

// Formats and prints a titled table showing the Year, Year End Balance,
// and Year End Earned Interest columns on screen.
void InvestmentCalculator::printReportTable(const string& t_title,
                                            const vector<YearReport>& t_rows) const {
    cout << t_title << endl;
    cout << "==================================================================" << endl;
    cout << "  Year          Year End Balance          Year End Earned Interest" << endl;
    cout << "------------------------------------------------------------------" << endl;

    for (const YearReport& row : t_rows) {
        ostringstream balanceStream;
        balanceStream << "$" << fixed << setprecision(2) << row.yearEndBalance;

        ostringstream interestStream;
        interestStream << "$" << fixed << setprecision(2) << row.yearEndEarnedInterest;

        cout << right << setw(6) << row.year
             << setw(26) << balanceStream.str()
             << setw(34) << interestStream.str() << endl;
    }

    cout << endl;
}
