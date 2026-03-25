#include "useraccount.hpp"
#include <iostream>
#include <string>
#include <algorithm>
#include <map>
#include <vector>
#include <utility>

UserAccount::UserAccount(std::string name) {
    username_ = name;
}

void UserAccount::Deposit(std::string asset, int amount) {
    if (amount > 0) {
        portfolio_[asset] = portfolio_[asset] + amount;
    }
}

bool UserAccount::Withdrawal(std::string asset, int amount) {
    if (amount <= 0) {
        return false;
    }
    if (GetBalance(asset) < amount) {
        return false;
    }

    portfolio_[asset] = portfolio_[asset] - amount;
    
    if (portfolio_[asset] == 0) {
        std::map<std::string, int>::iterator it = portfolio_.find(asset);
        if (it != portfolio_.end()) {
            portfolio_.erase(it);
        }
    }
    return true;
}

// --- Getters and Helpers ---

int UserAccount::GetBalance(std::string asset) {
    if (portfolio_.count(asset)) {
        return portfolio_[asset];
    }
    return 0; 
}

std::string UserAccount::GetUsername() {
    return username_;
}

std::map<std::string, int> UserAccount::GetPortfolio() {
    return portfolio_; 
}

void UserAccount::PrintPortfolio(std::ostream &os) {
    for (auto& pair : portfolio_) {
        os << pair.first << ": " << pair.second << ", "; 
    }
}

// --- Order Tracking and Printing (.at() for Vectors) ---

void UserAccount::AddFilledOrder(Order order) {
    filled_orders_.push_back(order);
}

bool UserAccount::AddOrder(Order order) {
    open_orders_.push_back(std::move(order));
    return true;
}

std::vector<Order> UserAccount::GetOpenOrders() {
    return open_orders_;
}

std::vector<Order> UserAccount::GetFilledOrders() {
    return filled_orders_;
}

void UserAccount::PrintOrders(std::ostream &os) {
    os << GetUsername() << "'s Open Orders (in chronological order):\n";
    for (size_t i = 0; i < open_orders_.size(); ++i) {
        os << open_orders_.at(i) << "\n";
    }

    os << GetUsername() << "'s Filled Orders (in chronological order):\n";
    for (size_t i = 0; i < filled_orders_.size(); ++i) {
        Order filled = filled_orders_.at(i);
        
        if (filled.side == "Buy") {
             // Seller information is simplified/stubbed as required by project context
             os << "Buy " << filled.amount << " " << filled.asset << " at " 
                << filled.price << " USD by " << filled.username << "\n"; 
        } else {
             os << "Sell " << filled.amount << " " << filled.asset << " at "
                << filled.price << " USD by " << filled.username << "\n"; 
        }
    }
}

void UserAccount::PerformBuy(Order buy_order, Trade trade) {}
void UserAccount::PerformSell(Order sell_order, Trade trade) {}