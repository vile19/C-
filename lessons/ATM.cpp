#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
enum class TxResult {
    Ok,
    InvalidAmount,
    InsufficientBalance,
    HistoryFull,
    SameAccount
};

const char* describe(TxResult result) {
    switch (result) {
        case TxResult::Ok:                  return "Success";
        case TxResult::InvalidAmount:       return "Invalid amount";
        case TxResult::InsufficientBalance: return "Insufficient balance";
        case TxResult::HistoryFull:         return "Transaction list is full";
        case TxResult::SameAccount:         return "Cannot transfer to the same account";
    }
    return "Unknown error";
}

class Transaction {
public:
    enum class Type { Deposit, Withdrawal, TransferIn, TransferOut };

    Transaction(Type type, double amount) : type_(type), amount_(amount) {}

    Type type() const { return type_; }
    double amount() const { return amount_; }

    // Money coming into the account (deposit or incoming transfer).
    bool isCredit() const {
        return type_ == Type::Deposit || type_ == Type::TransferIn;
    }

    const char* label() const {
        switch (type_) {
            case Type::Deposit:     return "Deposit";
            case Type::Withdrawal:  return "Withdrawal";
            case Type::TransferIn:  return "Transfer in";
            case Type::TransferOut: return "Transfer out";
        }
        return "Unknown";
    }

private:
    Type type_;
    double amount_;
};

struct Statistics {
    double totalDeposits = 0;
    double totalWithdrawals = 0;
    double largest = 0;
    double smallest = 0;
    double average = 0;

    double net() const { return totalDeposits - totalWithdrawals; }
};

class TransactionHistory {
public:
    explicit TransactionHistory(std::size_t capacity = 100) : capacity_(capacity) {
        entries_.reserve(capacity_);
    }

    bool isFull() const { return entries_.size() >= capacity_; }

    bool record(const Transaction& transaction) {
        if (isFull()) return false;
        entries_.push_back(transaction);
        return true;
    }

    const std::vector<Transaction>& entries() const { return entries_; }

    std::optional<Statistics> statistics() const {
        if (entries_.empty()) return std::nullopt;

        Statistics stats;
        stats.largest = stats.smallest = entries_.front().amount();
        double sum = 0;

        for (const Transaction& t : entries_) {
            const double amount = t.amount();
            (t.isCredit() ? stats.totalDeposits : stats.totalWithdrawals) += amount;
            sum += amount;
            stats.largest = std::max(stats.largest, amount);
            stats.smallest = std::min(stats.smallest, amount);
        }

        stats.average = sum / static_cast<double>(entries_.size());
        return stats;
    }

private:
    std::size_t capacity_;
    std::vector<Transaction> entries_;
};

class BankAccount {
public:
    BankAccount(std::string ownerName, double startBalance,
                std::size_t historyCapacity = 100)
        : owner_(std::move(ownerName)),
          balance_(startBalance < 0 ? 0 : startBalance),
          history_(historyCapacity) {}

    virtual ~BankAccount() = default;

    BankAccount(const BankAccount&) = delete;
    BankAccount& operator=(const BankAccount&) = delete;

    const std::string& owner() const { return owner_; }
    double balance() const { return balance_; }
    const TransactionHistory& history() const { return history_; }

    virtual std::string typeName() const = 0;
    virtual double availableToWithdraw() const = 0;

    [[nodiscard]] TxResult deposit(double amount) {
        if (!isValidAmount(amount)) return TxResult::InvalidAmount;
        if (history_.isFull())      return TxResult::HistoryFull;

        balance_ += amount;
        history_.record({Transaction::Type::Deposit, amount});
        return TxResult::Ok;
    }

    [[nodiscard]] TxResult withdraw(double amount) {
        if (!isValidAmount(amount))            return TxResult::InvalidAmount;
        if (amount > availableToWithdraw())    return TxResult::InsufficientBalance;
        if (history_.isFull())                 return TxResult::HistoryFull;

        balance_ -= amount;
        history_.record({Transaction::Type::Withdrawal, amount});
        return TxResult::Ok;
    }

    [[nodiscard]] TxResult transferTo(BankAccount& other, double amount) {
        if (&other == this)                    return TxResult::SameAccount;
        if (!isValidAmount(amount))            return TxResult::InvalidAmount;
        if (amount > availableToWithdraw())    return TxResult::InsufficientBalance;
        if (history_.isFull() || other.history_.isFull())
                                               return TxResult::HistoryFull;

        balance_ -= amount;
        other.balance_ += amount;
        history_.record({Transaction::Type::TransferOut, amount});
        other.history_.record({Transaction::Type::TransferIn, amount});
        return TxResult::Ok;
    }

private:
    static bool isValidAmount(double amount) {
        return std::isfinite(amount) && amount > 0;
    }

    std::string owner_;
    double balance_;
    TransactionHistory history_;   // composition
};

class CheckingAccount : public BankAccount {
public:
    CheckingAccount(std::string owner, double startBalance, double overdraftLimit = 0)
        : BankAccount(std::move(owner), startBalance),
          overdraftLimit_(std::max(0.0, overdraftLimit)) {}

    std::string typeName() const override { return "Checking"; }

    double availableToWithdraw() const override {
        return balance() + overdraftLimit_;
    }

private:
    double overdraftLimit_;
};

class SavingsAccount : public BankAccount {
public:
    SavingsAccount(std::string owner, double startBalance, double minimumBalance)
        : BankAccount(std::move(owner), startBalance),
          minimumBalance_(std::max(0.0, minimumBalance)) {}

    std::string typeName() const override { return "Savings"; }

    double availableToWithdraw() const override {
        return std::max(0.0, balance() - minimumBalance_);
    }

private:
    double minimumBalance_;
};


class Bank {
public:
    void addAccount(std::unique_ptr<BankAccount> account) {
        accounts_.push_back(std::move(account));
    }

    std::size_t accountCount() const { return accounts_.size(); }
    const BankAccount& account(std::size_t index) const { return *accounts_.at(index); }
    int successfulTransactions() const { return successfulTransactions_; }

    TxResult deposit(std::size_t index, double amount) {
        return track(accounts_.at(index)->deposit(amount));
    }

    TxResult withdraw(std::size_t index, double amount) {
        return track(accounts_.at(index)->withdraw(amount));
    }

    TxResult transfer(std::size_t from, std::size_t to, double amount) {
        return track(accounts_.at(from)->transferTo(*accounts_.at(to), amount));
    }

private:
    TxResult track(TxResult result) {
        if (result == TxResult::Ok) ++successfulTransactions_;
        return result;
    }

    std::vector<std::unique_ptr<BankAccount>> accounts_;
    int successfulTransactions_ = 0;
};

class ConsoleUI {
public:
    explicit ConsoleUI(Bank bank) : bank_(std::move(bank)) {}

    void run() {
        int choice = 0;
        do {
            showMenu();
            choice = readValue<int>().value_or(0);
            if (inputClosed_) break;
            dispatch(choice);
        } while (choice != 6 && !inputClosed_);
    }

private:
    static std::string birr(double value) {
        std::ostringstream out;
        out << std::fixed << std::setprecision(2) << value << " birr";
        return out.str();
    }

    static std::string tag(const BankAccount& acc) {
        return acc.owner() + " [" + acc.typeName() + "]";
    }

    template <typename T>
    std::optional<T> readValue() {
        T value{};
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) {
            inputClosed_ = true;
            return std::nullopt;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::optional<double> promptAmount(const std::string& prompt) {
        std::cout << prompt;
        auto amount = readValue<double>();
        if (!amount && !inputClosed_) std::cout << "Invalid amount\n";
        return amount;
    }

    std::optional<std::size_t> chooseAccount(const std::string& prompt) {
        std::cout << "\n" << prompt << "\n";
        for (std::size_t i = 0; i < bank_.accountCount(); ++i) {
            const BankAccount& acc = bank_.account(i);
            std::cout << i + 1 << ". " << tag(acc)
                      << " (" << birr(acc.balance()) << ")\n";
        }
        std::cout << "Enter account number: ";

        auto number = readValue<int>();
        if (!number || *number < 1 ||
            *number > static_cast<int>(bank_.accountCount())) {
            if (!inputClosed_) std::cout << "Invalid account\n";
            return std::nullopt;
        }
        return static_cast<std::size_t>(*number - 1);
    }

    void showMenu() const {
        std::cout << "\n1. Check balances\n"
                     "2. Deposit\n"
                     "3. Withdrawal\n"
                     "4. Transfer between accounts\n"
                     "5. View transactions and statistics\n"
                     "6. Exit\n"
                     "Enter choice: ";
    }

    void dispatch(int choice) {
        switch (choice) {
            case 1: showBalances(); break;
            case 2:
                singleAccountOperation(
                    "Deposit into which account?", "Deposit amount: ",
                    "Successful deposit!",
                    [this](std::size_t i, double a) { return bank_.deposit(i, a); });
                break;
            case 3:
                singleAccountOperation(
                    "Withdraw from which account?", "Withdrawal amount: ",
                    "Successful withdrawal!",
                    [this](std::size_t i, double a) { return bank_.withdraw(i, a); });
                break;
            case 4: handleTransfer(); break;
            case 5: handleHistory(); break;
            case 6:
                std::cout << "Thank you for banking with us\n"
                          << "Total successful transactions: "
                          << bank_.successfulTransactions() << "\n";
                break;
            default: std::cout << "Invalid choice\n";
        }
    }

    void showBalances() const {
        std::cout << "\n";
        for (std::size_t i = 0; i < bank_.accountCount(); ++i) {
            const BankAccount& acc = bank_.account(i);
            std::cout << tag(acc) << ": " << birr(acc.balance()) << "\n";
        }
    }

    void reportFailure(TxResult result, std::size_t sourceIndex) const {
        std::cout << describe(result) << "\n";
        if (result == TxResult::InsufficientBalance) {
            std::cout << "Available to withdraw: "
                      << birr(bank_.account(sourceIndex).availableToWithdraw()) << "\n";
        }
    }

    template <typename Operation>
    void singleAccountOperation(const std::string& accountPrompt,
                                const std::string& amountPrompt,
                                const std::string& successMessage,
                                Operation operation) {
        auto index = chooseAccount(accountPrompt);
        if (!index) return;
        auto amount = promptAmount(amountPrompt);
        if (!amount) return;

        const TxResult result = operation(*index, *amount);
        if (result != TxResult::Ok) {
            reportFailure(result, *index);
            return;
        }
        std::cout << successMessage << "\nNew balance: "
                  << birr(bank_.account(*index).balance()) << "\n";
    }

    void handleTransfer() {
        auto from = chooseAccount("Transfer FROM which account?");
        if (!from) return;
        auto to = chooseAccount("Transfer TO which account?");
        if (!to) return;
        auto amount = promptAmount("Transfer amount: ");
        if (!amount) return;

        const TxResult result = bank_.transfer(*from, *to, *amount);
        if (result != TxResult::Ok) {
            reportFailure(result, *from);
            return;
        }
        std::cout << "Successful transfer!\n";
        for (std::size_t i : {*from, *to}) {
            const BankAccount& acc = bank_.account(i);
            std::cout << acc.owner() << " balance: " << birr(acc.balance()) << "\n";
        }
    }

    void handleHistory() {
        auto index = chooseAccount("Show history for which account?");
        if (!index) return;

        const BankAccount& acc = bank_.account(*index);
        const auto stats = acc.history().statistics();
        if (!stats) {
            std::cout << "\nNo transactions yet\n";
            return;
        }

        std::cout << "\nTransactions for " << tag(acc) << ":\n";
        int number = 1;
        for (const Transaction& t : acc.history().entries()) {
            std::string label = t.label();
            label.resize(13, ' ');
            std::cout << number++ << ". " << label
                      << (t.isCredit() ? '+' : '-') << birr(t.amount()) << "\n";
        }

        std::cout << "\nTotal deposits: "       << birr(stats->totalDeposits)
                  << "\nTotal withdrawals: "    << birr(stats->totalWithdrawals)
                  << "\nNet total: "            << birr(stats->net())
                  << "\nLargest transaction: "  << birr(stats->largest)
                  << "\nSmallest transaction: " << birr(stats->smallest)
                  << "\nAverage transaction: "  << birr(stats->average) << "\n";
    }

    Bank bank_;                 
    bool inputClosed_ = false;
};

int main() {
    Bank bank;
    bank.addAccount(std::make_unique<CheckingAccount>("zerubabel", 5000, 1000)); 
    bank.addAccount(std::make_unique<SavingsAccount>("liya", 3000, 500));         

    ConsoleUI ui(std::move(bank));
    ui.run();
    return 0;
}