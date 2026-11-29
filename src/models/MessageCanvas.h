#pragma once
#include <string>

using namespace std;
class MessageCanvas {
public:
    virtual ~MessageCanvas() = default;
    virtual void text(const string& paragraph) = 0;               // wrapped text
    virtual void note(const string& smallText) = 0;               // a small grey line
    virtual void picture(const string& imageRef) = 0;             // a photo
    virtual void sharedPost(int postId) = 0;                           // a preview card; clicking opens the post
};
