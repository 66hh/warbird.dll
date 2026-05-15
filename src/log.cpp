#include "log.h"
#include <chrono>
#include <iomanip>
#include <ctime>
#include <windows.h>

namespace Warbird {

    std::string WstringToUtf8(const std::wstring& wstr) {
        if (wstr.empty()) return {};
        int size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
        if (size <= 0) return {};
        std::string result(size, '\0');
        WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, result.data(), size, nullptr, nullptr);
        result.resize(size - 1);
        return result;
    }

    Logger& Logger::Instance() {
        static Logger instance;
        return instance;
    }

    Logger::~Logger() {
        if (m_stream.is_open()) {
            m_stream.close();
        }
    }

    void Logger::Init(const std::string& logFilePath) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_initialized) return;
        m_stream.open(logFilePath, std::ios::out | std::ios::app);
        m_initialized = true;
        if (m_stream.is_open()) {
            auto now = std::chrono::system_clock::now();
            auto t = std::chrono::system_clock::to_time_t(now);
            std::tm* tm = std::localtime(&t);
            m_stream << "[" << std::put_time(tm, "%Y-%m-%d %H:%M:%S") << "] [INIT] Logger initialized: " << logFilePath << std::endl;
        }
    }

    void Logger::Info(const std::string& msg) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_stream.is_open()) return;
        auto now = std::chrono::system_clock::now();
        auto t = std::chrono::system_clock::to_time_t(now);
        std::tm* tm = std::localtime(&t);
        m_stream << "[" << std::put_time(tm, "%Y-%m-%d %H:%M:%S") << "] [INFO] " << msg << std::endl;
    }

    void Logger::Error(const std::string& msg) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_stream.is_open()) return;
        auto now = std::chrono::system_clock::now();
        auto t = std::chrono::system_clock::to_time_t(now);
        std::tm* tm = std::localtime(&t);
        m_stream << "[" << std::put_time(tm, "%Y-%m-%d %H:%M:%S") << "] [ERROR] " << msg << std::endl;
    }

    void Logger::Shutdown() {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_stream.is_open()) {
            auto now = std::chrono::system_clock::now();
            auto t = std::chrono::system_clock::to_time_t(now);
            std::tm* tm = std::localtime(&t);
            m_stream << "[" << std::put_time(tm, "%Y-%m-%d %H:%M:%S") << "] [SHUTDOWN] Logger shutdown" << std::endl;
            m_stream.close();
        }
        m_initialized = false;
    }

} // namespace Warbird
