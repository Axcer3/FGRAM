#pragma once
#include "models/Account.h"

// M6: the practice partner. A bot is an account like any other, with its own way of behaving:
// it answers every message (autoReply), so features that need a second user can be shown.
class BotAccount : public Account {
public:
    BotAccount() = default;
    BotAccount(const std::string& username, const std::string& displayName);

    std::string typeName() const override { return "Practice Partner"; }
    std::string subtitle() const override { return "Bot - practise a conversation"; }
    bool isBot() const override { return true; }
    std::string autoReply(const std::string& incoming) override;
    std::unique_ptr<Account> clone() const override { return std::make_unique<BotAccount>(*this); }
    int typeTag() const override;

private:
    int turn_ = 0;
};
