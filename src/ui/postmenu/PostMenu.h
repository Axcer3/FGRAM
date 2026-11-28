#pragma once
#include <memory>
#include <vector>

#include "ui/postmenu/PostMenuAction.h"

// I6: the context menu of a post. It holds every PostMenuAction and shows only those that
// answer allowedFor() - it never checks a permission itself.
class PostMenu {
public:
    static const PostMenu& instance();
    void open(AppContext& ctx, int postId) const;

private:
    PostMenu();
    std::vector<std::unique_ptr<PostMenuAction>> actions_;
};
