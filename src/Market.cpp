#include <iostream>
#include <vector>
#include "snowball/Market.hpp"
#include "snowball/Stock.hpp"
#include "snowball/Player.hpp"
#include "snowball/Utilities.hpp"

Market::Market() {
    stocks.reserve(num_stocks);
    changes = std::vector<std::optional<int32_t>>(15, std::nullopt);
    for (int i = 0; i < num_stocks; i++) {
        stocks.push_back(Stock(stockNames[i]));
        using_stocks.push_back(stockNames[i]);
    }
    numPlayers = 0;
    rng = std::mt19937(std::random_device()());
    distribution = std::discrete_distribution<int>(std::begin(probabilities), std::end(probabilities));
}

Market::~Market() = default;

ReturnCode Market::addPlayer(PlayerID playerID, std::string name) {
    if (players.count(playerID) == 1) {
        players[playerID].username = name;
        std::string ret = "Name changed!\n";
        return ReturnCode(0, ret);
    } else if ((numPlayers + 1) * num_companies_owned > num_stocks) {
        std::string ret = "Hit player limit! Cannot add this player!\n";
        return ReturnCode(1, ret);
    }

    players[playerID] = Player(num_stocks, playerID, name, num_influences, num_reports);
    numPlayers++;

    std::string ret = "Added!\n";
    std::string bret = "Added " + name + " to the project!\n";
    return ReturnCode(0, ret, bret);
}

ReturnCode Market::startProject() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(using_stocks.begin(), using_stocks.end(), g);

    uint32_t index = 0;
    for (auto& p : players) {
        for (int i = 0; i < num_companies_owned; i++) {
            p.second.companies_owned.insert(using_stocks[index]);
            index++;
        }
    }

    return ReturnCode(0, "Starting", "Starting");
}

ReturnCode Market::endProject() {
    std::string ret = "";
    std::string bret = "";

    for (auto p : players) {
        for (int i = 0; i < num_stocks; i++) {
            for (auto company : p.second.companies_owned) {
                if (company == stocks[i].name) {
                    p.second.result += company_worth * (stocks[i].price * p.second.owned[i]);
                    p.second.result += (company_worth + 2) * stocks[i].price;
                }
            }
            p.second.result += stocks[i].price * p.second.owned[i];
        }
    }

    std::vector<std::pair<Money, std::string>> results;
    for (auto p : players) {
        results.push_back({p.second.result, p.second.username});
    }
    std::sort(results.begin(), results.end(), std::greater<std::pair<Money, std::string>>());

    bret += "Winner: " + results[0].second + " - $" + std::to_string(results[0].first) + "\n";
    for (int i = 1; i < numPlayers; i++) {
        bret += results[i].second + " - $" + std::to_string(results[i].first) + "\n";
    } 
    return ReturnCode(0, ret, bret);
}

ReturnCode Market::influenceMarket(PlayerID id, std::string stock, int32_t direction) {
    if (players[id].punishment != 0) {
        std::string ret = "Cannot influence because you were caught rigging\n You can influence again after " + std::to_string(players[id].punishment) + " rounds!\n";
        return ReturnCode(1, ret);
    } else if (players[id].influences == 0) {
        std::string ret = "No more influences. Please wait until next time period!\n";
        return ReturnCode(1, ret);
    } else if (direction > 1 || direction < -1 || direction == 0) {
        std::string ret = "Influence direction must be -1 or 1.\n";
        return ReturnCode(1, ret);
    }

    for (int i = 0; i < num_stocks; i++) {
        if (stocks[i].name == stock) {
            if (stocks[i].price == 1 && direction == -1) {
                std::string ret = "Cannot influence a stock to go below 1.\n";
                return ReturnCode(1, ret);
            }
            if (!changes[i].has_value()) {
                changes[i] = direction;
            } else {
                *changes[i] += direction;
            }
            players[id].influences--;

            std::string ret = stock + " influenced by " + std::to_string(direction) + ".\n";
            return ReturnCode(0, ret);
        }
    }

    std::string ret = "The stock: " + stock + " does not exist!\n";
    return ReturnCode(1, ret);
}

ReturnCode Market::buyStock(PlayerID id, std::string stock, uint32_t amount) {
    for (int i = 0; i < num_stocks; i++) {
        if (stocks[i].name == stock) {
            if (players[id].money >= ((stocks[i].price * amount) + brokerage_fee)) {
                players[id].owned[i] += amount;
                players[id].money -= ((stocks[i].price * amount) + brokerage_fee);

                std::string ret = "Bought " + std::to_string(amount) + " units of " + stock + ".\nCurrent Balance: " + std::to_string(players[id].money) + "\n";
                std::string bret = players[id].username + " bought " + std::to_string(amount) + " units of " + stock + "\n";
                return ReturnCode(0, ret, bret);
            } else {
                // not enough money
                std::string ret = "Not enough money to buy " + std::to_string(amount) + " units of " + stock + "\nCurrent Balance: " + std::to_string(players[id].money) + "\n";
                return ReturnCode(1, ret);
            }
        }
    }

    std::string ret = "The stock: " + stock + " does not exist!\n";
    return ReturnCode(1, ret);
}

ReturnCode Market::sellStock(PlayerID id, std::string stock, uint32_t amount) {
    for (int i = 0; i < num_stocks; i++) {
        if (stocks[i].name == stock) {
            if (players[id].owned[i] >= amount) {
                players[id].owned[i] -= amount;
                players[id].money += amount * stocks[i].price;

                std::string ret = "Sold " + std::to_string(amount) + "units of " + stock + "\nCurrent Balance: " + std::to_string(players[id].money) + "\n";
                std::string bret = "Player sold " + std::to_string(amount) + "units of " + stock + "\n";
                return ReturnCode(0, ret, bret);
            } else {
                // dont have enough stocks to sell that amount
                std::string ret = "You do not own enough units to sell " + std::to_string(amount) + " units of " + stock + "\nCurrently you own: " + std::to_string(players[id].owned[i]) + " units\n";
                return ReturnCode(1, ret);
            }
        }
    }

    std::string ret = "The stock: " + stock + " does not exist!\n";
    return ReturnCode(1, ret);
}


ReturnCode Market::reportPlayer(PlayerID id, std::string stock) {
    if (players[id].reports == 0) {
        std::string ret = "You have no more reports!\n";
        return ReturnCode(1, ret);
    }

    if (players[id].money >= report_cost) {
        players[id].money -= report_cost;
        players[id].reports--;
        for (auto& p : players) {
            if (p.first != id) {
                for (auto company : p.second.companies_owned) {
                    if (company == stock) {
                        // successful report
                        p.second.companies_owned.erase(company);
                        p.second.punishment = caught_rigging;
                        std::string ret = "Successful report!\n" + p.second.username + " will be under scrutiny for the next " + std::to_string(caught_rigging) + " rounds!\nYou have " + std::to_string(players[id].reports) + " reports left.\n";
                        return ReturnCode(0, ret);
                    }
                }
            }
        }
        // unsuccessful report
        players[id].money -= false_report_fine;
        players[id].money = std::max(0, players[id].money);
        std::string ret = "Unsuccessful report!\n You will be fined $" + std::to_string(false_report_fine) + "\nYou have " + std::to_string(players[id].reports) + " reports left.\n";
        return ReturnCode(1, ret);
    } else {
        std::string ret = "Not enough money to report. Reporting costs $" + std::to_string(report_cost) + "\nCurrently you have: $" + std::to_string(players[id].money) + "\nYou have " + std::to_string(players[id].reports) + " reports left.\n";
        return ReturnCode(1, ret);
    }
}


void Market::updateMarket() {
    for (int i = 0; i < num_stocks; i++) {
        // update stock here
        if (!changes[i].has_value()) {
            changes[i] = int(distribution(rng) - 2);
        }
        if (stocks[i].price == 1) {
            stocks[i].price += abs(changes[i].value());
        } else {
            stocks[i].price += changes[i].value();
        }
        // reset to nullopt
        changes[i].reset();
    }

    // reset player influences
    for (auto& player : players) {
        player.second.influences = num_influences;
        if (player.second.punishment != 0) {
            player.second.punishment--;
        }
    }

    // scale reporting cost;
    report_cost += report_cost_multiplier;
}

std::vector<Stock> Market::getMarket() {
    return stocks;
}



// GETTERS

ReturnCode Market::getBalance(PlayerID id) {
    Money bal = players[id].money;
    std::string ret = "Balance: " + std::to_string(bal) + "\n";
    return ReturnCode(0, ret);
}

ReturnCode Market::getStocks(PlayerID id) {
    std::string ret = "--- OWNED ---\n";
    for (int i = 0; i < num_stocks; i++) {
        ret += stocks[i].name + ": " + std::to_string(players[id].owned[i]) + "\n";
    }
    return ReturnCode(0, ret);
}

ReturnCode Market::getInfluences(PlayerID id) {
    uint16_t inf = players[id].influences;
    std::string ret = "Influences: " + std::to_string(inf) + "\n";
    return ReturnCode(0, ret);
}

ReturnCode Market::getCompaniesOwned(PlayerID id) {
    std::string ret = "You own: ";
    for (auto str : players[id].companies_owned) {
        ret += str + " ";
    }
    ret += "\n";
    return ReturnCode(0, ret);
}

ReturnCode Market::getReports(PlayerID id) {
    std::string ret = "You have " + std::to_string(players[id].reports) + " reports left.\n";
    return ReturnCode(0, ret);
}

ReturnCode Market::getReportCost(PlayerID id) {
    std::string ret = "Current cost of reporting is: $" + std::to_string(report_cost) + ".\n";
    return ReturnCode(0, ret);
}