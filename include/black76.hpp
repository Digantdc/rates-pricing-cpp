#ifndef RATES_BLACK76_HPP
#define RATES_BLACK76_HPP

namespace rates {

enum class OptionType { Call, Put };

// Price plus first-order risk for a Black-76 option.
struct Greeks {
    double price;  // present value
    double delta;  // dPrice/dF (sensitivity to the forward)
    double gamma;  // d2Price/dF2
    double vega;   // dPrice/dVol, per 1.00 (i.e. 100 vol points)
};

double norm_cdf(double x);
double norm_pdf(double x);

// Black (1976) model: a European option on a forward/rate F, struck at K,
// expiring in T years, with lognormal vol `vol`, discounted by `df`
// (df = the discount factor to the option's payment date).
// This is the standard model for caps/floors and swaptions in linear rates.
double black76_price(OptionType type, double F, double K, double T, double vol, double df);
Greeks black76_greeks(OptionType type, double F, double K, double T, double vol, double df);

} // namespace rates

#endif // RATES_BLACK76_HPP
