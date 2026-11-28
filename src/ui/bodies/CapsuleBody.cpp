#include "ui/bodies/CapsuleBody.h"

#include "models/TimeCapsulePost.h"
#include "ui/Gfx.h"

void CapsuleBody::draw(const Rect& area) const {
    PhotoBody::draw(area);
    auto* cap = dynamic_cast<TimeCapsulePost*>(post());
    if (!cap) return;
    Time now = Time::now();
    if (cap->sealed(now)) {  // only the author gets this far; everybody else cannot see the post at all
        Gfx::fillRect(area, Rgba{0, 0, 0, 170});
        Gfx::icon(Icon::Lock, Rect{area.cx() - 26, area.cy() - 50, 52, 52}, Rgba{255, 255, 255, 255}, 3.f);
        Gfx::textIn(Rect{area.x, area.cy() + 12, area.w, 24}, "Sealed time capsule", 18, Rgba{255, 255, 255, 255}, Align::Center, true);
        Gfx::textIn(Rect{area.x, area.cy() + 38, area.w, 22}, "Opens " + cap->unlockAt().format(), 14, Rgba{230, 230, 235, 255}, Align::Center);
    } else {
        // X7: the first time an opened capsule is shown, the dark veil and the lock lift away.
        double now2 = Gfx::time();
        if (opened_ < 0) opened_ = now2;
        float k = static_cast<float>((now2 - opened_) / kRevealSeconds);
        if (k < 1.f) {
            float veil = area.h * (1.f - k);
            Gfx::fillRect(Rect{area.x, area.y, area.w, veil}, Rgba{0, 0, 0, static_cast<unsigned char>(170 * (1.f - k))});
            Gfx::icon(Icon::Lock, Rect{area.cx() - 26, area.y + veil - 70, 52, 52},
                      Rgba{255, 255, 255, static_cast<unsigned char>(255 * (1.f - k))}, 3.f);
        }
        Gfx::fillRound(Rect{area.x + 10, area.y + 10, 118, 24}, 12, Rgba{0, 0, 0, 150});
        Gfx::textIn(Rect{area.x + 10, area.y + 10, 118, 24}, "Time capsule", 13, Rgba{255, 255, 255, 255}, Align::Center);
    }
}

// A sealed capsule shows only a lock in the grid; once opened it is drawn like a photo.
void CapsuleBody::drawThumbnail(const Rect& c) const {
    Post* p = post();
    if (p && p->visibleTo(-1, Time::now())) return PhotoBody::drawThumbnail(c);
    Gfx::fillRect(c, Theme::avatarColor(postId_));
    Gfx::icon(Icon::Lock, Rect{c.cx() - 14, c.cy() - 20, 28, 28}, Rgba{255, 255, 255, 255}, 2.5f);
    Gfx::textIn(Rect{c.x, c.cy() + 10, c.w, 18}, "Capsule", 13, Rgba{255, 255, 255, 255}, Align::Center, true);
}
