#pragma once
#pragma GCC visibility push(hidden)
#define LOG_HIDDEN __attribute__((visibility("hidden")))

#include <atomic>
#include <cstdarg>
#include <string>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <queue>
#include <chrono>
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <signal.h>
#include <execinfo.h>

namespace Logger
{

    // --------------------------------------------------------------
    // CONFIGURATION
    // --------------------------------------------------------------

    enum Level
    {
        DEBUG,
        INFO,
        WARN,
        ERROR
    };

    inline static constexpr size_t MAX_QUEUE_SIZE = 8192;
    inline static constexpr size_t RING_BUFFER_SIZE = 5000;
    inline static constexpr size_t MAX_LOG_LENGTH = 512;

    inline static constexpr const char* MODULE_NAME = "Digital_HW_IO";

    // --------------------------------------------------------------
    // INTERNAL STRUCTURES
    // --------------------------------------------------------------

    struct LogMessage
    {
        Level level;
        char message[MAX_LOG_LENGTH];
        std::thread::id tid;
        std::chrono::system_clock::time_point ts;
    };

    // Queue
    inline static LogMessage queueBuffer[MAX_QUEUE_SIZE] LOG_HIDDEN;
    inline static std::atomic<size_t> qHead LOG_HIDDEN{ 0 };
    inline static std::atomic<size_t> qTail LOG_HIDDEN{ 0 };
    inline static std::condition_variable cv LOG_HIDDEN;
    inline static std::mutex cvMutex LOG_HIDDEN;

    // Ring buffer
    inline static std::vector<std::string> ringBuffer LOG_HIDDEN(RING_BUFFER_SIZE);
    inline static size_t ringIndex LOG_HIDDEN = 0;
    inline static std::mutex ringMutex LOG_HIDDEN;

    // Logging thread control
    inline static std::atomic<bool> running LOG_HIDDEN{ false };
    inline static std::thread logThread LOG_HIDDEN;

    // File logging
    inline static std::ofstream logFile LOG_HIDDEN;
    inline static std::atomic<bool> fileLoggingEnabled LOG_HIDDEN{ false };

    // Global log level
    inline static std::atomic<Level> globalLevel LOG_HIDDEN{ DEBUG };

    // --------------------------------------------------------------
    // Utility
    // --------------------------------------------------------------

    inline const char* colorFor(Level lv)
    {
        switch (lv)
        {
        case DEBUG: return "\033[36m";
        case INFO:  return "\033[32m";
        case WARN:  return "\033[33m";
        case ERROR: return "\033[31m";
        }
        return "";
    }

    inline const char* levelToStr(Level lv)
    {
        switch (lv)
        {
        case DEBUG: return "DEBUG";
        case INFO:  return "INFO";
        case WARN:  return "WARN";
        case ERROR: return "ERROR";
        }
        return "UNK";
    }

    // --------------------------------------------------------------
    // QUEUE PUSH
    // --------------------------------------------------------------

    inline bool enqueue(const LogMessage& msg)
    {
        size_t head = qHead.load(std::memory_order_relaxed);
        size_t next = (head + 1) % MAX_QUEUE_SIZE;

        if (next == qTail.load(std::memory_order_acquire))
            return false;

        queueBuffer[head] = msg;
        qHead.store(next, std::memory_order_release);
        cv.notify_one();
        return true;
    }

    // --------------------------------------------------------------
    // QUEUE POP
    // --------------------------------------------------------------

    inline bool dequeue(LogMessage& out)
    {
        size_t tail = qTail.load(std::memory_order_relaxed);

        if (tail == qHead.load(std::memory_order_acquire))
            return false;

        out = queueBuffer[tail];
        qTail.store((tail + 1) % MAX_QUEUE_SIZE, std::memory_order_release);
        return true;
    }

    // --------------------------------------------------------------
    // RING BUFFER
    // --------------------------------------------------------------

    inline void appendRingBuffer(const std::string& line)
    {
        std::lock_guard<std::mutex> lock(ringMutex);
        ringBuffer[ringIndex] = line;
        ringIndex = (ringIndex + 1) % RING_BUFFER_SIZE;
    }

    // --------------------------------------------------------------
    // LOGGING THREAD
    // --------------------------------------------------------------

    inline void loggingThreadFunc()
    {
        while (running.load())
        {
            LogMessage msg;

            {
                std::unique_lock<std::mutex> lk(cvMutex);
                cv.wait(lk, [] { return !running.load() || qTail.load() != qHead.load(); });
            }

            while (dequeue(msg))
            {
                auto tt = std::chrono::system_clock::to_time_t(msg.ts);
                std::tm tmBuf{};
                localtime_r(&tt, &tmBuf);

                std::ostringstream oss;
                oss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
                std::string timestamp = oss.str();

                std::ostringstream full;
                full << "[" << timestamp << "] "
                    << "[" << MODULE_NAME << "] "
                    << "[" << levelToStr(msg.level) << "] "
                    << "[TID:" << msg.tid << "] "
                    << msg.message;

                std::string finalLine = full.str();

                appendRingBuffer(finalLine);

                if (isatty(fileno(stdout)))
                    std::cout << colorFor(msg.level) << finalLine << "\033[0m" << std::endl;
                else
                    std::cout << finalLine << std::endl;

                if (fileLoggingEnabled.load() && logFile.is_open())
                {
                    logFile << finalLine << "\n";
                    logFile.flush();
                }
            }
        }
    }

    // --------------------------------------------------------------
    // PUBLIC API
    // --------------------------------------------------------------

    inline void init()
    {
        running.store(true);
        logThread = std::thread(loggingThreadFunc);
    }

    inline void shutdown()
    {
        running.store(false);
        cv.notify_all();

        if (logThread.joinable())
            logThread.join();

        if (logFile.is_open())
            logFile.close();
    }

    inline void enableFileLogging(const std::string& path)
    {
        if (logFile.is_open())
            logFile.close();

        logFile.open(path, std::ios::out | std::ios::app);
        if (logFile.is_open())
            fileLoggingEnabled.store(true);
    }

    inline void disableFileLogging()
    {
        fileLoggingEnabled.store(false);
        if (logFile.is_open())
            logFile.close();
    }

    inline void setLevel(Level lv)
    {
        globalLevel.store(lv);
    }

    inline void dumpRingBuffer(const std::string& path)
    {
        std::ofstream out(path);
        if (!out.is_open())
            return;

        std::lock_guard<std::mutex> lock(ringMutex);

        size_t idx = ringIndex;
        for (size_t i = 0; i < RING_BUFFER_SIZE; ++i)
        {
            const std::string& s = ringBuffer[idx];
            if (!s.empty())
                out << s << "\n";
            idx = (idx + 1) % RING_BUFFER_SIZE;
        }

        out.flush();
    }

    inline void log(Level level, const char* fmt, ...)
    {
        if (level < globalLevel.load())
            return;

        LogMessage msg;
        msg.level = level;
        msg.tid = std::this_thread::get_id();
        msg.ts = std::chrono::system_clock::now();

        va_list args;
        va_start(args, fmt);
        vsnprintf(msg.message, MAX_LOG_LENGTH, fmt, args);
        va_end(args);

        enqueue(msg);
    }

    // --------------------------------------------------------------
    // CRASH HANDLER
    // --------------------------------------------------------------

    inline void crashHandler(int sig)
    {
        std::cerr << "\n*** CRASH DETECTED (signal " << sig << ") ***\n";

        Logger::dumpRingBuffer("crash_dump_IEC104_SLAVE.log");

        void* array[20];
        size_t bt_size = backtrace(array, 20);
        backtrace_symbols_fd(array, bt_size, STDERR_FILENO);

        Logger::shutdown();

        signal(sig, SIG_DFL);
        raise(sig);
    }

    inline void installCrashHandler()
    {
        signal(SIGSEGV, crashHandler);
        signal(SIGABRT, crashHandler);
        signal(SIGFPE, crashHandler);
        signal(SIGILL, crashHandler);
        signal(SIGBUS, crashHandler);
        signal(SIGINT, crashHandler);
    }

    // --------------------------------------------------------------
    // MACROS
    // --------------------------------------------------------------

#define LOG_DEBUG(fmt, ...) Logger::log(Logger::DEBUG, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...)  Logger::log(Logger::INFO,  fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)  Logger::log(Logger::WARN,  fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) Logger::log(Logger::ERROR, fmt, ##__VA_ARGS__)

} // namespace Logger
#pragma GCC visibility pop

