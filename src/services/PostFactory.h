#pragma once
#include <memory>
#include <string>
#include <vector>

#include "models/Post.h"
#include "services/PostDraft.h"

// C1: the one place that decides which class a new post is. No screen constructs posts, so
// adding a kind of post means adding a class and one line here - never touching the screens.
// The validation rules come from the post classes themselves (TextPost::check, ...).
class PostFactory {
public:
    static const std::vector<std::string>& kinds();                       // what the New Post screen offers
    static std::unique_ptr<Post> create(const PostDraft& draft, std::string& error);   // nullptr + reason on failure
};
