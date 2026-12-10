

#include <map>
#include <set>
#include <string>
#include <vector>

struct Transaction {
  Transaction(std::string category, double amount, int timestamp)
      : _category(category), _amount(amount), _timestamp(timestamp) {}

  bool operator<(const Transaction &other) {
    return (_category < other._category) || ((_category == other._category) && _timestamp < other._timestamp);
  }

  std::string _category;
  double _amount;
  int _timestamp;
};

class TransactionManager {
public:
  void addTransaction(const Transaction &trans) { category_grouped_transactions[trans._category].insert(trans); }

  int getTotalByCategory(const std::string &category) const {
    int sum = 0;
    for (const auto &trans : category_grouped_transactions.at(category)) {
      sum += trans._amount;
    }
    return sum;
  }

  int getTotalByCategoryInTimeRange(const std::string &category, int begin, int end) const {
    int sum = 0;
    for (const auto &trans : category_grouped_transactions.at(category)) {
      if (begin <= trans._timestamp && trans._timestamp <= end)
        sum += trans._amount;
    }
    return sum;
  }

  std::vector<std::string> getAllCategories() const {
    std::vector<std::string> result;
    result.reserve(category_grouped_transactions.size());
    for (const auto &[category, s] : category_grouped_transactions) {
      result.emplace_back(category);
    }
    return result;
  }

private:
  std::map<std::string, std::set<Transaction>> category_grouped_transactions;
};

void test_TransManager() {
  {
    TransactionManager manager;
    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    double foodTotal = manager.getTotalByCategory("Food");
    // foodTotal == 105.0

    double foodInRange = manager.getTotalByCategoryInTimeRange("Food", 1000, 1002);
    // foodInRange == 80.0

    auto categories = manager.getAllCategories();
    // categories содержит ["Food", "Transport"]
  }
}

int main() { test_TransManager(); }
