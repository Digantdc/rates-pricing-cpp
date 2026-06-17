#include "black76.hpp"
#include "curve.hpp"

#include <cmath>
#include <cstdio>
#include <vector>

using namespace rates;

static int g_failures = 0;

static void check(bool cond, const char* msg) {
    if (cond) {
        std::printf("  ok   %s\n", msg);
    } else {
        std::printf("  FAIL %s\n", msg);
        ++g_failures;
    }
}

static bool close(double a, double b, double tol) { return std::fabs(a - b) < tol; }

int main() {
    const std::vector<double> tenors = {1.0, 2.0, 3.0};
    const std::vector<double> par = {0.0385, 0.0405, 0.0415};
    const OisCurve curve(tenors, par);

    std::printf("curve bootstrap:\n");
    check(close(curve.dfs()[0], 0.962927, 1e-6), "DF(1) = 0.962927");
    check(close(curve.dfs()[1], 0.923596, 1e-6), "DF(2) = 0.923596");
    check(close(curve.dfs()[2], 0.884983, 1e-6), "DF(3) = 0.884983");

    std::printf("reprice-to-par (residual ~ 0):\n");
    for (std::size_t k = 0; k < tenors.size(); ++k) {
        check(close(curve.parSwapRate(tenors[k]), par[k], 1e-12), "input reprices to par");
    }

    std::printf("forwards & zeros:\n");
    check(close(curve.forwardRate(1.0, 2.0), 0.042585, 1e-5), "1y1y forward ~ 4.2585%");
    check(close(curve.zeroRate(1.0), 0.037783, 1e-5), "zero(1y) ~ 3.7783%");

    std::printf("Black-76:\n");
    {
        const double F = 0.04, K = 0.035, T = 1.0, vol = 0.25, df = 0.95;
        const double c = black76_price(OptionType::Call, F, K, T, vol, df);
        const double p = black76_price(OptionType::Put, F, K, T, vol, df);
        check(close(c - p, df * (F - K), 1e-12), "put-call parity: C - P = DF*(F-K)");
    }
    check(close(black76_price(OptionType::Call, 0.05, 0.04, 1.0, 0.0, 1.0), 0.01, 1e-12),
          "zero-vol call = intrinsic");
    check(black76_price(OptionType::Call, 0.04, 0.04, 1.0, 0.20, 1.0) > 0.0,
          "ATM call price positive");

    if (g_failures == 0) {
        std::printf("\nALL TESTS PASSED\n");
        return 0;
    }
    std::printf("\n%d TEST(S) FAILED\n", g_failures);
    return 1;
}
