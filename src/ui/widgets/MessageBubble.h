#pragma once
#include <string>

#include "ui/AppContext.h"
#include "ui/widgets/Widget.h"

// One chat message: a bubble on the sender's side whose content the message lays out itself
// on a BubbleCanvas, the delivery state under the latest message you sent (the state decides
// what is drawn), a reaction chip, and a menu (react, unsend) on tap.
class MessageBubble : public Widget {
public:
    MessageBubble(AppContext& ctx, int messageId, bool showStatus);

    float preferredHeight(float width) const override;
    void update(InputState& input) override;
    void draw() const override;

private:
    Rect bubbleRect(const Rect& b, const Message& m) const;
    Message* message() const;

    AppContext& ctx_;
    int id_;
    bool showStatus_;
};
