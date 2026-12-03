#include "services/DigestListener.h"

#include <vector>

#include "services/Services.h"

using namespace std;

void DigestListener::onEvent(const Event &e)
{
    if (e.type == EventType::ClockTick)
        return flushFinished();
    if (!e.isInteraction() || e.recipientId == 0)
        return;
    Account *a = s_.users().byId(e.recipientId);
    if (!a || !a->inQuietHours(Time::now()))
        return;
    const char *what = "update";
    switch (e.type)
    {
    case EventType::Liked:
        what = "like";
        break;
    case EventType::Commented:
        what = "comment";
        break;
    case EventType::Followed:
        what = "follow";
        break;
    case EventType::Messaged:
        what = "message";
        break;
    case EventType::Shared:
        what = "share";
        break;
    case EventType::Mentioned:
        what = "mention";
        break;
    default:
        break;
    }
    ++pending_[e.recipientId][what];
}

void DigestListener::flushFinished()
{
    Time now = Time::now();
    vector<int> done;
    for (const auto &kv : pending_)
    {
        Account *a = s_.users().byId(kv.first);
        if (!a || !a->inQuietHours(now)){
            done.push_back(kv.first);
        }
    }
    for (int id : done)
    {
        string summary = summaryOf(pending_[id]);
        pending_.erase(id);
        if (!summary.empty()){
            s_.notifications().addDigest(id, summary);
        }
    }
}

string DigestListener::summaryOf(const map<string, int> &counts) const
{
    string out;
    for (const auto &kv : counts)
    {
        if (!out.empty()){
            out += ", ";
        }
        out += to_string(kv.second) + " " + kv.first + (kv.second == 1 ? "" : "s");
    }
    return out;
}