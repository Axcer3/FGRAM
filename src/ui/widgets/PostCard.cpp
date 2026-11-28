#include "ui/widgets/PostCard.h"

#include "ui/Gfx.h"
#include "ui/PostActions.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/RichText.h"

namespace {
constexpr float kHeaderH = 58, kActionsH = 44, kCaptionSize = 15;
}

PostCard::PostCard(AppContext& ctx, int postId, Mode mode, std::function<void()> onCommentTap)
    : ctx_(ctx), postId_(postId), mode_(mode), onCommentTap_(std::move(onCommentTap)) {
    if (Post* p = post()) body_ = PostBody::create(ctx_, *p);
}

PostCard::Layout PostCard::layoutIn(const Rect& b) const {
    Layout L;
    Post* p = post();
    if (!p || !body_) return L;
    float pad = Style::kPad;
    float y = b.y;
    L.header = Rect{b.x, y, b.w, kHeaderH};
    y += kHeaderH;
    L.media = Rect{b.x, y, b.w, body_->height(b.w)};
    y += L.media.h;
    L.actions = Rect{b.x, y, b.w, kActionsH};
    y += kActionsH;
    if (!ctx_.calm()) {
        L.likes = Rect{b.x + pad, y, b.w - 2 * pad, 22};
        y += 24;
    }
    if (body_->showsCaption() && !p->caption().empty()) {
        float h = RichText::height(p->caption(), b.w - 2 * pad, kCaptionSize);
        L.caption = Rect{b.x + pad, y, b.w - 2 * pad, h};
        y += h + 6;
    }
    if (mode_ == Mode::Feed && ctx_.services.comments().countFor(postId_) > 0) {
        L.comments = Rect{b.x + pad, y, b.w - 2 * pad, 22};
        y += 26;
    }
    L.bottom = y + 14;
    return L;
}

float PostCard::preferredHeight(float width) const {
    if (!post()) return 0;
    return layoutIn(Rect{0, 0, width, 0}).bottom;
}

void PostCard::update(InputState& in) {
    Post* p = post();
    if (!p || !body_) return;
    Layout L = layoutIn(bounds_);
    Services& s = ctx_.services;

    if (in.clickIn(Rect{bounds_.right() - 52, bounds_.y + 8, 48, 42})) return PostActions::menu(ctx_, postId_);
    if (in.rightClickIn(Rect{bounds_.x, bounds_.y, bounds_.w, L.bottom})) return PostActions::menu(ctx_, postId_);   // I6
    if (in.clickIn(Rect{bounds_.x, bounds_.y, bounds_.w - 56, kHeaderH})) return ScreenFactory::openProfile(ctx_, p->authorId());

    // I1: a double-click on the picture likes it (never unlikes) and pops the heart.
    if (in.doubleClickIn(L.media)) {
        openAt_ = -1;
        if (!p->likedBy(ctx_.me())) s.posts().toggleLike(postId_, ctx_.me());
        popUntil_ = in.now + 0.6;
        return;
    }
    bool used = body_->update(in, L.media);
    if (!used && mode_ == Mode::Feed && in.clickIn(L.media)) openAt_ = in.now + 0.4;   // wait: is it a double-click?
    if (openAt_ > 0 && in.now >= openAt_) {
        openAt_ = -1;
        return ScreenFactory::openPost(ctx_, postId_);
    }

    const Rect& a = L.actions;
    in.requestTooltip(Rect{a.x + 8, a.y + 4, 40, 38}, p->likedBy(ctx_.me()) ? "Unlike" : "Like");
    in.requestTooltip(Rect{a.x + 52, a.y + 4, 40, 38}, "Comment");
    in.requestTooltip(Rect{a.x + 96, a.y + 4, 40, 38}, "Share in a message");
    in.requestTooltip(Rect{a.right() - 50, a.y + 4, 40, 38}, "Save");
    in.requestTooltip(Rect{bounds_.right() - 52, bounds_.y + 8, 48, 42}, "More options");
    if (in.clickIn(Rect{a.x + 8, a.y + 4, 40, 38})) {
        if (s.posts().toggleLike(postId_, ctx_.me())) popUntil_ = in.now + 0.35;   // the heart toggles and pops
        return;
    }
    if (in.clickIn(Rect{a.x + 52, a.y + 4, 40, 38})) {
        if (mode_ == Mode::Feed) ScreenFactory::openPost(ctx_, postId_);
        else if (onCommentTap_) onCommentTap_();
        return;
    }
    if (in.clickIn(Rect{a.x + 96, a.y + 4, 40, 38})) return PostActions::share(ctx_, postId_);
    if (in.clickIn(Rect{a.right() - 50, a.y + 4, 40, 38})) return PostActions::toggleSave(ctx_, postId_);

    if (L.caption.h > 0 && in.hover(L.caption)) {
        std::string link = RichText::linkAt(p->caption(), L.caption.x, L.caption.y, L.caption.w, kCaptionSize, in.mx, in.my);
        if (!link.empty() && in.clickIn(L.caption)) return ScreenFactory::openLink(ctx_, link);
    }
    if (L.comments.h > 0 && in.clickIn(L.comments)) ScreenFactory::openPost(ctx_, postId_);
}

void PostCard::draw() const {
    Post* p = post();
    if (!p || !body_) return;
    Theme& t = Theme::instance();
    Layout L = layoutIn(bounds_);
    Services& s = ctx_.services;
    float pad = Style::kPad;

    Gfx::fillRect(Rect{bounds_.x, bounds_.y, bounds_.w, L.bottom - 8}, t.surface());
    Gfx::line(bounds_.x, bounds_.y + L.bottom - 8, bounds_.right(), bounds_.y + L.bottom - 8, 1, t.border());

    // header
    Account* author = s.users().byId(p->authorId());
    std::string name = author ? author->displayName() : "[deleted]";
    Gfx::avatar(bounds_.x + pad + 18, bounds_.y + kHeaderH / 2, 18, author ? author->avatarSeed() : 0, name);
    float tx = bounds_.x + pad + 46;
    Gfx::textIn(Rect{tx, bounds_.y + 9, bounds_.w - 110, 22}, name, Style::kFont, t.text(), Align::Left, true);
    std::string sub;
    if (p->draft()) sub = "Draft";
    else if (!p->isPublished(Time::now())) sub = "Scheduled " + p->scheduledAt().format();
    else sub = p->createdAt().label();
    if (p->kind() != PostKind::Photo && p->kind() != PostKind::Text) sub = p->kindName() + "  -  " + sub;
    if (p->edited()) sub += "  -  edited";
    Gfx::textIn(Rect{tx, bounds_.y + 31, bounds_.w - 110, 18}, sub, Style::kFontSmall, t.subtext());
    if (p->pinned()) Gfx::icon(Icon::Pin, Rect{bounds_.right() - 82, bounds_.y + 19, 20, 20}, t.subtext(), 1.8f);
    if (author && author->isPrivate()) Gfx::icon(Icon::Lock, Rect{bounds_.right() - 106, bounds_.y + 19, 20, 20}, t.subtext(), 1.8f);
    Gfx::icon(Icon::Dots, Rect{bounds_.right() - 40, bounds_.y + 17, 24, 24}, t.text());

    body_->draw(L.media);
    double now = Gfx::time();
    bool popping = now < popUntil_;
    if (popping && popUntil_ - now > 0.3) {   // big heart over the picture after a double-click
        float k = static_cast<float>((popUntil_ - now - 0.3) / 0.3);
        float size = 90 + 30 * (1 - k);
        Gfx::icon(Icon::HeartFilled, Rect{L.media.cx() - size / 2, L.media.cy() - size / 2, size, size},
                  Rgba{255, 255, 255, static_cast<unsigned char>(230 * k + 25)}, 3.f);
    }

    // actions
    const Rect& a = L.actions;
    bool liked = p->likedBy(ctx_.me());
    float grow = popping ? 6.f : 0.f;
    Gfx::icon(liked ? Icon::HeartFilled : Icon::Heart, Rect{a.x + 12 - grow / 2, a.y + 8 - grow / 2, 30 + grow, 30 + grow},
              liked ? t.like() : t.text());
    Gfx::icon(Icon::Comment, Rect{a.x + 56, a.y + 8, 30, 30}, t.text());
    Gfx::icon(Icon::Send, Rect{a.x + 100, a.y + 8, 30, 30}, t.text());
    bool saved = ctx_.services.collections().isSaved(ctx_.me(), postId_);
    Gfx::icon(saved ? Icon::BookmarkFilled : Icon::Bookmark, Rect{a.right() - 46, a.y + 8, 30, 30}, t.text());

    if (L.likes.h > 0) {
        int n = p->likeCount();
        Gfx::text(std::to_string(n) + (n == 1 ? " like" : " likes"), L.likes.x, L.likes.y + 2, Style::kFont, t.text(), true);
    }
    if (L.caption.h > 0)
        RichText::draw(p->caption(), L.caption.x, L.caption.y, L.caption.w, kCaptionSize, t.text(), t.accent());
    if (L.comments.h > 0) {
        int n = s.comments().countFor(postId_);
        Gfx::text("View " + std::string(n == 1 ? "1 comment" : "all " + std::to_string(n) + " comments"), L.comments.x,
                  L.comments.y + 2, Style::kFont, t.subtext());
    }
}
