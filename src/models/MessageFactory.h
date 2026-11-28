#pragma once
#include <memory>

#include "models/Message.h"

// Turns a stored type tag back into an empty message of the right kind (used by Chat::read).
class MessageFactory {
public:
    static std::unique_ptr<Message> make(int tag);   // nullptr for an unknown tag
};
