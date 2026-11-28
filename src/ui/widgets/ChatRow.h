#pragma once
#include <string>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// M1: one conversation in the chat list. It is drawn from the Chat object itself - its
// summary line, time and unread count - so the screen assembles nothing.
class ChatRow : public Widget {
public:
    ChatRow(AppContext& ctx, int otherId, bool request, std::string emptyText = "");

    float preferredHeight(float) const override { return 70; }
    void update(InputState& input) override;
    void draw() const override;

private:
    AppContext& ctx_;
    int otherId_;
    bool request_;
    std::string emptyText_;   // shown when there is no chat yet (the practice partner)
};
