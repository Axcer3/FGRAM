#pragma once
#include <string>
#include <vector>

#include "core/Time.h"
#include "models/Likeable.h"
using namespace std;
// A comment on a post, or a reply to another comment (parentId != 0).
class Comment : public Likeable {
public:
    static constexpr size_t kMaxLength = 300;

    Comment() = default;
    Comment(int postId, int authorId, int parentId, const string& text);

    int typeTag() const override;

    int postId() const { return postId_; }
    int authorId() const { return authorId_; }
    int parentId() const { return parentId_; }
    bool isReply() const { return parentId_ != 0; }
    const string& text() const { return text_; }
    const Time& createdAt() const { return createdAt_; }

    bool setText(const string& t);  // false when empty or too long

    void write(BinaryWriter& out) const override;
    void read(BinaryReader& in) override;

private:
    int postId_ = 0;
    int authorId_ = 0;
    int parentId_ = 0;
    string text_;
    Time createdAt_;
};
