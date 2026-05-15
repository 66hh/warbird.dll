#ifndef WARBIRD_LOG_H
#define WARBIRD_LOG_H

#include <string>
#include <mutex>
#include <fstream>

namespace Warbird {

    std::string WstringToUtf8(const std::wstring& wstr);

    class Logger {
    public:
        static Logger& Instance();
        void Init(const std::string& logFilePath);
        void Info(const std::string& msg);
        void Error(const std::string& msg);
        void Shutdown();
    private:
        Logger() = default;
        ~Logger();
        std::mutex m_mutex;
        std::ofstream m_stream;
        bool m_initialized = false;
    };

} // namespace Warbird

#endif // WARBIRD_LOG_H
