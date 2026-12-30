#pragma once

#include "CANFrame.hpp"
#include <condition_variable>
#include <mutex>
#include <optional>
#include <map>

class CANBus
{
private:

    std::multimap<std::uint16_t, CANFrame> pending;

    mutable std::mutex mutex;

    std::condition_variable ready;

    bool closed = false;

public:

    // Thread-safe transmission
    bool send(const CANFrame& frame)
    {
        if (!frame.isValid())
        {
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(mutex);

            if (closed)
            {
                return false;
            }

            pending.emplace(frame.id, frame);
        }

        ready.notify_one();

        return true;
    }

    // Thread-safe reception
    std::optional<CANFrame> receive()
    {
        std::unique_lock<std::mutex> lock(mutex);

        ready.wait(lock, [this]
            {
                return closed || !pending.empty();
            });

        if (pending.empty())
        {
            return std::nullopt;
        }

        auto winner = pending.begin();
        auto frame = winner->second;

        pending.erase(winner);

        return frame;
    }

    // Graceful shutdown
    void close()
    {
        {
            std::lock_guard<std::mutex> lock(mutex);

            closed = true;
        }

        ready.notify_all();
    }

    // Thread-safe queue size
    std::size_t size() const
    {
        std::lock_guard<std::mutex> lock(mutex);

        return pending.size();
    }
};
