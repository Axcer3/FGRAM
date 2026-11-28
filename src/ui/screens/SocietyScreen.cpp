#include "ui/screens/SocietyScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostCard.h"
#include "ui/widgets/ProfileHeader.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/UserRow.h"

#include <string>
#include <vector>

// Screen 12 (X5): the society's header and member count, Join/Leave and Members, the
// committee, the next event, and the member list. Every change is submitted to
// GroupManager, which checks it and stores it in groups.dat; this screen only shows Results.
SocietyScreen::SocietyScreen(AppContext& ctx, int societyId)
    : Screen(ctx), societyId_(societyId), joinLeaveButton_("Join society", [this] { toggleMembership(); }),
      membersButton_("Members", [this] { showMembers_ = !showMembers_; markDirty(); }, ButtonStyle::Secondary) {}

std::string SocietyScreen::title() const {
    Account* society = ctx_.services.users().byId(societyId_);
    return society ? society->displayName() : "Society";
}

void SocietyScreen::show(const Result& r) {
    if (!r.message().empty()) ctx_.nav.toast(r.message(), r ? ToastKind::Success : ToastKind::Error);
    ctx_.nav.refreshAll();
}

void SocietyScreen::toggleMembership() {
    GroupManager& g = ctx_.services.groups();
    show(g.isSocietyMember(societyId_, ctx_.me()) ? g.leaveSociety(societyId_, ctx_.me())
                                                  : g.joinSociety(societyId_, ctx_.me()));
}

void SocietyScreen::refresh() {
    list_.clear();
    Services& s = ctx_.services;
    Account* society = s.users().byId(societyId_);
    if (!society || !society->hasMembers()) {
        list_.add(std::make_unique<EmptyState>("Society not found."));
        return;
    }
    const SocietyMembers* members = s.groups().societyMembers(societyId_);
    int me = ctx_.me();
    member_ = members && members->isMember(me);

    list_.add(std::make_unique<Spacer>(Style::kFieldHeight + 14));   // room for Join / Members
    list_.add(std::make_unique<Label>(society->subtitle() + " - Society account - " +
                                          std::to_string(s.groups().memberCount(societyId_)) + " members",
                                      LabelStyle::Subtle));
    if (member_) list_.add(std::make_unique<Label>("Your role: " + members->roleName(me), LabelStyle::Subtle));
    if (!society->bio().empty()) list_.add(std::make_unique<Label>(society->bio(), LabelStyle::Body));

    // --- committee ---------------------------------------------------------------------
    list_.add(std::make_unique<Label>("COMMITTEE", LabelStyle::Heading));
    std::vector<int> committee = members ? members->committeeMemberIds() : std::vector<int>{};
    if (committee.empty()) list_.add(std::make_unique<Label>("No committee yet.", LabelStyle::Subtle));
    for (int id : committee) {
        auto row = std::make_unique<UserRow>(ctx_, id);
        row->setTag(members->roleName(id));
        list_.add(std::move(row));
    }

    // --- next event --------------------------------------------------------------------
    if (Post* next = s.feed().nextEvent(societyId_, me)) {
        list_.add(std::make_unique<Label>("Next event", LabelStyle::Heading));
        list_.add(std::make_unique<PostCard>(ctx_, next->id(), PostCard::Mode::Feed));
    }

    // --- members (the Members button opens and closes the list) -------------------------
    if (!showMembers_) return;
    list_.add(std::make_unique<Label>("Members (" + std::to_string(s.groups().memberCount(societyId_)) + ")", LabelStyle::Heading));
    if (!members || members->memberCount() == 0) {
        list_.add(std::make_unique<EmptyState>("No members yet. Be the first to join!"));
        return;
    }
    bool canManage = members->canManageMembers(me) || me == societyId_;
    for (int id : members->memberIds()) {
        if (!s.users().byId(id)) continue;
        std::vector<RowAction> actions;
        if (canManage && id != me && !members->isPresident(id)) {
            bool committeeMember = members->isCommittee(id);
            actions.push_back({committeeMember ? "Demote" : "Committee", ButtonStyle::Secondary, [this, id, committeeMember] {
                show(ctx_.services.groups().setCommittee(societyId_, ctx_.me(), id, !committeeMember));
            }});
            actions.push_back({"President", ButtonStyle::Primary, [this, id] {
                show(ctx_.services.groups().assignPresident(societyId_, ctx_.me(), id));
            }});
        }
        auto row = std::make_unique<UserRow>(ctx_, id, std::move(actions));
        row->setTag(members->roleName(id));
        list_.add(std::move(row));
    }
}

void SocietyScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
    joinLeaveButton_.setLabel(member_ ? "Leave society" : "Join society");
    joinLeaveButton_.setStyle(member_ ? ButtonStyle::Secondary : ButtonStyle::Primary);
    float w = (area_.w - 3 * Style::kPad) / 2;
    float y = area_.y + 8 - list_.scroll();
    joinLeaveButton_.setBounds(Rect{area_.x + Style::kPad, y, w, Style::kFieldHeight});
    membersButton_.setBounds(Rect{area_.x + 2 * Style::kPad + w, y, w, Style::kFieldHeight});
    bool societyItself = ctx_.me() == societyId_;
    if (!societyItself) joinLeaveButton_.update(in);
    membersButton_.update(in);
}

void SocietyScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
    Gfx::clip(area_);
    if (ctx_.me() != societyId_) joinLeaveButton_.draw();
    membersButton_.draw();
    Gfx::unclip();
}
