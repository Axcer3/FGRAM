#pragma once
#include "ui/Screen.h"
#include "ui/widgets/Button.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/ImagePicker.h"
#include "ui/widgets/TextField.h"

// Screen 08, one conversation (M2-M5): bubbles of every kind of message, delivery status,
// reactions, the request banner, the input box and a photo picker for photo messages.
class ChatScreen : public Screen {
public:
    ChatScreen(AppContext& ctx, int otherId);

    std::string title() const override;
    std::vector<BarAction> barActions() override;
    void draw() const override;

protected:
    void refresh() override;
    void update(InputState& in) override;

private:
    void send();
    void sendPhoto();

    int otherId_;
    ListView list_;
    TextField input_;
    Button sendButton_;
    Button photoButton_;
    ImagePicker picker_;
    bool picking_ = false;
    std::size_t lastCount_ = 0;
};
