#include "ui/screens/ChatListScreen.h"

#include "ui/ScreenFactory.h"
#include "ui/widgets/ChatRow.h"
#include "ui/widgets/EmptyState.h"
#include "ui/widgets/WidgetRef.h"

ChatListScreen::ChatListScreen(AppContext& ctx)
    : Screen(ctx), tabs_({"Chats", "Requests"}, 0, [this](int i) {
          tab_ = i;
          markDirty();
      }) {}

std::vector<BarAction> ChatListScreen::barActions() {
    return {BarAction{Icon::Plus, [this] {
        ScreenFactory::pickPerson(ctx_, "New message", [this](int id) { ScreenFactory::openChat(ctx_, id); });
    }, 0}};
}

void ChatListScreen::refresh() {
    list_.clear();
    MessageManager& mm = ctx_.services.messages();
    int me = ctx_.me();
    int requests = mm.requestCount(me);
    tabs_.setItems({"Chats", requests > 0 ? "Requests (" + std::to_string(requests) + ")" : "Requests"});
    list_.add(std::make_unique<WidgetRef>(tabs_));

    std::vector<Chat*> chats = mm.chats(me, tab_ == 1);
    Account* bot = ctx_.services.users().ensureBot();
    bool botListed = false;
    for (Chat* c : chats) botListed = botListed || c->includes(bot->id());
    if (tab_ == 0 && !botListed)
        list_.add(std::make_unique<ChatRow>(ctx_, bot->id(), false, "Practise interviews and introductions with me"));
    for (Chat* c : chats) list_.add(std::make_unique<ChatRow>(ctx_, c->other(me), tab_ == 1));
    if (chats.empty() && !(tab_ == 0))
        list_.add(std::make_unique<EmptyState>("No message requests.", Icon::Chat));
    else if (chats.empty() && botListed == false && tab_ == 0)
        list_.add(std::make_unique<EmptyState>("Start a conversation with the + button.", Icon::Chat));
}

void ChatListScreen::update(InputState& in) {
    list_.setBounds(area_);
    list_.update(in);
}

void ChatListScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
