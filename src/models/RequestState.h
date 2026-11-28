#pragma once

// R6: a follow request moves Pending -> Accepted or Pending -> Declined, and only that way.
enum class RequestState { Pending = 0, Accepted = 1, Declined = 2 };
