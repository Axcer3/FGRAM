#pragma once
#include <string>
#include <vector>

#include "core/Result.h"
#include "models/SavedCollection.h"

class Services;

// P8: bookmarks. Each person's saved posts are SavedCollection records in groups.dat that hold
// post Ids (aggregation, not duplication). A post saved without a name goes to "All".
class CollectionManager {
public:
    explicit CollectionManager(Services& s) : s_(s) {}

    Result toggleSave(int userId, int postId, const std::string& collection = "");
    bool isSaved(int userId, int postId) const;
    std::vector<int> savedPosts(int userId, const std::string& collection = "") const;   // "" = every collection
    std::vector<std::string> collections(int userId) const;

    void removePost(int postId);        // a deleted post leaves every collection
    void save();

private:
    std::vector<SavedCollection*> of(int userId) const;
    Services& s_;
};
