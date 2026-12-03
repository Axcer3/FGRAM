#include "services/ExportService.h"

#include "models/ProfileSummary.h"
#include "services/Services.h"

using namespace std;

Result ExportService::exportSummary(int userId)
{
    Account *a = s_.users().byId(userId);
    if (!a)
    {
        return Result::failure("Account not found.");
    }

    Time now = Time::now();
    int posts = s_.posts().publishedCount(userId);
    int followers = s_.follows().followerCount(userId);

    ProfileSummary summary(a->username(), a->displayName(), a->typeName(), a->subtitle());
    summary.setJoined(a->createdAt())
        .setPrivate(a->isPrivate())
        .setBio(a->bio())
        .setCounts(posts, followers, s_.follows().followingCount(userId), s_.posts().totalLikes(userId),
                   a->currentStreak(now));

    for (const auto &b : a->badges(posts, followers, now))
    {
        summary.addBadge(b);
    }

    for (Post *p : s_.feed().profile(userId, userId))
    {
        summary.addPost({p->id(), p->kindName(), p->createdAt(), p->likeCount(),
                         s_.comments().countFor(p->id()), p->preview()});
    }

    for (int id : s_.follows().followers(userId))
    {
        summary.addFollower(s_.users().handleOf(id));
    }

    for (int id : s_.follows().following(userId))
    {
        summary.addFollowing(s_.users().handleOf(id));
    }

    string name = "export_" + a->username() + ".txt";
    if (!s_.files().writeValue(name, summary))
    {
        return Result::failure("Could not write " + name);
    }

    s_.events().activity(userId, "exported account summary");
    return Result::success(s_.files().path(name));
}