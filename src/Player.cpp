#include "snowball/Player.hpp"

Player::Player(uint32_t numStocks, PlayerID playerID, std::string name, uint16_t inf, uint16_t rep) {
    owned = std::vector<uint32_t>(numStocks, 0);
    money = 100;
    id = playerID;
    influences = inf;
    username = name;
    result = 0;
    punishment = 0;
    reports = rep;
}