#pragma once
#include "ui/bodies/PhotoBody.h"

// Time-capsule post (X7): a photo body veiled by a lock until the unlock date; once open it
// appears with a short animation the first time it is shown.
class CapsuleBody : public PhotoBody {
public:
    using PhotoBody::PhotoBody;
    void draw(const Rect& area) const override;
    void drawThumbnail(const Rect& cell) const override;

private:
    static constexpr double kRevealSeconds = 1.4;
    mutable double opened_ = -1;   // when this card first showed the capsule open (drawing state only)
};
