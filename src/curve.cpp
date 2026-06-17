#include "curve.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace rates {

OisCurve::OisCurve(std::vector<double> tenors, std::vector<double> parRates)
    : tenors_(std::move(tenors)) {
    if (tenors_.size() != parRates.size() || tenors_.empty()) {
        throw std::invalid_argument("tenors and parRates must be the same, non-zero size");
    }
    dfs_.resize(tenors_.size());
    double annuity = 0.0; // running sum of discount factors over prior pillars
    for (std::size_t k = 0; k < tenors_.size(); ++k) {
        const double S = parRates[k];
        const double df = (1.0 - S * annuity) / (1.0 + S);
        dfs_[k] = df;
        annuity += df;
    }
}

double OisCurve::discountFactor(double T) const {
    if (T <= 0.0) return 1.0;

    // Log-linear interpolation in DF (equivalently, piecewise-constant forwards).
    if (T <= tenors_.front()) {
        const double l2 = std::log(dfs_.front());
        const double w = T / tenors_.front(); // anchor: ln DF(0) = 0
        return std::exp(w * l2);
    }
    for (std::size_t k = 1; k < tenors_.size(); ++k) {
        if (T <= tenors_[k]) {
            const double t1 = tenors_[k - 1], t2 = tenors_[k];
            const double l1 = std::log(dfs_[k - 1]), l2 = std::log(dfs_[k]);
            const double w = (T - t1) / (t2 - t1);
            return std::exp(l1 + w * (l2 - l1));
        }
    }
    // Flat zero-rate extrapolation beyond the last pillar.
    const double Tn = tenors_.back();
    const double zn = -std::log(dfs_.back()) / Tn;
    return std::exp(-zn * T);
}

double OisCurve::zeroRate(double T) const {
    if (T <= 0.0) return 0.0;
    return -std::log(discountFactor(T)) / T;
}

double OisCurve::forwardRate(double t1, double t2) const {
    if (t2 <= t1) throw std::invalid_argument("t2 must exceed t1");
    const double d1 = discountFactor(t1);
    const double d2 = discountFactor(t2);
    return (d1 / d2 - 1.0) / (t2 - t1);
}

double OisCurve::parSwapRate(double maturityYears) const {
    double annuity = 0.0;
    for (double t = 1.0; t <= maturityYears + 1e-9; t += 1.0) {
        annuity += discountFactor(t);
    }
    const double dfMat = discountFactor(maturityYears);
    return (1.0 - dfMat) / annuity;
}

} // namespace rates
