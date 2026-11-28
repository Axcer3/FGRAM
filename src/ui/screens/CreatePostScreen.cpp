#include "ui/screens/CreatePostScreen.h"

#include <algorithm>
#include <filesystem>

#include "core/TextUtil.h"
#include "ui/ImageCache.h"
#include "ui/ScreenFactory.h"
#include "ui/Style.h"
#include "ui/widgets/Label.h"
#include "ui/widgets/Spacer.h"
#include "ui/widgets/Toggle.h"
#include "ui/widgets/WidgetRef.h"

#include "models/CarouselPost.h"   // only for the limits shown in the form
#include "models/TextPost.h"
#include "services/PostFactory.h"

namespace {
const long long kEventHours[] = {1, 6, 24, 72, 168};
const long long kCapsuleSeconds[] = {60, 86400, 7 * 86400, 30 * 86400, 365 * 86400};
}  // namespace

CreatePostScreen::CreatePostScreen(AppContext& ctx)
    : Screen(ctx),
      kindChips_({"Photo"}, 0, [this](int i) { selectKind(kinds_[static_cast<std::size_t>(i)]); }),
      cropChips_({"Original", "Square", "Portrait", "Wide"}, 1, [](int) {}),   // P1, C3: square by default
      cropPos_({"Left", "Centre", "Right"}, 1, [](int) {}),
      filterChips_(ImageCache::filterNames(), 0, [this](int i) { filterEditor_.setStack(FilterStack::fromPreset(i)); }),
      whenChips_({"Post now", "Save draft", "In 1 hour", "Tomorrow"}, 0, [](int) {}),
      eventWhen_({"In 1 hour", "Tonight", "Tomorrow", "In 3 days", "Next week"}, 2, [](int) {}),
      capsuleWhen_({"1 minute (demo)", "Tomorrow", "1 week", "1 month", "1 year"}, 1, [](int) {}),
      lostFound_({"I lost something", "I found something"}, 0, [](int) {}),
      caption_("Write a caption... use #tags and @mentions"),
      venue_("Venue"),
      audience_("Audience (e.g. BS-CS 2023, or leave empty for everyone)"),
      item_("Item (e.g. black umbrella)"),
      location_("Where (e.g. library, 2nd floor)"),
      filterEditor_([this] { filterChips_.select(-1); }),   // editing by hand leaves no preset selected
      picker_(ctx, 1, [this] { markDirty(); }),
      textBackground_("Change background colour", [this] { ++textSeed_; }, ButtonStyle::Secondary),
      publish_("Share", [this] { submit(); }) {
    caption_.setMultiline(6).setMaxLength(2000);
    venue_.setMaxLength(60);
    audience_.setMaxLength(60);
    item_.setMaxLength(40);
    location_.setMaxLength(60);
    options_.reserve(4);
    for (int i = 1; i <= 4; ++i) {
        options_.emplace_back(i <= 2 ? "Option " + std::to_string(i) : "Option " + std::to_string(i) + " (optional)");
        options_.back().setMaxLength(40);
    }
}

void CreatePostScreen::onEnter() {
    Screen::onEnter();
    if (!ctx_.newPostKind.empty()) {
        selectKind(ctx_.newPostKind);
        ctx_.newPostKind.clear();
    }
}

void CreatePostScreen::selectKind(const std::string& kind) {
    kind_ = kind;
    picker_.setMax(kind == "Carousel" ? CarouselPost::kMaxImages : 1);
    caption_.setMaxLength(kind == "Text" ? TextPost::kMaxLength : 2000);   // the 0/200 counter of screen 04
    markDirty();
}

bool CreatePostScreen::usesSchedule() const { return kind_ != "Story"; }

void CreatePostScreen::refresh() {
    list_.clear();
    Account* me = ctx_.meAccount();
    // The kinds come from PostFactory; the account answers whether it may post notices and events.
    kinds_.clear();
    for (const std::string& k : PostFactory::kinds()) {
        if (k == "Notice" && !(me && me->canPostNotices())) continue;
        if (k == "Event" && !(me && me->canCreateEvents())) continue;
        kinds_.push_back(k);
    }
    kinds_.push_back("Story");
    auto it = std::find(kinds_.begin(), kinds_.end(), kind_);
    if (it == kinds_.end()) {
        kind_ = "Photo";
        it = kinds_.begin();
    }
    kindChips_.setItems(kinds_);
    kindChips_.select(static_cast<int>(it - kinds_.begin()));

    list_.setGap(8);
    list_.add(std::make_unique<WidgetRef>(kindChips_));

    bool pictures = kind_ == "Photo" || kind_ == "Carousel" || kind_ == "Story" || kind_ == "Capsule";
    if (pictures) list_.add(std::make_unique<WidgetRef>(picker_));

    if (kind_ == "Photo") {
        list_.add(std::make_unique<Label>("Crop (your own files)", LabelStyle::Heading));
        list_.add(std::make_unique<WidgetRef>(cropChips_));
        list_.add(std::make_unique<WidgetRef>(cropPos_));
    }
    if (kind_ == "Photo" || kind_ == "Carousel") {
        list_.add(std::make_unique<Label>("Filters - presets", LabelStyle::Heading));
        list_.add(std::make_unique<WidgetRef>(filterChips_));
        list_.add(std::make_unique<Label>("Mix your own: tick filters to stack them (applied top to bottom) and drag to set the strength.", LabelStyle::Subtle));
        list_.add(std::make_unique<WidgetRef>(filterEditor_));
        if (!picker_.selected().empty()) list_.add(std::make_unique<WidgetRef>(preview_));
    }
    if (kind_ == "Text") list_.add(std::make_unique<WidgetRef>(textBackground_), Style::kPad);

    if (kind_ == "Poll") {
        list_.add(std::make_unique<Label>("Question", LabelStyle::Heading));
    } else if (kind_ == "Event") {
        list_.add(std::make_unique<Label>("Event title", LabelStyle::Heading));
    } else if (kind_ == "Lost & Found") {
        list_.add(std::make_unique<WidgetRef>(lostFound_));
    }
    caption_.setPlaceholder(kind_ == "Poll" ? "Ask a question" : kind_ == "Event" ? "What is the event?" :
                            kind_ == "Notice" ? "Write the notice" : kind_ == "Lost & Found" ? "Describe it" :
                            kind_ == "Story" ? "Story caption (optional, 120 characters)" : "Write a caption... use #tags and @mentions");
    list_.add(std::make_unique<WidgetRef>(caption_), Style::kPad);

    if (kind_ == "Poll") {
        for (auto& f : options_) list_.add(std::make_unique<WidgetRef>(f), Style::kPad);
    } else if (kind_ == "Event") {
        list_.add(std::make_unique<WidgetRef>(venue_), Style::kPad);
        list_.add(std::make_unique<Label>("Starts", LabelStyle::Heading));
        list_.add(std::make_unique<WidgetRef>(eventWhen_));
    } else if (kind_ == "Notice") {
        list_.add(std::make_unique<WidgetRef>(audience_), Style::kPad);
        list_.add(std::make_unique<Toggle>("Mark as urgent", urgent_, [this](bool v) { urgent_ = v; }, "Urgent notices are highlighted."));
    } else if (kind_ == "Lost & Found") {
        list_.add(std::make_unique<WidgetRef>(item_), Style::kPad);
        list_.add(std::make_unique<WidgetRef>(location_), Style::kPad);
    } else if (kind_ == "Capsule") {
        list_.add(std::make_unique<Label>("Unlocks", LabelStyle::Heading));
        list_.add(std::make_unique<WidgetRef>(capsuleWhen_));
        list_.add(std::make_unique<Label>("Followers see it locked until then.", LabelStyle::Subtle));
    }
    if (usesSchedule() && kind_ != "Capsule") {
        list_.add(std::make_unique<Label>("When", LabelStyle::Heading));
        list_.add(std::make_unique<WidgetRef>(whenChips_));
    }
    publish_.setLabel(kind_ == "Story" ? "Add to story" : "Share");
    list_.add(std::make_unique<WidgetRef>(publish_), Style::kPad);
    list_.add(std::make_unique<Spacer>(30));
}

std::string CreatePostScreen::cropIfNeeded(const std::string& ref) {
    int c = cropChips_.selected();
    if (kind_ != "Photo" || c == 0 || ref.rfind("gen:", 0) == 0) return ref;
    namespace fs = std::filesystem;
    std::string tmp = ctx_.services.imagesDir() + "/crop_tmp.png";
    float offset = static_cast<float>(cropPos_.selected() - 1);
    if (!ImageCache::instance().exportCropped(ref, tmp, c - 1, offset)) return ref;
    std::string out = ctx_.services.importImage(tmp);
    std::error_code ec;
    fs::remove(tmp, ec);
    return out.empty() ? ref : out;
}

bool CreatePostScreen::finish(Post* post, const std::string& what) {
    if (!post) {
        ctx_.nav.toast("Could not " + what + ".", ToastKind::Error);
        return false;
    }
    return true;
}

void CreatePostScreen::resetForm() {
    caption_.clear();
    venue_.clear();
    audience_.clear();
    item_.clear();
    location_.clear();
    for (auto& f : options_) f.clear();
    picker_.clear();
    urgent_ = false;
    whenChips_.select(0);
    filterChips_.select(0);
    filterEditor_.clear();
    cropChips_.select(1);
    markDirty();
}

void CreatePostScreen::submit() {
    Services& s = ctx_.services;
    int me = ctx_.me();
    std::string caption = TextUtil::trim(caption_.text());
    auto fail = [this](const std::string& m) { ctx_.nav.toast(m, ToastKind::Error); };
    Time now = Time::now();
    int when = whenChips_.selected();

    if (kind_ == "Story") {
        if (picker_.first().empty()) return fail("Pick a picture for your story.");
        if (!s.stories().add(me, picker_.first(), caption)) return fail("Could not add the story.");
        resetForm();
        ctx_.nav.refreshAll();
        ctx_.nav.toast("Story added. It disappears after 24 hours.", ToastKind::Success);
        ctx_.nav.switchTab(0);
        return;
    }
    // C1: the screen only collects the answers; PostFactory decides which class the post is.
    PostDraft draft;
    draft.kind = kind_;
    draft.authorId = me;
    draft.caption = caption;
    draft.images = kind_ == "Carousel" ? picker_.selected() : std::vector<std::string>{};
    if (kind_ != "Carousel" && !picker_.first().empty())
        draft.images.push_back(kind_ == "Photo" ? cropIfNeeded(picker_.first()) : picker_.first());
    draft.filters = filterEditor_.stack();
    draft.textSeed = textSeed_;
    for (auto& f : options_) draft.options.push_back(f.text());
    draft.venue = venue_.text();
    draft.startsAt = now.plusHours(kEventHours[eventWhen_.selected()]);
    draft.item = item_.text();
    draft.location = location_.text();
    draft.lost = lostFound_.selected() == 0;
    draft.audience = audience_.text();
    draft.urgent = urgent_;
    draft.unlockAt = now.plusSeconds(kCapsuleSeconds[capsuleWhen_.selected()]);
    draft.saveAsDraft = when == 1;
    if (when == 2) draft.scheduledAt = now.plusHours(1);
    if (when == 3) draft.scheduledAt = now.plusDays(1);

    Result r = s.posts().create(draft);
    if (!r) return fail(r.message());
    resetForm();
    ctx_.nav.refreshAll();
    ctx_.nav.toast(r.message(), ToastKind::Success);
    ctx_.nav.switchTab(when == 0 || kind_ == "Capsule" ? 0 : 4);   // publishing returns to Home
}
void CreatePostScreen::update(InputState& in) {
    preview_.setImage(picker_.first()).setFilters(filterEditor_.stack()).setAspect(kind_ == "Photo" ? cropChips_.selected() : 0)
        .setCaption(caption_.text());
    list_.setBounds(area_);
    list_.update(in);
}

void CreatePostScreen::draw() const {
    Gfx::fillRect(area_, Theme::instance().background());
    list_.draw();
}
