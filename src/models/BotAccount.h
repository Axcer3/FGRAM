#pragma once
#include "models/Account.h"
using namespace std;
// M6: the practice partner. A bot is an account like any other, with its own way of behaving:
// it answers every message (autoReply), so features that need a second user can be shown.
class BotAccount : public Account {
public:
    BotAccount() = default;
    BotAccount(const string& username, const string& displayName);

    string typeName() const override { return "Practice Partner"; }
    string subtitle() const override { return "Bot - practise a conversation"; }
    bool isBot() const override { return true; }
    string autoReply(const string& incoming) override;
    unique_ptr<Account> clone() const override { return make_unique<BotAccount>(*this); }
    int typeTag() const override;

private:
    int turn_ = 0;
};
