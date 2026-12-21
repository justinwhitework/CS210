#ifndef AIRGEAD_BANKING_TYPES_H_
#define AIRGEAD_BANKING_TYPES_H_

#include <string>
#include <vector>

// Represents a single year's summary row in the balance and interest report.
struct YearReport {
    int year;
    double yearEndBalance;
    double yearEndEarnedInterest;
};

// Calculates and displays compound interest reports with and without
// additional monthly deposits.
class InvestmentCalculator {
public:
    InvestmentCalculator(double t_initialInvestment,
                         double t_monthlyDeposit,
                         double t_annualInterest,
                         int t_numberOfYears);

    void displayReportWithoutDeposits() const;
    void displayReportWithDeposits() const;

    double getInitialInvestment() const;
    double getMonthlyDeposit() const;
    double getAnnualInterest() const;
    int getNumberOfYears() const;

private:
    static constexpr int MONTHS_IN_YEAR = 12;

    double m_initialInvestment;
    double m_monthlyDeposit;
    double m_annualInterest;
    int m_numberOfYears;

    std::vector<YearReport> calculateReport(bool t_includeMonthlyDeposits) const;
    void printReportTable(const std::string& t_title,
                          const std::vector<YearReport>& t_rows) const;
};

#endif // AIRGEAD_BANKING_TYPES_H_
