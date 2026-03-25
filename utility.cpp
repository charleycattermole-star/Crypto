#include "utility.hpp"
#include <iostream>
#include <string>

// Implementation of the Order equality operator (must be const as required by the header)
bool Order::operator==(const Order &other) const {
  return (username == other.username &&
          side == other.side &&
          asset == other.asset &&
          amount == other.amount &&
          price == other.price);
}

// Implementation of the Order stream insertion operator (for printing)
std::ostream &operator<<(std::ostream &os, const Order &order) {
  os << order.side << " " << order.amount << " " << order.asset << " at "
     << order.price << " USD by " << order.username;
  return os;
}