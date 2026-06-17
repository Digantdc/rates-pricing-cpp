#ifndef RATES_CURVE_HPP
#define RATES_CURVE_HPP

#include <vector>

namespace rates {

// Single-curve OIS/SOFR bootstrap from annual par swap rates.
//
// An OIS swap's floating leg PV telescopes to (1 - DF(n)), so the par
// condition  S_n * sum_{i<=n} DF(i) = 1 - DF(n)  gives, pillar by pillar:
//
//     DF(n) = (1 - S_n * sum_{i<n} DF(i)) / (1 + S_n)
//
// i.e. the classic deterministic bootstrap: each instrument adds one unknown
// discount factor, solved so the curve reprices that instrument to par.
class OisCurve {
public:
    // tenors: whole years 1..N, strictly increasing.
    // parRates: par swap rates as decimals (e.g. 0.0385 for 3.85%).
    OisCurve(std::vector<double> tenors, std::vector<double> parRates);

    double discountFactor(double T) const;          // log-linear interp in DF
    double zeroRate(double T) const;                // continuously compounded
    double forwardRate(double t1, double t2) const; // simple forward over [t1,t2]
    double parSwapRate(double maturityYears) const; // re-derive par rate (reprice check)

    const std::vector<double>& tenors() const { return tenors_; }
    const std::vector<double>& dfs() const { return dfs_; }

private:
    std::vector<double> tenors_;
    std::vector<double> dfs_;
};

} // namespace rates

#endif // RATES_CURVE_HPP
