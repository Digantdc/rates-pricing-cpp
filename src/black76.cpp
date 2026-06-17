#include "black76.hpp"

#include <algorithm>
#include <cmath>

namespace rates {

double norm_pdf(double x) {
    static const double inv_sqrt_2pi = 0.3989422804014327;
    return inv_sqrt_2pi * std::exp(-0.5 * x * x);
}

// Standard normal CDF via the complementary error function (no external deps).
double norm_cdf(double x) {
    static const double inv_sqrt_2 = 0.7071067811865476;
    return 0.5 * std::erfc(-x * inv_sqrt_2);
}

namespace {
void d1_d2(double F, double K, double T, double vol, double& d1, double& d2) {
    const double s = vol * std::sqrt(T);
    d1 = (std::log(F / K) + 0.5 * vol * vol * T) / s;
    d2 = d1 - s;
}
} // namespace

double black76_price(OptionType type, double F, double K, double T, double vol, double df) {
    // Degenerate inputs -> discounted intrinsic value.
    if (T <= 0.0 || vol <= 0.0) {
        const double intrinsic = (type == OptionType::Call) ? std::max(F - K, 0.0)
                                                            : std::max(K - F, 0.0);
        return df * intrinsic;
    }
    double d1, d2;
    d1_d2(F, K, T, vol, d1, d2);
    if (type == OptionType::Call) {
        return df * (F * norm_cdf(d1) - K * norm_cdf(d2));
    }
    return df * (K * norm_cdf(-d2) - F * norm_cdf(-d1));
}

Greeks black76_greeks(OptionType type, double F, double K, double T, double vol, double df) {
    Greeks g{};
    g.price = black76_price(type, F, K, T, vol, df);
    if (T <= 0.0 || vol <= 0.0) {
        g.delta = (type == OptionType::Call) ? (F > K ? df : 0.0) : (F < K ? -df : 0.0);
        g.gamma = 0.0;
        g.vega = 0.0;
        return g;
    }
    double d1, d2;
    d1_d2(F, K, T, vol, d1, d2);
    const double sqrtT = std::sqrt(T);
    g.delta = (type == OptionType::Call) ? df * norm_cdf(d1) : df * (norm_cdf(d1) - 1.0);
    g.gamma = df * norm_pdf(d1) / (F * vol * sqrtT);
    g.vega = df * F * norm_pdf(d1) * sqrtT; // per 1.00 vol; divide by 100 for per vol point
    return g;
}

} // namespace rates
