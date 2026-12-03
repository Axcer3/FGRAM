#include "services/FollowManager.h"

#include "services/Services.h"

using namespace std;

Follow *FollowManager::find(int from, int to, Relation r) const
{
    for (const auto &f : s_.followRepo().items())
    {
        if (f->matches(from, to, r))
        {
            return f.get();
        }
    }
    return nullptr;
}

bool FollowManager::has(int from, int to, Relation r) const
{
    return find(from, to, r) != nullptr;
}

Follow *FollowManager::pendingRequest(int from, int to) const
{
    for (const auto &f : s_.followRepo().items())
    {
        if (f->matches(from, to, Relation::Requested) && f->isPending())
        {
            return f.get();
        }
    }
    return nullptr;
}

bool FollowManager::hasRequested(int from, int to) const
{
    return pendingRequest(from, to) != nullptr;
}

void FollowManager::add(int from, int to, Relation r)
{
    if (!has(from, to, r))
    {
        s_.followRepo().add(make_unique<Follow>(from, to, r));
    }
}

void FollowManager::erase(int from, int to, Relation r)
{
    s_.followRepo().removeIf([&](const Follow &f)
                             { return f.matches(from, to, r); });
}

void FollowManager::save()
{
    s_.followRepo().markChanged();
    s_.saveChanged();
}

Result FollowManager::follow(int from, int to)
{
    Account *target = s_.users().byId(to);
    if (!target || !s_.users().byId(from))
    {
        return Result::failure("Account not found.");
    }
    if (from == to)
    {
        return Result::failure("You cannot follow yourself.");
    }
    if (blockedEither(from, to))
    {
        return Result::failure("You cannot follow this account.");
    }
    if (isFollowing(from, to) || hasRequested(from, to))
    {
        return Result::failure("Already following.");
    }

    bool request = target->isPrivate();
    if (request)
    {
        erase(from, to, Relation::Requested);
        s_.followRepo().add(make_unique<Follow>(from, to, Relation::Requested));
    }
    else
    {
        add(from, to, Relation::Following);
    }

    save();
    s_.events().publish(Event::interaction(EventType::Followed, from, to, 0,
                                           (request ? "requested to follow @" : "followed @") + target->username(), request));
    return Result::success(request ? "Follow request sent." : "Following @" + target->username());
}

Result FollowManager::unfollow(int from, int to)
{
    bool had = has(from, to, Relation::Following) || hasRequested(from, to);
    if (!had)
    {
        return Result::failure("You are not following this account.");
    }
    erase(from, to, Relation::Following);
    erase(from, to, Relation::Requested);
    s_.notifications().removeRequestFrom(to, from);
    s_.events().activity(from, "unfollowed " + s_.users().handleOf(to));
    save();
    return Result::success("Unfollowed.");
}

Result FollowManager::accept(int target, int requester)
{
    Follow *request = pendingRequest(requester, target);
    if (!request || !request->accept())
    {
        return Result::failure("No pending request.");
    }
    add(requester, target, Relation::Following);
    s_.notifications().removeRequestFrom(target, requester);
    save();
    s_.events().publish(Event::interaction(EventType::FollowAccepted, target, requester, 0,
                                           "accepted follow request from " + s_.users().handleOf(requester)));
    return Result::success("Request accepted.");
}

Result FollowManager::decline(int target, int requester)
{
    Follow *request = pendingRequest(requester, target);
    if (!request || !request->decline())
    {
        return Result::failure("No pending request.");
    }
    s_.notifications().removeRequestFrom(target, requester);
    s_.events().activity(target, "declined follow request from " + s_.users().handleOf(requester));
    save();
    return Result::success("Request declined.");
}

Result FollowManager::block(int from, int to)
{
    if (from == to)
    {
        return Result::failure("You cannot block yourself.");
    }
    if (!s_.users().byId(to))
    {
        return Result::failure("Account not found.");
    }
    for (Relation r : {Relation::Following, Relation::Requested, Relation::Muted, Relation::Restricted})
    {
        erase(from, to, r);
        erase(to, from, r);
    }
    add(from, to, Relation::Blocked);
    s_.notifications().removeBetween(from, to);
    s_.events().activity(from, "blocked " + s_.users().handleOf(to));
    save();
    return Result::success("Blocked " + s_.users().handleOf(to));
}

Result FollowManager::unblock(int from, int to)
{
    if (!isBlocked(from, to))
    {
        return Result::failure("Not blocked.");
    }
    erase(from, to, Relation::Blocked);
    s_.events().activity(from, "unblocked " + s_.users().handleOf(to));
    save();
    return Result::success("Unblocked.");
}

Result FollowManager::setMuted(int from, int to, bool on)
{
    if (from == to)
    {
        return Result::failure("You cannot mute yourself.");
    }
    if (on)
    {
        add(from, to, Relation::Muted);
    }
    else
    {
        erase(from, to, Relation::Muted);
    }
    save();
    return Result::success(on ? "Muted - their posts are hidden from your feed." : "Unmuted.");
}

Result FollowManager::setRestricted(int from, int to, bool on)
{
    if (from == to)
    {
        return Result::failure("You cannot restrict yourself.");
    }
    if (on)
    {
        add(from, to, Relation::Restricted);
    }
    else
    {
        erase(from, to, Relation::Restricted);
    }
    save();
    return Result::success(on ? "Restricted - their comments and messages are limited." : "Restriction removed.");
}

void FollowManager::allowChat(int from, int to)
{
    if (!chatAllowed(from, to))
    {
        add(from, to, Relation::ChatAllowed);
        save();
    }
}

vector<int> FollowManager::collect(int id, Relation r, bool incoming) const
{
    vector<int> out;
    for (const auto &f : s_.followRepo().items())
    {
        if (f->relation() != r)
        {
            continue;
        }
        if (incoming && f->toId() == id)
        {
            out.push_back(f->fromId());
        }
        if (!incoming && f->fromId() == id)
        {
            out.push_back(f->toId());
        }
    }
    return out;
}

vector<int> FollowManager::followers(int id) const
{
    return collect(id, Relation::Following, true);
}

vector<int> FollowManager::following(int id) const
{
    return collect(id, Relation::Following, false);
}

vector<int> FollowManager::requestsFor(int id) const
{
    vector<int> out;
    for (const auto &f : s_.followRepo().items())
    {
        if (f->toId() == id && f->isPending())
        {
            out.push_back(f->fromId());
        }
    }
    return out;
}

vector<int> FollowManager::blockedBy(int id) const
{
    return collect(id, Relation::Blocked, false);
}

void FollowManager::removeAllFor(int userId)
{
    s_.followRepo().removeIf([&](const Follow &f)
                             { return f.fromId() == userId || f.toId() == userId; });
    save();
}