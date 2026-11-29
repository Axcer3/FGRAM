#pragma once
#include "models/Account.h"

using namespace std;
class FacultyAccount : public Account {
public:
    FacultyAccount() = default;
    FacultyAccount(const string& username, const string& displayName,
                   const string& department);

    string typeName() const override { return "Faculty"; }
    string subtitle() const override { return department_.empty() ? "Faculty" : department_; }
    bool canPostNotices() const override { return true; }
    bool canCreateEvents() const override { return true; }
    unique_ptr<Account> clone() const override { return make_unique<FacultyAccount>(*this); }
    int typeTag() const override;

    const string& department() const { return department_; }
    void setDepartment(const string& d) { department_ = d; }

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    string department_;
};
