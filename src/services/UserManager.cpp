#include "services/UserManager.h"

#include "core/PasswordHasher.h"
#include "core/RollNumber.h"
#include "core/Session.h"
#include "core/TextUtil.h"
#include "core/Theme.h"
#include "models/AdminAccount.h"
#include "models/BotAccount.h"
#include "models/FacultyAccount.h"
#include "models/SocietyAccount.h"
#include "models/StudentAccount.h"
#include "services/Services.h"

using namespace std;

Account *UserManager::byId(int id) const
{
    return s_.accounts().find(id);
}

Account *UserManager::byUsername(const string &username) const
{
    string u = TextUtil::lower(TextUtil::trim(username));
    for (const auto &a : s_.accounts().items())
    {
        if (a->username() == u)
        {
            return a.get();
        }
    }
    return nullptr;
}

Account *UserManager::current() const
{
    return byId(Session::instance().userId());
}

int UserManager::currentId() const
{
    return Session::instance().userId();
}

string UserManager::nameOf(int id) const
{
    Account *a = byId(id);
    return a ? a->displayName() : "[deleted]";
}

string UserManager::handleOf(int id) const
{
    Account *a = byId(id);
    return a ? "@" + a->username() : "@deleted";
}

void UserManager::save()
{
    s_.accounts().markChanged();
    s_.saveChanged();
}

Result UserManager::signUp(const string &type, const string &username, const string &displayName,
                           const string &password, const string &extra)
{
    string uname = TextUtil::lower(TextUtil::trim(username));
    string dname = TextUtil::trim(displayName);
    for (const string &problem : {Account::usernameProblem(uname), Account::displayNameProblem(dname),
                                  Account::passwordProblem(password)})
    {
        if (!problem.empty())
        {
            return Result::failure(problem);
        }
    }
    if (byUsername(uname))
    {
        return Result::failure("That username is already taken.");
    }

    unique_ptr<Account> acc;
    if (type == "Student")
    {
        RollNumber roll(extra);
        if (!roll.valid())
        {
            return Result::failure("Roll number must look like i26-1234.");
        }
        for (const auto &a : s_.accounts().items())
        {
            if (RollNumber(a->rollNumber()) == roll && roll.valid())
            {
                return Result::failure("That roll number is already registered.");
            }
        }
        acc = make_unique<StudentAccount>(uname, dname, roll);
    }
    else if (type == "Faculty")
    {
        acc = make_unique<FacultyAccount>(uname, dname, TextUtil::trim(extra));
    }
    else if (type == "Society")
    {
        acc = make_unique<SocietyAccount>(uname, dname, TextUtil::trim(extra));
    }
    else
    {
        return Result::failure("Choose an account type.");
    }
    acc->setPassword(password);
    Account *raw = s_.accounts().add(move(acc));
    ensureBot();
    save();
    s_.events().activity(raw->id(), "created a " + raw->typeName() + " account");
    return Result::success("Account created.");
}

Result UserManager::login(const string &username, const string &password)
{
    int id = s_.index().idOf(username);
    Account *a = id ? byId(id) : nullptr;
    if (!a || a->username() != TextUtil::lower(TextUtil::trim(username)))
    {
        a = byUsername(username);
    }
    if (!a || a->isBot() || !a->checkPassword(password))
    {
        return Result::failure("Wrong username or password.");
    }
    Session::instance().login(a->id());
    s_.settings().applyAccount(*a);
    s_.config().set("last.user", a->username());
    s_.config().save();
    s_.events().activity(a->id(), "logged in");
    return Result::success("Welcome back, " + a->displayName() + "!");
}

void UserManager::logout()
{
    if (Session::instance().loggedIn())
    {
        s_.events().activity(currentId(), "logged out");
    }
    Session::instance().logout();
}

Result UserManager::switchTo(int userId)
{
    Account *a = byId(userId);
    if (!a)
    {
        return Result::failure("That account no longer exists.");
    }
    const auto &known = Session::instance().remembered();
    bool found = false;
    for (int id : known)
    {
        if (id == userId)
        {
            found = true;
            break;
        }
    }
    if (!found)
    {
        return Result::failure("Log in to that account first.");
    }
    Session::instance().login(userId);
    s_.settings().applyAccount(*a);
    s_.events().activity(userId, "switched account");
    return Result::success("Switched to @" + a->username());
}

Result UserManager::changePassword(int userId, const string &oldPw, const string &newPw)
{
    Account *a = byId(userId);
    if (!a)
    {
        return Result::failure("Account not found.");
    }
    if (!a->checkPassword(oldPw))
    {
        return Result::failure("Current password is wrong.");
    }
    if (!a->setPassword(newPw))
    {
        return Result::failure("New password must be at least 6 characters.");
    }
    save();
    s_.events().activity(userId, "changed password");
    return Result::success("Password changed.");
}

Result UserManager::deleteAccount(int userId)
{
    Account *a = byId(userId);
    if (!a)
    {
        return Result::failure("Account not found.");
    }
    if (a->isBot())
    {
        return Result::failure("The practice partner cannot be deleted.");
    }
    string name = a->username();
    s_.history().commitAll();
    for (AccountDataOwner *owner : s_.accountDataOwners())
    {
        owner->removeAllFor(userId);
    }
    Session::instance().forget(userId);
    s_.accounts().remove(userId);
    s_.events().system("system", "deleted account @" + name);
    s_.saveAll();
    return Result::success("Account deleted.");
}

bool UserManager::visibleTo(int viewerId, int accountId) const
{
    Account *a = byId(accountId);
    if (!a)
    {
        return false;
    }
    return a->visibleTo(viewerId, s_.follows());
}

vector<Account *> UserManager::all() const
{
    vector<Account *> out;
    for (const auto &a : s_.accounts().items())
    {
        out.push_back(a.get());
    }
    return out;
}

Account *UserManager::ensureBot()
{
    for (const auto &a : s_.accounts().items())
    {
        if (a->isBot())
        {
            return a.get();
        }
    }
    auto bot = make_unique<BotAccount>("fast.buddy", "FAST Buddy");
    bot->setBio("Your practice partner: try interview answers, intros and small talk with me.");
    bot->setAvatarSeed(3);
    bot->setPassword(PasswordHasher::makeSalt() + PasswordHasher::makeSalt());
    return s_.accounts().add(move(bot));
}

Account *UserManager::ensureAdmin()
{
    for (const auto &a : s_.accounts().items())
    {
        if (a->isAdmin())
        {
            return a.get();
        }
    }
    if (byUsername("admin"))
    {
        return nullptr;
    }
    auto admin = make_unique<AdminAccount>("admin", "FAST Admin");
    admin->setBio("Campus moderator.");
    admin->setAvatarSeed(7);
    admin->setPassword("password1");
    Account *raw = s_.accounts().add(move(admin));
    save();
    return raw;
}