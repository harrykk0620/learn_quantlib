#include <ql/quantlib.hpp> // Include QuantLib header
#include <iostream>

using namespace QuantLib;

int test_analytic_vanilla() {
    std::cout << "Testing QuantLib Vanilla Option Pricing..." << std::endl;

    try {
        // --- Market Data and Dates ---
        Date todaysDate(2, January, 2025); // Today's date
        Date settlementDate(2, January, 2025); 

        Settings::instance().evaluationDate() = todaysDate; // Set evaluation date globally

        Calendar calendar = China(); // Define calendar
        DayCounter dayCounter = Business252(calendar); // Define day counter

        Real underlying = 36.0; // Current stock price S
        Real strike = 40.0;      // Strike price K
        Rate riskFreeRate = 0.06; // Risk-free rate r
        Volatility volatility = 0.20; // Volatility sigma (20%)
        Rate dividendYield = 0.0;

        // --- Option Definition ---
        Option::Type optionType = Option::Call; // Call option
        Date maturity(5, February, 2025); // Maturity date (6 months from settlement)

        // --- Setup QuantLib Objects ---
        // Quote for the underlying asset price
        Handle<Quote> underlyingH(boost::shared_ptr<Quote>(new SimpleQuote(underlying)));

        // Yield term structure (flat curve for simplicity)
        Handle<YieldTermStructure> riskFreeTS(boost::shared_ptr<YieldTermStructure>(
            new FlatForward(settlementDate, riskFreeRate, dayCounter)));

        // Dividend yield term structure (flat curve at 0 for no dividends)
        Handle<YieldTermStructure> dividendTS(boost::shared_ptr<YieldTermStructure>(
            new FlatForward(settlementDate, dividendYield, dayCounter))); // Zero dividend yield

        // Volatility term structure (constant volatility for simplicity)
        Handle<BlackVolTermStructure> volTS(boost::shared_ptr<BlackVolTermStructure>(
            new BlackConstantVol(settlementDate, calendar, volatility, dayCounter)));

        // Payoff definition
        boost::shared_ptr<StrikedTypePayoff> payoff(new PlainVanillaPayoff(optionType, strike));

        // Exercise definition (European)
        boost::shared_ptr<Exercise> exercise(new EuropeanExercise(maturity));

        // --- Black-Scholes-Merton Process ---
        // This defines the stochastic process for the underlying asset
        boost::shared_ptr<BlackScholesMertonProcess> bsmProcess(
            new BlackScholesMertonProcess(underlyingH, dividendTS, riskFreeTS, volTS));
            // Note: Fourth argument is dividend yield, left as default (flat curve at 0)

        // --- Pricing Engine ---
        // Choose the analytical Black-Scholes formula for European options
        boost::shared_ptr<PricingEngine> engine(
            new AnalyticEuropeanEngine(bsmProcess));

        // --- Option Object ---
        // Combine payoff and exercise into an option instrument
        VanillaOption option(payoff, exercise);

        // Attach the pricing engine to the option
        option.setPricingEngine(engine);

        // --- Perform Calculations ---
        // These calls trigger the pricing calculation internally
        std::cout << "Calculating NPV..." << std::endl;
        Real npv = option.NPV(); // <-- Set breakpoint HERE to debug into NPV calculation
        std::cout << "NPV calculated: " << npv << std::endl;

        std::cout << "Calculating Delta..." << std::endl;
        Real delta = option.delta(); // <-- Or set breakpoint HERE
        std::cout << "Delta calculated: " << delta << std::endl;

        std::cout << "Calculating Gamma..." << std::endl;
        Real gamma = option.gamma(); // <-- Or set breakpoint HERE
        std::cout << "Gamma calculated: " << gamma << std::endl;

        std::cout << "\nAll calculations completed successfully." << std::endl;

    } catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "Unknown error occurred." << std::endl;
    }

    return 0;
}