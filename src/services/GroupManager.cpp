#include "services/GroupManager.h"

#include "core/TextUtil.h"
#include "services/Services.h"

using namespace std;

void GroupManager::save()
{
    s_.groupRepo().markChanged();
    s_.saveChanged();
}

StudyGroup *GroupManager::find(int id) const
{
    Group *g = s_.groupRepo().find(id);
    return g ? g->asStudyGroup() : nullptr;
}

Result GroupManager::create(const string &name, const string &course, int ownerId)
{
    string n = TextUtil::trim(name);
    if (n.empty() || n.size() > 30)
    {
        return Result::failure("Group name: 1-30 characters.");
    }
    for (StudyGroup *g : all())
    {
        if (TextUtil::lower(g->name()) == TextUtil::lower(n))
        {
            return Result::failure("A group with that name exists.");
        }
    }
    s_.groupRepo().add(make_unique<StudyGroup>(n, TextUtil::trim(course), ownerId));
    s_.events().activity(ownerId, "created study group " + n);
    save();
    return Result::success("Group created.");
}

Result GroupManager::join(int groupId, int userId)
{
    StudyGroup *g = find(groupId);
    if (!g)
    {
        return Result::failure("Group not found.");
    }
    if (!g->addMember(userId))
    {
        return Result::failure("You are already a member.");
    }
    s_.events().activity(userId, "joined group " + g->name());
    save();
    return Result::success("Joined " + g->name());
}

Result GroupManager::leave(int groupId, int userId)
{
    StudyGroup *g = find(groupId);
    if (!g)
    {
        return Result::failure("Group not found.");
    }
    if (g->permissionsOf(userId).canCloseGroup() && g->isMember(userId))
    {
        s_.groupRepo().remove(groupId);
        save();
        return Result::success("Group closed.");
    }
    if (!g->removeMember(userId))
    {
        return Result::failure("You are not a member.");
    }
    save();
    return Result::success("Left the group.");
}

Result GroupManager::post(int groupId, int userId, const string &text)
{
    StudyGroup *g = find(groupId);
    if (!g || !g->isMember(userId))
    {
        return Result::failure("Join the group to post.");
    }
    if (!g->permissionsOf(userId).canPost())
    {
        return Result::failure("Your role cannot post here.");
    }
    string t = TextUtil::trim(text);
    if (t.empty())
    {
        return Result::failure("Write something first.");
    }
    g->postToBoard(s_.users().nameOf(userId), TextUtil::truncate(t, 200));
    save();
    return Result::success();
}

Result GroupManager::setModerator(int groupId, int actorId, int targetId, bool on)
{
    StudyGroup *g = find(groupId);
    if (!g || !g->isMember(actorId))
    {
        return Result::failure("Group not found.");
    }
    if (!g->permissionsOf(actorId).canPromote())
    {
        return Result::failure("Only the owner can change moderators.");
    }
    if (!g->setModerator(targetId, on))
    {
        return Result::failure(on ? "That person cannot be made a moderator." : "That person is not a moderator.");
    }
    s_.events().publish(Event::groupRole(actorId, groupId,
                                         string(on ? "made " : "removed moderator ") + s_.users().handleOf(targetId) +
                                             (on ? " a moderator of " : " in ") + g->name()));
    save();
    return Result::success(on ? "Now a moderator." : "No longer a moderator.");
}

Result GroupManager::removeMember(int groupId, int actorId, int targetId)
{
    StudyGroup *g = find(groupId);
    if (!g || !g->isMember(actorId))
    {
        return Result::failure("Group not found.");
    }
    if (!g->isMember(targetId))
    {
        return Result::failure("That person is not in the group.");
    }
    if (actorId == targetId)
    {
        return Result::failure("Use Leave to leave the group.");
    }
    if (!g->permissionsOf(actorId).canRemove(g->roleOf(targetId)))
    {
        return Result::failure("Your role cannot remove that person.");
    }
    g->removeMember(targetId);
    s_.events().publish(Event::groupRole(actorId, groupId,
                                         "removed " + s_.users().handleOf(targetId) + " from " + g->name()));
    save();
    return Result::success("Removed from the group.");
}

Result GroupManager::deleteMessage(int groupId, int actorId, size_t index)
{
    StudyGroup *g = find(groupId);
    if (!g || !g->isMember(actorId))
    {
        return Result::failure("Group not found.");
    }
    if (!g->permissionsOf(actorId).canDeleteMessages())
    {
        return Result::failure("Only the owner or a moderator can delete messages.");
    }
    if (!g->deleteBoardMessage(index))
    {
        return Result::failure("Message not found.");
    }
    s_.events().publish(Event::groupRole(actorId, groupId,
                                         "deleted a board message in " + g->name()));
    save();
    return Result::success("Message deleted.");
}

vector<StudyGroup *> GroupManager::all() const
{
    vector<StudyGroup *> out;
    for (const auto &g : s_.groupRepo().items())
    {
        if (StudyGroup *sg = g->asStudyGroup())
        {
            out.push_back(sg);
        }
    }
    // bubble sort by name
    for (size_t i = 0; i < out.size(); ++i)
    {
        for (size_t j = i + 1; j < out.size(); ++j)
        {
            if (out[j]->name() < out[i]->name())
            {
                swap(out[i], out[j]);
            }
        }
    }
    return out;
}

vector<StudyGroup *> GroupManager::forUser(int userId) const
{
    vector<StudyGroup *> out;
    for (StudyGroup *g : all())
    {
        if (g->isMember(userId))
        {
            out.push_back(g);
        }
    }
    return out;
}

// --- societies ---------------------------------------------------------------------

const SocietyMembers *GroupManager::societyMembers(int societyId) const
{
    for (const auto &g : s_.groupRepo().items())
    {
        if (SocietyMembers *m = g->asSocietyMembers())
        {
            if (m->societyId() == societyId)
            {
                return m;
            }
        }
    }
    return nullptr;
}

SocietyMembers &GroupManager::membersOf(int societyId)
{
    if (const SocietyMembers *m = societyMembers(societyId))
    {
        return const_cast<SocietyMembers &>(*m);
    }
    Group *g = s_.groupRepo().add(make_unique<SocietyMembers>(societyId));
    return *g->asSocietyMembers();
}

int GroupManager::memberCount(int societyId) const
{
    const SocietyMembers *m = societyMembers(societyId);
    return m ? m->memberCount() : 0;
}

bool GroupManager::isSocietyMember(int societyId, int userId) const
{
    const SocietyMembers *m = societyMembers(societyId);
    return m && m->isMember(userId);
}

Result GroupManager::joinSociety(int societyId, int userId)
{
    Account *society = s_.users().byId(societyId);
    if (!society || !society->hasMembers())
    {
        return Result::failure("Society not found.");
    }
    if (userId == societyId)
    {
        return Result::failure("A society cannot join itself.");
    }
    SocietyMembers &m = membersOf(societyId);
    if (!m.join(userId))
    {
        return Result::failure("You are already a member.");
    }
    if (m.presidentId() < 0)
    {
        m.assignPresident(userId);
    }
    s_.events().activity(userId, "joined society " + s_.users().handleOf(societyId), societyId);
    save();
    return Result::success("Joined " + society->displayName());
}

Result GroupManager::leaveSociety(int societyId, int userId)
{
    SocietyMembers &m = membersOf(societyId);
    if (!m.isMember(userId))
    {
        return Result::failure("You are not a member.");
    }
    if (m.isPresident(userId))
    {
        if (m.memberCount() > 1)
        {
            return Result::failure("Hand the presidency on before leaving.");
        }
        m.setRole(userId, SocietyRole::Member);
    }
    m.leave(userId);
    s_.events().activity(userId, "left society " + s_.users().handleOf(societyId), societyId);
    save();
    return Result::success("Left the society.");
}

Result GroupManager::setCommittee(int societyId, int actorId, int targetId, bool on)
{
    SocietyMembers &m = membersOf(societyId);
    if (!m.canManageMembers(actorId) && actorId != societyId)
    {
        return Result::failure("Only the president can manage the committee.");
    }
    if (!m.isMember(targetId))
    {
        return Result::failure("That person is not a member.");
    }
    if (m.isPresident(targetId))
    {
        return Result::failure("The president's role is changed by choosing a new president.");
    }
    bool ok = on ? m.setRole(targetId, SocietyRole::Committee) : m.removeRole(targetId);
    if (!ok)
    {
        return Result::failure("Could not change the role.");
    }
    s_.events().activity(actorId,
                         string(on ? "added " : "removed ") + s_.users().handleOf(targetId) +
                             (on ? " to the committee of " : " from the committee of ") + s_.users().handleOf(societyId),
                         societyId);
    save();
    return Result::success(on ? "Committee role assigned." : "Member role restored.");
}

Result GroupManager::assignPresident(int societyId, int actorId, int targetId)
{
    SocietyMembers &m = membersOf(societyId);
    if (!m.canManageMembers(actorId) && actorId != societyId)
    {
        return Result::failure("Only the president can choose a new president.");
    }
    if (!m.isMember(targetId))
    {
        return Result::failure("That person is not a member.");
    }
    if (m.isPresident(targetId))
    {
        return Result::failure("Already the president.");
    }
    if (!m.assignPresident(targetId))
    {
        return Result::failure("Could not assign the president.");
    }
    s_.events().activity(actorId,
                         "made " + s_.users().handleOf(targetId) + " president of " + s_.users().handleOf(societyId),
                         societyId);
    save();
    return Result::success("President assigned.");
}

vector<int> GroupManager::societiesOf(int userId) const
{
    vector<int> out;
    for (const auto &g : s_.groupRepo().items())
    {
        if (SocietyMembers *m = g->asSocietyMembers())
        {
            if (m->isMember(userId))
            {
                out.push_back(m->societyId());
            }
        }
    }
    return out;
}

void GroupManager::removeAllFor(int userId)
{
    s_.groupRepo().removeIf([&](const Group &g)
                            { return g.ownerId() == userId; });
    for (const auto &g : s_.groupRepo().items())
    {
        if (StudyGroup *sg = g->asStudyGroup())
        {
            sg->removeMember(userId);
        }
        if (SocietyMembers *m = g->asSocietyMembers())
        {
            m->setRole(userId, SocietyRole::Member);
            m->leave(userId);
        }
    }
    save();
}