#include "ui/widgets/FeedView.h"

#include <algorithm>
#include <cmath>

#include "ui/Gfx.h"
#include "ui/Style.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/PostCard.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/WidgetRef.h"

void FeedView::reset() {
    headers_.clear();
    ids_.clear();
    list_.clear();
}

void FeedView::addHeader(std::unique_ptr<Widget> w, float margin) { headers_.emplace_back(std::move(w), margin); }

void FeedView::setPosts(std::vector<int> postIds, std::string emptyText) {
    ids_ = std::move(postIds);
    emptyText_ = std::move(emptyText);
    shown_ = std::max(shown_, kPage);
    rebuild();
}

void FeedView::rebuild() {
    list_.clear();   // the scroll position is kept, so loading more does not jump
    for (auto& h : headers_) list_.add(std::make_unique<WidgetRef>(*h.first), h.second);
    if (ids_.empty()) {
        list_.add(std::make_unique<EmptyState>(emptyText_, Icon::Image));
        return;
    }
    std::size_t n = std::min(shown_, ids_.size());
    for (std::size_t i = 0; i < n; ++i) list_.add(std::make_unique<PostCard>(ctx_, ids_[i], PostCard::Mode::Feed));
    if (n < ids_.size())
        list_.add(std::make_unique<Label>("Loading more...", LabelStyle::Subtle, Align::Center));
    else
        list_.add(std::make_unique<Label>(ctx_.calm() ? "That's enough for now. Take a break." : "You're all caught up.",
                                          LabelStyle::Subtle, Align::Center));
    list_.add(std::make_unique<Spacer>(16));
}

void FeedView::update(InputState& in) {
    list_.setBounds(bounds_);
    list_.update(in);
    // Load more: ten more posts when the bottom comes into view.
    if (shown_ < ids_.size() && list_.scroll() + bounds_.h >= list_.contentHeight() - 160) {
        shown_ += kPage;
        rebuild();
    }
    // Calm mode: one gentle reminder after a long scroll.
    scrolled_ += std::fabs(list_.scroll() - lastScroll_);
    lastScroll_ = list_.scroll();
    if (ctx_.calm() && !reminded_ && scrolled_ > kCalmScroll) {
        reminded_ = true;
        ctx_.nav.toast("You've been scrolling for a while. Time for a short break?", ToastKind::Info);
    }
}

void FeedView::draw() const { list_.draw(); }
