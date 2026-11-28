#pragma once
#include <string>
#include <vector>

#include "core/Time.h"
#include "models/StoryItem.h"

// S1-S4: a picture that is active for 24 hours. The story itself knows whether it is still
// active and who has seen it, so the story row only asks.
class Story : public StoryItem {
public:
    static constexpr long long kLifetimeSeconds = 24 * 3600;

    Story() = default;
    Story(int authorId, const std::string& image, const std::string& caption);

    int typeTag() const override;
    Story* asStory() override { return this; }

    const std::string& image() const { return image_; }
    const std::string& caption() const { return caption_; }
    const Time& createdAt() const { return createdAt_; }
    const std::vector<int>& viewers() const { return viewers_; }
    bool usesImage(const std::string& path) const override { return image_ == path; }

    bool isActive(const Time& now) const;     // S3: posted less than 24 hours ago (same clock as P7)
    bool markViewed(int userId);              // false for the author / repeat views
    bool seenBy(int userId) const;

protected:
    void writeExtra(BinaryWriter& out) const override;
    void readExtra(BinaryReader& in) override;

private:
    std::string image_;
    std::string caption_;
    Time createdAt_;
    std::vector<int> viewers_;
};
