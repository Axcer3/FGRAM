#pragma once
#include <memory>
#include <string>

#include "models/Account.h"


class SocietyAccount : public Account {
public:
    SocietyAccount() = default;
    SocietyAccount(const std::string& username, const std::string& displayName, const std::string& category);

    std::string typeName() const override { return "Society"; }
    std::string subtitle() const override;
    bool canPostNotices() const override { return true; }
    bool canCreateEvents() const override { return true; }
    bool hasMembers() const override { return true; }
    std::string searchSection() const override { return "Societies"; }
    std::unique_ptr<Account> clone() const override { return std::make_unique<SocietyAccount>(*this); }
    int typeTag() const override;

    const std::string& category() const { return category_; }
    void setCategory(const std::string& c) { category_ = c; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string category_;
};
