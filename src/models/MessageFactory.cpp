#include "models/MessageFactory.h"

#include "core/TypeTag.h"
#include "models/PhotoMessage.h"
#include "models/ShareMessage.h"
#include "models/StoryReplyMessage.h"
#include "models/TextMessage.h"

using namespace std;
unique_ptr<Message> MessageFactory::make(int tag) {
    switch (tag) {
        case TypeTag::TextMessage: return make_unique<TextMessage>();
        case TypeTag::ShareMessage: return make_unique<ShareMessage>();
        case TypeTag::PhotoMessage: return make_unique<PhotoMessage>();
        case TypeTag::StoryReplyMessage: return make_unique<StoryReplyMessage>();
    }
    return nullptr;
}
