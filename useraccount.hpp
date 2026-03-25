#pragma once
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include "utility.hpp" 

class UserAccount {
private:
    std::string username_;
    std::map<std::string, int> portfolio_;
    std::vector<Order> open_orders_;
    std::vector<Order> filled_orders_; // For tracking history

public:
    UserAccount(std::string name);
    void Deposit(std::string asset, int amount);
    bool Withdrawal(std::string assert, int amount);
    
    // Core Getters (Non-const as per constraint)
    int GetBalance(std::string asset);
    std::string GetUsername();
    std::map<std::string, int> GetPortfolio();
    
    // Order and Printing Methods
    void PrintPortfolio(std::ostream &os);
    void PrintOrders(std::ostream &os);
    bool AddOrder(Order order); // Tracks open orders
    void AddFilledOrder(Order order); // Tracks filled portions
    std::vector<Order> GetOpenOrders();
    std::vector<Order> GetFilledOrders(); 
    void PerformBuy(Order buy_order, Trade trade); // Minimal implementation
    void PerformSell(Order sell_order, Trade trade); // Minimal implementation
};