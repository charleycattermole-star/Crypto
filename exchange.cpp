#include "exchange.hpp"
#include "useraccount.hpp"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <map>
#include <vector>
#include <string>

// --- Private Helper ---
// Executes the trade, updates balances, and records the transaction.
void Exchange::ExecuteTrade(Order& incoming, Order& resting, int amount) {
    
    // We establish the buyer and seller references using if/else (no pointers, no ternary)
    Order& buyer = incoming; 
    Order& seller = resting; 
    
    if (incoming.side != "Buy") {
        buyer = resting; // The resting order must be the buyer
        seller = incoming; // The incoming order must be the seller
    }

    // CRITICAL CUSTOM RULE: Trade at the TAKER'S (incoming) price
    int execution_price = incoming.price; 
    int trade_value = amount * execution_price;
    
    // 1. Financial Settlement (Clean access using the dot operator on references)
    users_[buyer.username].Withdrawal("USD", trade_value); 
    users_[buyer.username].Deposit(buyer.asset, amount);            
    
    users_[seller.username].Withdrawal(seller.asset, amount);       
    users_[seller.username].Deposit("USD", trade_value);   
    
    // 2. Record Trade History
    Trade trade;
    trade.buyer_username = buyer.username;
    trade.seller_username = seller.username;
    trade.asset = buyer.asset;
    trade.amount = amount;
    trade.price = execution_price; 
    trade_history_.push_back(trade);
    
    // 3. Track FILLED ORDERS 
    Order filled_buy = buyer; 
    filled_buy.amount = amount;
    filled_buy.price = execution_price; 
    users_[buyer.username].AddFilledOrder(filled_buy);

    Order filled_sell = seller; 
    filled_sell.amount = amount;
    filled_sell.price = execution_price; 
    users_[seller.username].AddFilledOrder(filled_sell);
}

// --- Public Methods ---

void Exchange::MakeDeposit(std::string username, std::string asset, int amount) {
    if (users_.count(username) == 0) {
        users_.insert({username, UserAccount(username)});
    }
    users_[username].Deposit(asset, amount);
}

void Exchange::PrintUserPortfolios(std::ostream &os) {
    os << "User Portfolios (in alphabetical order):\n";
    for (auto& pair : users_) {
        os << pair.first << "'s Portfolio: ";
        pair.second.PrintPortfolio(os);
        os << "\n";
    }
}

bool Exchange::MakeWithdrawal(std::string username, std::string asset, int amount) {
    if (users_.count(username) == 0) {
        return false;
    }
    return users_[username].Withdrawal(asset, amount);
}

// AddOrder: The Order Matching Engine
bool Exchange::AddOrder(Order order) {
    if (users_.count(order.username) == 0) return false;
    UserAccount& user = users_[order.username];
    
    // 1. Fund Check (NO LOCKING)
    if (order.side == "Buy") {
        if (user.GetBalance("USD") < order.amount * order.price) {
            return false;
        }
    } else if (order.side == "Sell") {
        if (user.GetBalance(order.asset) < order.amount) {
            return false;
        }
    } else {
        return false;
    }
    
    // 2. Matching Logic
    if (order.side == "Buy") {
        std::map<int, std::vector<Order>>::iterator it = asks_.begin();
        while (it != asks_.end() && order.amount > 0) {
            int ask_price = (*it).first; // No arrow operator
            
            if (ask_price <= order.price) { 
                std::vector<Order>& orders_at_level = (*it).second;
                for (size_t i = 0; i < orders_at_level.size(); ) {
                    Order& resting_order = orders_at_level.at(i);
                    
                    int trade_amount = std::min(order.amount, resting_order.amount);
                    
                    ExecuteTrade(order, resting_order, trade_amount);
                    
                    order.amount -= trade_amount;
                    resting_order.amount -= trade_amount;

                    if (resting_order.amount == 0) {
                        std::swap(resting_order, orders_at_level.back());
                        orders_at_level.pop_back();
                    } else {
                        i++;
                    }

                    if (order.amount == 0) break;
                }
                
                if ((*it).second.empty()) {
                    it = asks_.erase(it);
                } else {
                    it++; 
                }
            } else {
                break; 
            }
        }
    } else { // order.side == "Sell"
        std::map<int, std::vector<Order>>::reverse_iterator r_it = bids_.rbegin();
        while (r_it != bids_.rend() && order.amount > 0) {
            int bid_price = (*r_it).first; // No arrow operator

            if (bid_price >= order.price) {
                std::vector<Order>& orders_at_level = (*r_it).second;
                for (size_t i = 0; i < orders_at_level.size(); ) {
                    Order& resting_order = orders_at_level.at(i);
                    
                    int trade_amount = std::min(order.amount, resting_order.amount);
                    
                    ExecuteTrade(order, resting_order, trade_amount);

                    order.amount -= trade_amount;
                    resting_order.amount -= trade_amount;

                    if (resting_order.amount == 0) {
                        std::swap(resting_order, orders_at_level.back());
                        orders_at_level.pop_back();
                    } else {
                        i++;
                    }

                    if (order.amount == 0) break;
                }

                if ((*r_it).second.empty()) {
                    r_it = std::map<int, std::vector<Order>>::reverse_iterator(bids_.erase(std::next(r_it).base()));
                } else {
                    r_it++; 
                }
            } else {
                break; 
            }
        }
    }

    // 3. Book Placement (If the order has remaining amount)
    if (order.amount > 0) {
        if (order.side == "Buy") {
            bids_[order.price].push_back(order);
        } else {
            asks_[order.price].push_back(order);
        }
        user.AddOrder(order); 
    }
    
    return true; 
}

void Exchange::PrintUsersOrders(std::ostream &os) {
    os << "Users Orders (in alphabetical order):\n";
    for (auto& pair : users_) {
        pair.second.PrintOrders(os);
        os << "\n";
    }
}

void Exchange::PrintTradeHistory(std::ostream &os) {
    os << "Trade History (in chronological order):\n";
    for (size_t i = 0; i < trade_history_.size(); ++i) {
        Trade trade = trade_history_.at(i);
        os << trade.buyer_username << " Bought " << trade.amount << " of " 
           << trade.asset << " From " << trade.seller_username << " for " 
           << trade.price << " USD\n";
    }
}

void Exchange::PrintBidAskSpread(std::ostream &os) {
    os << "Asset Bid Ask Spread (in alphabetical order):\n";
    
    std::map<std::string, std::pair<int, int>> spread_data;

    auto update_spread = [&](const Order& order, bool is_bid) {
        if (spread_data.count(order.asset) == 0) {
            spread_data.insert({order.asset, {0, 0}}); // {Bid, Ask}
        }
        
        if (is_bid) {
            if (order.price > spread_data[order.asset].first) {
                spread_data[order.asset].first = order.price;
            }
        } else {
            int current_ask = spread_data[order.asset].second;
            if (current_ask == 0 || order.price < current_ask) {
                spread_data[order.asset].second = order.price;
            }
        }
    };

    for (auto& price_pair : bids_) {
        for (auto& order : price_pair.second) {
            update_spread(order, true);
        }
    }
    
    for (auto& price_pair : asks_) {
        for (auto& order : price_pair.second) {
            update_spread(order, false);
        }
    }

    for (auto& pair : spread_data) {
        os << pair.first << ": Highest Open Buy = ";
        if (pair.second.first > 0) os << pair.second.first; else os << "NA";
        os << " USD and Lowest Open Sell = ";
        if (pair.second.second > 0) os << pair.second.second; else os << "NA";
        os << " USD\n";
    }
}