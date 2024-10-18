class LoopSleeperl {
public:
    LoopSleeper(std::chrono::microseconds initial_sleep = std::chrono::microseconds(50),
                           std::chrono::microseconds max_sleep = std::chrono::milliseconds(500))
        : initial_sleep_(initial_sleep),
          max_sleep_(max_sleep),
          current_sleep_(initial_sleep),
          idle_count_(0)
    {}

    void check_and_sleep(bool work_done) {
        if (work_done) {
            // Reset sleep duration and idle count if work was done
            current_sleep_ = initial_sleep_;
            idle_count_ = 0;
        } else {
            idle_count_++;
            // Exponentially increase sleep duration
            if (current_sleep_ < max_sleep_) {
                current_sleep_ = std::min(current_sleep_ * 2, max_sleep_);
            }
            std::this_thread::sleep_for(current_sleep_);
        }
    }

private:
    std::chrono::microseconds initial_sleep_;
    std::chrono::microseconds max_sleep_;
    std::chrono::microseconds current_sleep_;
    unsigned int idle_count_;
};