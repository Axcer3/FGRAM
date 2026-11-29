#include "models/MemberRole.h"
using namespace std;
RoleType MemberRole::type() const { return RoleType::Member; }

string MemberRole::name() const { return "Member"; }
