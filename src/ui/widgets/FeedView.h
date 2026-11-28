#pragma once
#include <memory>
#include <string>
#include <vector>

#include "ui/AppContext.h"
#include "ui/widgets/ListView.h"
#include "ui/widgets/Widget.h"

// F1, F5: the scrolling feed. It shows ten posts at a time and adds ten more by itself when
// the bottom is reached - the paging stays inside this view and the rest of the program never
// sees it. Every post is drawn through the same PostCard (one polymorphic draw path).
// X9: in calm mode it also reminds the person after a long scroll.
class FeedView : public Widget {
public:
    static constexpr std::size_t kPage = 10;
    static constexpr float kCalmScroll = 6000;   // pixels of scrolling before the calm-mode reminder

    explicit FeedView(AppContext& ctx) : ctx_(ctx) {}

    void reset();                                              // forget headers and posts
    void addHeader(std::unique_ptr<Widget> w, float margin = 0);
    void setPosts(std::vector<int> postIds, std::string emptyText);

    void update(InputState& input) override;
    void draw() const override;

private:
    void rebuild();

    AppContext& ctx_;
    ListView list_;
    std::vector<std::pair<std::unique_ptr<Widget>, float>> headers_;
    std::vector<int> ids_;
    std::size_t shown_ = kPage;
    std::string emptyText_;
    float lastScroll_ = 0, scrolled_ = 0;
    bool reminded_ = false;
};
