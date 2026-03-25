#pragma once
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include "utility.hpp"
#include "useraccount.hpp"

class Exchange {
private:
    std::map<std::string, UserAccount> users_; 
    std::map<int, std::vector<Order>> bids_; 
    std::map<int, std::vector<Order>> asks_; 
    std::vector<Trade> trade_history_; 

    // Helper: Executes trade settlement (no pointers/arrows)
    void ExecuteTrade(Order& incoming, Order& resting, int amount);

public:
  void MakeDeposit(std::string username, std::string asset,
                   int amount);
  void PrintUserPortfolios(std::ostream &os);
  bool MakeWithdrawal(std::string username, std::string asset,
                      int amount);
  bool AddOrder(Order order);
  void PrintUsersOrders(std::ostream &os);
  void PrintTradeHistory(std::ostream &os);
  void PrintBidAskSpread(std::ostream &os);
};