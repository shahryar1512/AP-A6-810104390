#pragma once

// The single program-wide counter shared by every entity.
class IdGenerator {
public:
    int next() { return next_++; }

private:
    int next_ = 1;
};
