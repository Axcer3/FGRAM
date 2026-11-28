FASTagram - a desktop social app for campus life
================================================

C++17 and raylib 5.0. Everything runs on one computer: users, posts and messages are stored in
the "data" folder beside the program, and the window is drawn with raylib.


BUILD AND RUN
-------------
Visual Studio (what the marker uses)
  1. Open FASTagram.slnx.
  2. If Visual Studio asks, restore NuGet packages (raylib 5.0 is in packages\raylib.5.0.0).
     A copy of raylib in third_party\raylib (include + lib) is used instead when present.
  3. Build and run (F5). The program is bin\x64\<Configuration>\FASTagram.exe; resources are copied
     beside it and the data folder is created on the first run.

CMake (optional, any platform)
  cmake -S . -B build && cmake --build build      -> build/fastagram
  cmake --build build --target fastagram_tests && ./build/fastagram_tests   (unit tests, no window)

Sample accounts on a fresh install (password for all: password1)
  alice, bilal, sara (private) - students     drahmed - faculty     acm_fast - society
  admin - the Admin account (cannot be made from the sign-up form; created when missing)
  fast.buddy - the practice-partner bot (M6); it cannot log in.
Student roll numbers use the campus format set by the instructor: i26-1234
(campus letter k/l/p/i/f/m, two-digit year, dash, four digits).


FOLDERS AND LAYERS  (section 4 - a layer includes only the layers below it)
-------------------------------------------------------------------------
  src/core      value classes and helpers: Time, RollNumber, QuietHours, SearchQuery, SearchHit,
                Picture (rule of five), Filter family + FilterStack, Theme, Session, Event/EventBus/
                Listener, Serializable, BinaryReader/Writer, the text records (ConfigEntry,
                UserIndexEntry, TagEntry, LogEntry, ReportEntry), DataFileError, TextFileError
  src/models    Account family (Student, Faculty, Society, Admin, Bot), Post family (Photo, Text,
                Carousel, Poll, Notice, Event, LostFound, TimeCapsule), Comment, Likeable,
                Message family (Text, Photo, Share, StoryReply) inside Chat, Notification family
                (Like, Comment, Follow, FollowAccepted, Mention, Message, Share, StoryReply, Notice,
                Digest), StoryItem family (Story, Highlight), Group family (StudyGroup,
                SocietyMembers, SavedCollection), Badge family, GroupRole family, Follow, Profile,
                ProfileSummary
  src/services  Services (owns everything), Repository<T>, FileManager, ImageStore, UserManager,
                PostManager, PostFactory, CommentManager, FollowManager, StoryManager,
                MessageManager, NotificationManager, GroupManager, CollectionManager, SearchEngine,
                FeedService + FeedOrder family, ActionHistory + UndoableAction family,
                SettingsManager, UsageTracker, listeners (activity log, moderation log, digest),
                TextIndex, ConfigFile, ActivityLog, ReportLog, BackupService, ExportService,
                StartupChecker, SampleData
  src/ui        Gfx, InputState, ImageCache (the only code that calls raylib), Screen,
                ScreenManager, Navigator, the Widget family, post bodies (PostBody family),
                modals (Modal, ConfirmDialog, MenuDialog, PromptDialog), ToastManager, the screens,
                actions/ (UiAction family, T3) and postmenu/ (PostMenuAction family, I6)
  src/app       Application (window and main loop) and main.cpp
  resources     images/app_icon.png, images/posts (imported pictures), icons, fonts
  data          created at run time
  One class per header and source pair; the file name is the class name. A few small
  data-only structs and interfaces have a header only (BadgeStats, CommentNode, BarAction,
  MenuItem, RowAction, Rgba, Listener, Serializable, Repository<T> as a template).


WHERE DRAWING CODE LIVES  (section 4 - our choice)
--------------------------------------------------
  Posts use the stronger design: a matching VIEW CLASS built from the post. The PostBody family
  (PhotoBody, TextBody, PollBody, NoticeBody, EventBody, LostFoundBody, CapsuleBody) draws the card
  (draw) and the grid tile (drawThumbnail); PostBody::create builds the right body for a post, so
  a model never includes a ui header.
  Messages use the simpler accepted design: one virtual draw method that receives a drawing
  context. Message::layout(MessageCanvas&) only reads the message and calls the canvas
  (text, note, picture, sharedPost); the ui's BubbleCanvas measures and paints it.
  Notifications act on a click the same way: Notification::open(NotificationOpener&).


DATA FILES  (section 5)
-----------------------
Binary (.dat): header "FTG1", version, record count; every record = type tag, size, Id, fields.
A factory (ModelFactory) turns the tag back into the right class, then the object reads itself.
Unknown or damaged records are skipped using the size. Saving writes a .tmp file and renames it.
  users.dat           every Account (Student, Faculty, Society, Admin, Bot)
  posts.dat           every Post with its type tag
  comments.dat        comments and their replies
  messages.dat        chats and their messages (a Chat writes its own messages, each with a tag)
  follows.dat         follow relations and follow requests (Pending / Accepted / Declined)
  stories.dat         stories and highlights (a Highlight holds story Ids)
  notifications.dat   notifications with their kinds and read state
  groups.dat          study groups, society members, saved collections (all hold Ids)
Text: one class, FileManager, owns every text format; each line is a record class written and
read with the non-member operators << and >>. A damaged line raises TextFileError.
  config.txt          theme=..., window.width/height, next.id.<kind> for every record kind,
                      usage.limit (minutes). Read before anything else; a person may edit it.
  users_index.txt     "username, roll number, Id" - login finds the Id here
  tags.txt            "#tag id id id" - the tag page reads post Ids from here; rebuilt if damaged
  activity.log        "time | user#id | action", appended by a listener
  moderation.log      what an Admin removed
  reports.txt         "time | post#12 | reporter user#3 | reason" - the Admin queue
  export_<name>.txt   profile summary (ProfileSummary printed with operator<<)
Records are saved when they change (a manager marks the repository changed and
Services::saveChanged writes it) and everything is written again when the program closes.
Damaged files reach StartupChecker as exceptions and are reported when the window opens.


FEATURES (Core = required, Adv = advanced feature we chose) and the main classes
--------------------------------------------------------------------------------
Accounts
  A1 Sign up (Core) ............ Account ctor + validated setters, Account::usernameProblem ...
  A2 Log in/out (Core) ......... UserManager::login, Session (one object, not a global)
  A3 Account types (Core) ...... Student/Faculty/Society/Admin/BotAccount, virtual permissions
  A4 Edit profile (Core) ....... EditProfileScreen -> validated setters on Account
  A5 Private account (Core) .... Account::contentVisibleTo (the one visibility rule)
  A6 Delete account (Core) ..... Services::accountDataOwners() ownership map + destructors
  A7 Switch account (Core) ..... Session keeps the open accounts; UserManager::switchTo
Posts
  P1 P2 P3 P4 (Core) ........... PhotoPost, TextPost (kMaxLength), CarouselPost (operator[]), PollPost
  P5 Edit and delete (Core) .... Account::canEditPost / canDeletePost (Admin overrides)
  P6 Hashtags, mentions (Core) . TextUtil::hashtags/mentions + RichText (one parser everywhere)
  P7 Time labels (Core) ........ Time (non-member operators), Time::label
  P8 Save and collect (Adv) .... SavedCollection in groups.dat, CollectionManager, profile Saved tab
  P9 Archive and pin (Adv) ..... PostManager::setArchived / setPinned (max 3)
  P10 Scheduled post (Adv) ..... PostManager::publishDue on the clock tick
Feed
  F1 Home feed (Core) .......... FeedService::home, FeedView, PostCard; Post::operator<
  F2 Explore grid (Core) ....... PostGridRow -> PostBody::drawThumbnail (same body family)
  F3 Screens and back (Core) ... Screen base, ScreenManager owns the stack (unique_ptr)
  F4 Sorting (Core) ............ FeedOrder functors: NewestFirst, MostLiked, FollowingOnly
  F5 Load more (Adv) ........... FeedView loads ten more at the bottom
  F6 Unread badge (Adv) ........ MainScreen listens for NotificationsChanged
Creating content
  C1 New post screen (Core) .... CreatePostScreen fills a PostDraft; PostFactory picks the class
  C2 Pick a picture (Core) ..... ImagePicker (drag and drop, gallery, path) -> ImageStore copies it
  C3 Crop and preview (Core) ... Picture::croppedToRatio on a deep copy; square by default
  C4 Filters (Core) ............ Filter functors, FilterStack, chained setStrength
  C5 Drafts (Adv) .............. Post draft state; drafts never appear in feeds
Interaction
  I1 Like (Core) ............... Likeable; heart pops; double-click on the picture likes it
  I2 Comments and replies (Core) Comment + CommentNode tree; collapse; delete own
  I3 Comment likes (Core) ...... Likeable shared by Post and Comment
  I4 Share (Adv) ............... ShareMessage, ShareNotification
  I5 Report (Adv) .............. ReportLog (reports.txt), ReportsScreen for the Admin
  I6 Context menu (Adv) ........ right-click or dots: PostMenu with PostMenuAction objects
  I7 Undo delete (Core) ........ DeletePostAction (UndoableAction), ActionHistory, Undo toast
Profile and social graph
  R1 Profile page (Core) ....... Profile (account + posts, const counts), ProfileScreen
  R2 Follow (Core) ............. FollowManager::follow / unfollow (both sides in one call)
  R3 People lists (Core) ....... PeopleListScreen (one class, two instances, search box)
  R4 Block, mute, restrict (Core) Account::visibleTo / feedShows / commentVisible
  R5 Highlights (Adv) .......... Highlight (story Ids) in stories.dat, HighlightRow
  R6 Follow requests (Core) .... Follow request state Pending -> Accepted / Declined
Stories (Adv): S1 StoryRow asks each Story seenBy; S2 StoryViewerScreen; S3 Story::isActive on
  the clock; S4 StoryReplyMessage + viewers (StoryManager::viewersOf)
Search
  Q1 Q2 (Core) ................. SearchEngine, SearchQuery, SearchHit (operator<), tag index
  Q3 Recent searches (Adv) ..... Account keeps at most 8; removable one by one
  Q4 Suggested people (Adv) .... SearchEngine::suggestions
Messages
  M1 M2 M3 (Core) .............. Chat owns its messages; Text/Photo/Share/StoryReply messages;
                                 Sent -> Delivered -> Seen decides the label
  M4 Unsend and react (Adv) .... UnsendMessageAction, ReactAction (same undo as I7)
  M5 Message requests (Adv) .... MessageManager::isRequest
  M6 Practice partner (Core) ... BotAccount::autoReply, delivered after a short delay
Notifications
  N1 N2 (Core) ................. NotificationManager listens to interaction events; mark all, clear
  N3 Activity log (Core) ....... ActivityLogListener hears every event
Settings and desktop
  T1 Theme (Core) .............. Theme::instance (static), SettingsManager, config.txt
  T2 Window (Core) ............. 480x820, min 360x640, centred column, hand/text cursors, tooltips
  T3 Shortcuts (Core) .......... UiAction objects shared by keys and the Settings menu
  T4 Toasts and dialogs (Core) . ToastManager (with an action button), ConfirmDialog
  T5 Usage reminder (Adv) ...... UsageTracker announces on the bus; ReminderListener shows it
Data: D1 D2 D3 D5 (Core) and D4 Backup and restore (Adv) - see DATA FILES above
FAST originals
  X1 Roll numbers (Core) ....... RollNumber value class
  X2 Notice posts (Core) ....... NoticePost; pinned above the feeds (NoticeBanner); one
                                 NoticeNotification for every account
  X3 Event posts (Adv) ......... EventPost RSVP list: Going / Maybe / Can't
  X4 Lost and Found (Core) ..... LostFoundPost Open -> Claimed (poster only)
  X5 Society pages (Core) ...... SocietyMembers (member Ids, roles) in groups.dat, SocietyScreen
  X6 Study groups (Core) ....... StudyGroup + GroupRole family (Owner, Moderator, Member)
  X7 Time capsule (Adv) ........ TimeCapsulePost, CapsuleBody
  X8 Streaks and badges (Core) . Badge family, BadgeCatalog
  X9 Calm mode (Adv) ........... hidden like counts, QuietHours, DigestListener + DigestNotification,
                                 scroll reminder in FeedView


INTEGRATION RULES  (section 7)
------------------------------
  Post deleted   -> DeletePostAction: comments, likes, notifications at once; saved entries,
                    shares in chats and unused picture files when the undo window closes; tags.txt
                    is rebuilt on save; the feed refreshes.
  Account deleted-> every AccountDataOwner removes what the account owned.
  Block          -> Account::visibleTo is asked by feed, search, explore, chats, notifications;
                    FollowManager::block ends the follows.
  Private        -> Account::contentVisibleTo is asked by feed, explore, search, profile, stories.
  Like/comment/follow/share/reply -> one Event: NotificationManager makes the notification, the
                    badge hears NotificationsChanged, ActivityLogListener writes the line.
  Request accepted -> FollowManager::accept: counts, feed and the requester's notification.
  Notice published -> pinned in every feed and one notification for everyone.
  Clock          -> Services::tick: scheduled posts, story expiry, undo window, digests.
  Record changed -> markChanged + saveChanged; saveAll on exit.
  Theme          -> Theme::instance read every frame by every screen.


KEYBOARD  (each key runs the same UiAction as its button in Settings > Window)
--------
  Esc back   Ctrl+N new post   Ctrl+1..5 tabs   F5 refresh   Ctrl+D theme   F11 full screen
  F1 layout overlay (outlines every widget and the 480 px column)
  Right-click a post for its context menu. Double-click a picture to like it.
  Drag a .png/.jpg/.bmp onto the window while writing a post or a photo message.


BONUS TRACK AND LIBRARIES
-------------------------
  No library other than raylib 5.0 (zlib licence) is used, so no bonus item is claimed.
  Passwords are salted and hashed with our own SHA-256 code (src/core/PasswordHasher); it is not
  a hash library, so it is not counted as B6.


UNIT TESTS
----------
  tests/test_main.cpp (CMake target fastagram_tests) runs without a window: pictures and filters,
  likes, badges, permissions, comments, Lost & Found, roles, text records and damaged files,
  config.txt, the user index, roll numbers, the post factory, feed orders, RSVP, undo, follow
  requests, block, notifications, chats, the bot, highlights, societies, quiet hours, collections.
