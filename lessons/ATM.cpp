#include <algorithm>
#include <cassert>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>
#include <vector>
#include <map>
#include <numeric>
#include <unordered_map>

inline std::string trim(const std::string& text) {
    const char* whitespace = " \t\r\n";
    const auto first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    const auto last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

class Money {
public:
    static constexpr std::int64_t kSantimPerBirr = 100;
    static constexpr std::int64_t kMaxBirr = 1'000'000'000'000;   // one trillion birr
    static constexpr std::int64_t kMaxSantim = kMaxBirr * kSantimPerBirr;

    constexpr Money() = default;

    static constexpr Money fromSantim(std::int64_t santim) { return Money(santim); }
    static constexpr Money fromBirr(std::int64_t birr) { return Money(birr * kSantimPerBirr); }


    static constexpr Money limit() { return Money(kMaxSantim); }


    static std::optional<Money> parse(const std::string& raw);

    constexpr std::int64_t santim() const { return santim_; }
    constexpr bool isPositive() const { return santim_ > 0; }

    constexpr Money operator+(Money other) const { return Money(santim_ + other.santim_); }
    constexpr Money operator-(Money other) const { return Money(santim_ - other.santim_); }
    constexpr Money& operator+=(Money other) { santim_ += other.santim_; return *this; }
    constexpr Money& operator-=(Money other) { santim_ -= other.santim_; return *this; }

    constexpr bool operator==(Money o) const { return santim_ == o.santim_; }
    constexpr bool operator!=(Money o) const { return santim_ != o.santim_; }
    constexpr bool operator<(Money o) const { return santim_ < o.santim_; }
    constexpr bool operator>(Money o) const { return santim_ > o.santim_; }
    constexpr bool operator<=(Money o) const { return santim_ <= o.santim_; }
    constexpr bool operator>=(Money o) const { return santim_ >= o.santim_; }


    Money averagedOver(std::size_t count) const {
        assert(count > 0 && santim_ >= 0);
        const auto n = static_cast<std::int64_t>(count);
        return Money((santim_ + n / 2) / n);
    }

    std::string toString() const {
        const bool negative = santim_ < 0;
        const std::int64_t magnitude = negative ? -santim_ : santim_;
        const std::int64_t whole = magnitude / kSantimPerBirr;
        const std::int64_t fraction = magnitude % kSantimPerBirr;

        std::string text = negative ? "-" : "";
        text += std::to_string(whole);
        text += '.';
        if (fraction < 10) text += '0';
        text += std::to_string(fraction);
        return text;
    }

private:
    constexpr explicit Money(std::int64_t santim) : santim_(santim) {}

    static constexpr bool isDigit(char c) { return c >= '0' && c <= '9'; }

    std::int64_t santim_ = 0;
};

inline std::optional<Money> Money::parse(const std::string& raw) {
    const std::string text = trim(raw);
    std::size_t i = 0;


    std::int64_t whole = 0;
    while (i < text.size() && isDigit(text[i])) {
        whole = whole * 10 + (text[i] - '0');
        if (whole > kMaxBirr) return std::nullopt;
        ++i;
    }
    if (i == 0) return std::nullopt;


    std::int64_t fraction = 0;
    if (i < text.size() && text[i] == '.') {
        ++i;
        const std::size_t start = i;
        while (i < text.size() && isDigit(text[i])) {
            fraction = fraction * 10 + (text[i] - '0');
            ++i;
            if (i - start > 2) return std::nullopt;
        }
        const std::size_t digits = i - start;
        if (digits == 0) return std::nullopt;
        if (digits == 1) fraction *= 10;
    }

    if (i != text.size()) return std::nullopt; 

    const std::int64_t total = whole * kSantimPerBirr + fraction;
    if (total > kMaxSantim) return std::nullopt;
    return Money(total);
}
enum class TxResult {
    Ok,
    InvalidAmount,
    InsufficientBalance,
    HistoryFull,
    LimitExceeded,
    SameAccount
};

inline const char* describe(TxResult result) {
    switch (result) {
        case TxResult::Ok:                  return "Success";
        case TxResult::InvalidAmount:       return "Invalid amount";
        case TxResult::InsufficientBalance: return "Insufficient balance";
        case TxResult::HistoryFull:         return "Transaction list is full";
        case TxResult::LimitExceeded:       return "Balance limit exceeded";
        case TxResult::SameAccount:         return "Cannot transfer to the same account";
    }
    return "Unknown error";
}

class Transaction {
public:
    enum class Type { Deposit, Withdrawal, TransferIn, TransferOut };

    Transaction(Type type, Money amount) : type_(type), amount_(amount) {}

    Type type() const { return type_; }
    Money amount() const { return amount_; }

    // Money coming into the account (deposit or incoming transfer).
    bool isMoneyIn() const {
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
    Money amount_;
};

struct Statistics {
    std::size_t countIn = 0;
    std::size_t countOut = 0;
    Money totalIn;
    Money totalOut;
    Money largest;     // largest single transaction, either direction
    Money smallest;    // smallest single transaction, either direction
    std::map<std::string, Money> totalsByType;
    std::unordered_map<std::string, std::size_t> countsByType;

    std::size_t count() const { return countIn + countOut; }
    Money net() const { return totalIn - totalOut; }

    Money averageAll() const { return (totalIn + totalOut).averagedOver(count()); }

    std::optional<Money> averageIn() const {
        if (countIn == 0) return std::nullopt;
        return totalIn.averagedOver(countIn);
    }
    std::optional<Money> averageOut() const {
        if (countOut == 0) return std::nullopt;
        return totalOut.averagedOver(countOut);
    }
};

class TransactionHistory {
public:
    explicit TransactionHistory(std::size_t capacity) : capacity_(capacity) {
        entries_.reserve(capacity_);       // all memory is claimed up front
    }

    bool isFull() const { return entries_.size() >= capacity_; }
    std::size_t size() const { return entries_.size(); }
    const std::vector<Transaction>& entries() const { return entries_; }

    void record(const Transaction& transaction) noexcept {
        assert(!isFull());
        entries_.push_back(transaction);
    }

    std::optional<Statistics> statistics() const {
        if (entries_.empty()) return std::nullopt;

        Statistics stats;
        auto it = entries_.cbegin();
        stats.largest = stats.smallest = it->amount();

        for (; it != entries_.cend(); ++it) {
            const Transaction& transaction = *it;
            const Money amount = transaction.amount();

            if (transaction.isMoneyIn()) {
                stats.totalIn += amount;
                ++stats.countIn;
            } else {
                stats.totalOut += amount;
                ++stats.countOut;
            }

            const std::string type = transaction.label();
            stats.totalsByType[type] += amount;
            ++stats.countsByType[type];
            stats.largest = std::max(stats.largest, amount);
            stats.smallest = std::min(stats.smallest, amount);
        }
        return stats;
    }

private:
    std::size_t capacity_;
    std::vector<Transaction> entries_;
};

constexpr std::size_t kDefaultHistoryCapacity = 100;

class BankAccount {
public:
    BankAccount(std::string ownerName, Money openingBalance,
                std::size_t historyCapacity = kDefaultHistoryCapacity)
        : owner_(std::move(ownerName)),
          balance_(validatedOpeningBalance(openingBalance)),
          history_(historyCapacity) {}

    virtual ~BankAccount() = default;

    BankAccount(const BankAccount&) = delete;
    BankAccount& operator=(const BankAccount&) = delete;

    const std::string& owner() const { return owner_; }
    Money balance() const { return balance_; }
    const TransactionHistory& history() const { return history_; }

    // The only things subclasses must define.
    virtual std::string typeName() const = 0;
    virtual Money availableToWithdraw() const = 0;

    [[nodiscard]] TxResult deposit(Money amount) {
        if (TxResult r = checkCredit(amount); r != TxResult::Ok) return r;
        applyCredit(amount, Transaction::Type::Deposit);
        return TxResult::Ok;
    }

    [[nodiscard]] TxResult withdraw(Money amount) {
        if (TxResult r = checkDebit(amount); r != TxResult::Ok) return r;
        applyDebit(amount, Transaction::Type::Withdrawal);
        return TxResult::Ok;
    }

    [[nodiscard]] TxResult transferTo(BankAccount& other, Money amount) {
        if (&other == this) return TxResult::SameAccount;

        if (TxResult r = checkDebit(amount);        r != TxResult::Ok) return r;
        if (TxResult r = other.checkCredit(amount); r != TxResult::Ok) return r;

        applyDebit(amount, Transaction::Type::TransferOut);
        other.applyCredit(amount, Transaction::Type::TransferIn);
        return TxResult::Ok;
    }

private:

    static bool isValidAmount(Money amount) {
        return amount.isPositive() && amount <= Money::limit();
    }

    TxResult checkCredit(Money amount) const {
        if (!isValidAmount(amount))                  return TxResult::InvalidAmount;
        if (history_.isFull())                       return TxResult::HistoryFull;
        if (amount > Money::limit() - balance_)      return TxResult::LimitExceeded;
        return TxResult::Ok;
    }

    TxResult checkDebit(Money amount) const {
        if (!isValidAmount(amount))                  return TxResult::InvalidAmount;
        if (amount > availableToWithdraw())          return TxResult::InsufficientBalance;
        if (history_.isFull())                       return TxResult::HistoryFull;
        return TxResult::Ok;
    }

    void applyCredit(Money amount, Transaction::Type type) noexcept {
        balance_ += amount;
        history_.record({type, amount});
    }

    void applyDebit(Money amount, Transaction::Type type) noexcept {
        balance_ -= amount;
        history_.record({type, amount});
    }

    static Money validatedOpeningBalance(Money opening) {
        if (opening > Money::limit())
            throw std::invalid_argument("Opening balance exceeds the balance limit");
        return std::max(opening, Money());      
    }

    std::string owner_;
    Money balance_;
    TransactionHistory history_;  
};

class CheckingAccount : public BankAccount {
public:
    CheckingAccount(std::string owner, Money openingBalance, Money overdraftLimit = Money(),
                    std::size_t historyCapacity = kDefaultHistoryCapacity)
        : BankAccount(std::move(owner), openingBalance, historyCapacity),
          overdraftLimit_(std::max(overdraftLimit, Money())) {}

    std::string typeName() const override { return "Checking"; }

    Money availableToWithdraw() const override {
        return std::max(Money(), balance() + overdraftLimit_);
    }

private:
    Money overdraftLimit_;
};

class SavingsAccount : public BankAccount {
public:
    SavingsAccount(std::string owner, Money openingBalance, Money minimumBalance,
                   std::size_t historyCapacity = kDefaultHistoryCapacity)
        : BankAccount(std::move(owner), openingBalance, historyCapacity),
          minimumBalance_(std::max(minimumBalance, Money())) {}

    std::string typeName() const override { return "Savings"; }

    Money availableToWithdraw() const override {
        return std::max(Money(), balance() - minimumBalance_);
    }

private:
    Money minimumBalance_;
};

class Bank {
public:
    void addAccount(std::unique_ptr<BankAccount> account) {
        accounts_.push_back(std::move(account));
    }

    std::size_t accountCount() const { return accounts_.size(); }
    const BankAccount& account(std::size_t index) const { return *accounts_.at(index); }
    int successfulTransactions() const { return successfulTransactions_; }

    TxResult deposit(std::size_t index, Money amount) {
        return track(accounts_.at(index)->deposit(amount));
    }

    TxResult withdraw(std::size_t index, Money amount) {
        return track(accounts_.at(index)->withdraw(amount));
    }

    TxResult transfer(std::size_t from, std::size_t to, Money amount) {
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
        MenuChoice choice{};
        do {
            showMenu();
            const std::optional<int> input = readInt();
            if (inputClosed_) break;
            choice = static_cast<MenuChoice>(input.value_or(0));
            dispatch(choice);
        } while (choice != MenuChoice::Exit);
    }

private:
    enum class MenuChoice {
        Balances = 1, Deposit, Withdrawal, Transfer, History, VectorDemo, Exit
    };

    static std::string birr(Money value) { return value.toString() + " birr"; }

    static std::string tag(const BankAccount& acc) {
        return acc.owner() + " [" + acc.typeName() + "]";
    }


    std::optional<std::string> readLine() {
        std::string line;
        if (!std::getline(std::cin, line)) {
            inputClosed_ = true;
            return std::nullopt;
        }
        return line;
    }

    std::optional<int> readInt() {
        const auto line = readLine();
        if (!line) return std::nullopt;

        const std::string text = trim(*line);
        const char* begin = text.data();
        const char* end = begin + text.size();
        int value = 0;
        const auto [ptr, ec] = std::from_chars(begin, end, value);
        if (text.empty() || ec != std::errc() || ptr != end) return std::nullopt;
        return value;
    }

    std::optional<Money> promptAmount(const std::string& prompt) {
        std::cout << prompt;
        const auto line = readLine();
        if (!line) return std::nullopt;

        const auto amount = Money::parse(*line);
        if (!amount) std::cout << "Invalid amount\n";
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

        const auto number = readInt();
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
                     "6. Vector operations demo\n"
                     "7. Exit\n"
                     "Enter choice: ";
    }

    void dispatch(MenuChoice choice) {
        switch (choice) {
            case MenuChoice::Balances: showBalances(); break;
            case MenuChoice::Deposit:
                singleAccountOperation(
                    "Deposit into which account?", "Deposit amount: ",
                    "Successful deposit!",
                    [this](std::size_t i, Money a) { return bank_.deposit(i, a); });
                break;
            case MenuChoice::Withdrawal:
                singleAccountOperation(
                    "Withdraw from which account?", "Withdrawal amount: ",
                    "Successful withdrawal!",
                    [this](std::size_t i, Money a) { return bank_.withdraw(i, a); });
                break;
            case MenuChoice::Transfer: handleTransfer(); break;
            case MenuChoice::History: handleHistory(); break;
            case MenuChoice::VectorDemo: runVectorDemo(); break;
            case MenuChoice::Exit:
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
        const auto index = chooseAccount(accountPrompt);
        if (!index) return;
        const auto amount = promptAmount(amountPrompt);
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
        const auto from = chooseAccount("Transfer FROM which account?");
        if (!from) return;
        const auto to = chooseAccount("Transfer TO which account?");
        if (!to) return;
        const auto amount = promptAmount("Transfer amount: ");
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

    static std::string countLabel(std::size_t count) {
        return std::to_string(count) + (count == 1 ? " transaction" : " transactions");
    }

    static std::string describeFlow(std::size_t count, Money total,
                                    const std::optional<Money>& average) {
        std::string text = countLabel(count);
        if (average) text += ", total " + birr(total) + ", average " + birr(*average);
        return text;
    }

    void handleHistory() {
        const auto index = chooseAccount("Show history for which account?");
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
                      << (t.isMoneyIn() ? '+' : '-') << birr(t.amount()) << "\n";
        }

        std::cout << "\nTotals by transaction type:\n";
        for (auto it = stats->totalsByType.cbegin(); it != stats->totalsByType.cend(); ++it) {
            std::cout << "  " << it->first << ": "
                      << stats->countsByType.at(it->first) << " transaction(s), total "
                      << birr(it->second) << "\n";
        }

        std::cout << "\nMoney in  (deposits + transfers in):      "
                  << describeFlow(stats->countIn, stats->totalIn, stats->averageIn())
                  << "\nMoney out (withdrawals + transfers out):  "
                  << describeFlow(stats->countOut, stats->totalOut, stats->averageOut())
                  << "\nNet total (in - out): "              << birr(stats->net())
                  << "\nLargest single transaction: "        << birr(stats->largest)
                  << "\nSmallest single transaction: "       << birr(stats->smallest)
                  << "\nAverage over all " << countLabel(stats->count())
                  << " (in and out combined): " << birr(stats->averageAll())
                  << "\n";
    }

    // Const iterators print balances without copying the vector.
    static void printBalances(const std::vector<int>& balances) {
        std::size_t number = 1;
        for (auto it = balances.cbegin(); it != balances.cend(); ++it) {
            std::cout << "   Balance " << number++ << ": "
                      << birr(Money::fromBirr(*it)) << " birr" << std::endl;
        }
    }

    static void runVectorDemo() {
        std::cout << "Vector algorithms demo" << std::endl;

        std::vector<int> balances{5000, 7500, 10000, 12500, 20000};
        balances.pop_back();
        balances.push_back(15000);

        std::sort(balances.begin(), balances.end(),
                  [](int left, int right) { return left < right; });

        std::cout << "Balances sorted with std::sort: " << std::endl;
        printBalances(balances);

        const auto isAtLeastTenThousand = [](int balance) {
            return balance >= 10000;
        };
        const auto firstLarge = std::find_if(
            balances.cbegin(), balances.cend(), isAtLeastTenThousand);
        if (firstLarge != balances.cend()) {
            std::cout << "First balance at least 10000: "
                      << birr(Money::fromBirr(*firstLarge)) << " birr" << std::endl;
        }

        const auto largeCount = std::count_if(
            balances.cbegin(), balances.cend(), isAtLeastTenThousand);
        const auto largest = std::max_element(
            balances.cbegin(), balances.cend(),
            [](int left, int right) { return left < right; });
        const long long total = std::accumulate(
            balances.cbegin(), balances.cend(), 0LL,
            [](long long sum, int balance) { return sum + balance; });

        std::cout << "Balances of at least 10000: " << largeCount << std::endl;
        std::cout << "Largest balance: "
                  << birr(Money::fromBirr(*largest)) << std::endl;
        std::cout << "Total balance: "
                  << birr(Money::fromBirr(total)) << std::endl;
        std::cout << "Average balance: "
                  << static_cast<double>(total) / static_cast<double>(balances.size()) << " birr" << std::endl;
    }


    Bank bank_;
    bool inputClosed_ = false;
};

int main() {
    Bank bank;
    bank.addAccount(std::make_unique<CheckingAccount>(
        "zerubabel", Money::fromBirr(5000), Money::fromBirr(1000)));
    bank.addAccount(std::make_unique<SavingsAccount>(
        "liya", Money::fromBirr(3000), Money::fromBirr(500)));

    ConsoleUI ui(std::move(bank));
    ui.run();

    return 0;
}