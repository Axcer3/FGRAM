#include "models/MessageFactory.h"

#include "core/TypeTag.h"
#include "models/PhotoMessage.h"
#include "models/ShareMessage.h"
#include "models/StoryReplyMessage.h"
#include "models/TextMessage.h"

std::unique_ptr<Message> MessageFactory::make(int tag) {
    switch (tag) {
        case TypeTag::TextMessage: return std::make_unique<TextMessage>();
        case TypeTag::ShareMessage: return std::make_unique<ShareMessage>();
        case TypeTag::PhotoMessage: return std::make_unique<PhotoMessage>();
        case TypeTag::StoryReplyMessage: return std::make_unique<StoryReplyMessage>();
    }
    return nullptr;
}
