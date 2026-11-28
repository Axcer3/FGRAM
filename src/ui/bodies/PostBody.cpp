#include "ui/bodies/PostBody.h"

#include "ui/Gfx.h"
#include "ui/bodies/CapsuleBody.h"
#include "ui/bodies/EventBody.h"
#include "ui/bodies/LostFoundBody.h"
#include "ui/bodies/NoticeBody.h"
#include "ui/bodies/PhotoBody.h"
#include "ui/bodies/PollBody.h"
#include "ui/bodies/TextBody.h"

void PostBody::drawCard(const Rect& area) { Gfx::fillRect(area, Theme::instance().surfaceAlt()); }

void PostBody::drawThumbnail(const Rect& c) const {
    Post* p = post();
    Theme& t = Theme::instance();
    if (!p) return Gfx::fillRect(c, t.surfaceAlt());
    auto images = p->images();
    if (!images.empty()) {
        Gfx::picture(images[0], c, p->filters());
        if (images.size() > 1) Gfx::icon(Icon::Image, Rect{c.right() - 24, c.y + 5, 18, 18}, Rgba{255, 255, 255, 255}, 1.8f);
        return;
    }
    Gfx::fillRect(c, Theme::avatarColor(p->authorId() + p->id()));
    Gfx::textIn(Rect{c.x + 6, c.y + 6, c.w - 12, 16}, p->kindName(), 12, Rgba{255, 255, 255, 220}, Align::Left, true);
    float y = c.y + 26;
    int lines = 0;
    for (const auto& line : Gfx::wrap(p->caption(), 13, c.w - 12)) {
        if (++lines > 4) break;
        Gfx::text(line, c.x + 6, y, 13, Rgba{255, 255, 255, 255});
        y += 16;
    }
}

std::unique_ptr<PostBody> PostBody::create(AppContext& ctx, const Post& post) {
    int id = post.id();
    switch (post.kind()) {
        case PostKind::Photo:
        case PostKind::Carousel: return std::make_unique<PhotoBody>(ctx, id);
        case PostKind::Text: return std::make_unique<TextBody>(ctx, id);
        case PostKind::Poll: return std::make_unique<PollBody>(ctx, id);
        case PostKind::Notice: return std::make_unique<NoticeBody>(ctx, id);
        case PostKind::Event: return std::make_unique<EventBody>(ctx, id);
        case PostKind::LostFound: return std::make_unique<LostFoundBody>(ctx, id);
        case PostKind::TimeCapsule: return std::make_unique<CapsuleBody>(ctx, id);
    }
    return std::make_unique<PhotoBody>(ctx, id);
}
