#include "ui/screens/HomeScreen.h"

#include "services/FollowingOnlyOrder.h"
#include "services/MostLikedOrder.h"
#include "services/NewestFirstOrder.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/NoticeBanner.h"
#include "ui/widgets/StoryRow.h"
#include "ui/widgets/WidgetRef.h"

HomeScreen::HomeScreen(AppContext& ctx)
    : Screen(ctx), feed_(ctx), sort_({"Newest", "Most liked", "Following only"}, 0, [this](int i) {
          if (i == 1) order_ = std::make_unique<MostLikedOrder>();
          else if (i == 2) order_ = std::make_unique<FollowingOnlyOrder>();
          else order_ = std::make_unique<NewestFirstOrder>();
          markDirty();
      }),
      order_(std::make_unique<NewestFirstOrder>()) {}

std::vector<BarAction> HomeScreen::barActions() {
    int unread = ctx_.calm() ? 0 : ctx_.services.messages().unreadCount(ctx_.me());
    return {BarAction{Icon::Send, [this] { ScreenFactory::openChatList(ctx_); }, unread},
            BarAction{Icon::Board, [this] { ScreenFactory::openBoard(ctx_); }, 0}};
}

void HomeScreen::refresh() {
    Services& s = ctx_.services;
    int me = ctx_.me();
    feed_.reset();
    if (!ctx_.calm()) feed_.addHeader(std::make_unique<StoryRow>(ctx_));
    if (Post* notice = s.feed().pinnedNotice(me)) feed_.addHeader(std::make_unique<NoticeBanner>(ctx_, notice->id()));
    feed_.addHeader(std::make_unique<WidgetRef>(sort_));
    std::vector<int> ids;
    for (Post* p : s.feed().home(me, *order_)) ids.push_back(p->id());
    feed_.setPosts(ids, "Your feed is empty. Follow people, or share your first post with the + tab.");
}

void HomeScreen::update(InputState& in) {
    feed_.setBounds(area_);
    feed_.update(in);
}

void HomeScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    feed_.draw();
}
