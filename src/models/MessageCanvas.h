#pragma once
#include <string>

// The drawing context a message lays itself out on (M2, section 4 "single draw method that
// receives a drawing context"). A message only calls these, in order, with its own data; the
// UI implements the canvas twice - once to measure the bubble, once to draw it - so the chat
// screen never checks which kind of message it holds and a model never includes UI code.
class MessageCanvas {
public:
    virtual ~MessageCanvas() = default;
    virtual void text(const std::string& paragraph) = 0;               // wrapped text
    virtual void note(const std::string& smallText) = 0;               // a small grey line
    virtual void picture(const std::string& imageRef) = 0;             // a photo
    virtual void sharedPost(int postId) = 0;                           // a preview card; clicking opens the post
};
