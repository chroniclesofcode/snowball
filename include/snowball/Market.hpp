#pragma once
#include <vector>
#include <list>
#include <string>
#include <random>
#include <unordered_map>
#include <algorithm>
#include "snowball/Stock.hpp"
#include "snowball/Player.hpp"
#include "snowball/Utilities.hpp"

class Market {
public:
    Market();
    ~Market();

    // fore the project starts
    ReturnCode addPlayer(PlayerID playerID, std::string name);
    ReturnCode startProject();
    ReturnCode endProject();

    // command options
    ReturnCode influenceMarket(PlayerID id, std::string stock, int32_t direction);
    ReturnCode buyStock(PlayerID id, std::string stock, uint32_t amount);
    ReturnCode sellStock(PlayerID id, std::string stock, uint32_t amount);

    ReturnCode reportPlayer(PlayerID id, std::string stock);

    // at the end of the 20 seconds
    void updateMarket();
    std::vector<Stock> getMarket();
    
    // getters
    ReturnCode getBalance(PlayerID id);
    ReturnCode getStocks(PlayerID id);
    ReturnCode getInfluences(PlayerID id);
    ReturnCode getCompaniesOwned(PlayerID id);
    ReturnCode getReports(PlayerID id);
    ReturnCode getReportCost(PlayerID id);
    

private:

    /* Private Variables */
    uint32_t numPlayers;
    Money report_cost = 100;
    
    std::vector<Stock> stocks;
    std::vector<std::optional<int32_t>> changes;
    std::vector<std::string> using_stocks;
    std::unordered_map<PlayerID, Player> players;
    
    std::mt19937 rng;
    std::discrete_distribution<int> distribution;

    // constant variables
    const Money false_report_fine = 100;
    const Money brokerage_fee = 5;
    const Money report_cost_multiplier = 5;

    const uint16_t num_reports = 2;
    const uint16_t num_influences = 1;
    const uint16_t caught_rigging = 6;

    const uint32_t company_worth = 3;
    const uint32_t num_companies_owned = 3;
    const uint32_t num_stocks = 16;
    
    const double probabilities[5] = {0.05, 0.25, 0.4, 0.25, 0.05};
    const std::vector<std::string> stockNames = {
        "AMZN", "TSLA", "AAPL", "NVDA", "SNAP", "GOOGL", "GME", "META",
        "NFLX", "MSFT", "AMD", "INTC", "MCD", "BABA", "NKE", "BHP", "HSBC",
        "ADBE", "BRK", "CBA", "NAB", "WBC", "ANZ", "MQG", "WES"
    };
};