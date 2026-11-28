#pragma once
#include "ui/bodies/PostBody.h"

// Event post (X3, screen 05): title, venue and time, with Going / Maybe / Can't buttons and
// their counts.
class EventBody : public PostBody {
public:
    using PostBody::PostBody;

    float height(float width) const override;
    bool update(InputState& input, const Rect& area) override;
    void draw(const Rect& area) const override;
    bool showsCaption() const override { return false; }

private:
    Rect answerRect(const Rect& area, int i) const;   // 0 Going, 1 Maybe, 2 Can't
};
