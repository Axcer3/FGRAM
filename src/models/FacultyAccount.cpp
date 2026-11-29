#include "models/FacultyAccount.h"

#include "core/TypeTag.h"

using namespace std;
FacultyAccount::FacultyAccount(const string& username, const string& displayName,
                               const string& department)
    : Account(username, displayName), department_(department) {}

int FacultyAccount::typeTag() const { return TypeTag::FacultyAccount; }

void FacultyAccount::writeExtra(BinaryWriter& out) const { out.writeString(department_); }

void FacultyAccount::readExtra(BinaryReader& in) { department_ = in.readString(); }
