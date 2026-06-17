#include "black76.hpp"
#include "curve.hpp"

#include <iomanip>
#include <iostream>
#include <vector>

using namespace rates;

int main() {
    std::cout << std::fixed << std::setprecision(6);

    // Illustrative USD SOFR par swap quotes.
    const std::vector<double> tenors = {1.0, 2.0, 3.0};
    const std::vector<double> par = {0.0385, 0.0405, 0.0415};
    const OisCurve curve(tenors, par);

    std::cout << "=== SOFR / OIS curve bootstrap ===\n";
    std::cout << "tenor   par      DF          zero      repriced-par  residual(bp)\n";
    for (std::size_t k = 0; k < tenors.size(); ++k) {
        const double T = tenors[k];
        const double repar = curve.parSwapRate(T);
        std::cout << std::setw(4) << T << "y  "
                  << std::setw(6) << par[k] * 100 << "%  "
                  << std::setw(9) << curve.dfs()[k] << "  "
                  << std::setw(6) << curve.zeroRate(T) * 100 << "%  "
                  << std::setw(10) << repar * 100 << "%  "
                  << std::setw(10) << (repar - par[k]) * 1e4 << "\n";
    }

    std::cout << "\nMarket-implied forwards:\n";
    std::cout << "  1y1y = " << curve.forwardRate(1.0, 2.0) * 100 << "%\n";
    std::cout << "  2y1y = " << curve.forwardRate(2.0, 3.0) * 100 << "%\n";

    std::cout << "\n=== Black-76: 1y option on the 1y1y forward rate ===\n";
    const double F = curve.forwardRate(1.0, 2.0); // forward rate from the curve
    const double K = F;                           // at-the-money
    const double T = 1.0;                         // option expiry
    const double vol = 0.20;                      // 20% lognormal vol
    const double df = curve.discountFactor(2.0);  // discount to payment date

    const Greeks payer = black76_greeks(OptionType::Call, F, K, T, vol, df);
    const Greeks recvr = black76_greeks(OptionType::Put, F, K, T, vol, df);

    std::cout << "F=" << F * 100 << "%  K=" << K * 100 << "%  vol=" << vol * 100
              << "%  T=" << T << "  DF=" << df << "\n";
    std::cout << "payer  (call): price=" << payer.price << "  delta=" << payer.delta
              << "  vega/pt=" << payer.vega / 100 << "\n";
    std::cout << "receiver(put): price=" << recvr.price << "  delta=" << recvr.delta
              << "  vega/pt=" << recvr.vega / 100 << "\n";
    std::cout << "put-call parity residual: " << (payer.price - recvr.price) - df * (F - K)
              << "\n";
    return 0;
}
