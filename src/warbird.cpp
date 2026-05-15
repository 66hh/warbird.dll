#include "warbird.h"
#include "log.h"
#include <string>
#include <sstream>
#include <iomanip>

extern "C" {

    NTSTATUS CreateObfuscator2(
        PCWSTR pszConfigurationFile,
        PCWSTR pszSchemaFile,
        PCWSTR pszLogFile,
        PCWSTR pszSummaryFile,
        Warbird::WbrdFlags ulFlags,
        Warbird::WbrdArchType eArchType,
        Warbird::CObfuscator* &pObfuscator
    ) {
        std::string logPath = "warbird.log";
        if (pszLogFile != nullptr) {
            logPath = Warbird::WstringToUtf8(pszLogFile);
        }
        Warbird::Logger::Instance().Init(logPath);

        std::ostringstream oss;
        oss << "CreateObfuscator2 called:\n"
            << "  pszConfigurationFile=" << (pszConfigurationFile ? Warbird::WstringToUtf8(pszConfigurationFile) : "null") << "\n"
            << "  pszSchemaFile=" << (pszSchemaFile ? Warbird::WstringToUtf8(pszSchemaFile) : "null") << "\n"
            << "  pszLogFile=" << (pszLogFile ? Warbird::WstringToUtf8(pszLogFile) : "null") << "\n"
            << "  pszSummaryFile=" << (pszSummaryFile ? Warbird::WstringToUtf8(pszSummaryFile) : "null") << "\n"
            << "  ulFlags.IsTestEncrypt=" << ulFlags.IsTestEncrypt << "\n"
            << "  ulFlags.IsReportErrors=" << ulFlags.IsReportErrors << "\n"
            << "  eArchType=0x" << std::hex << std::uppercase << static_cast<int>(eArchType) << "\n"
            << "  pObfuscator=" << reinterpret_cast<const void*>(&pObfuscator);
        Warbird::Logger::Instance().Info(oss.str());

        pObfuscator = Warbird::CObfuscator::GetInstance();
        return STATUS_SUCCESS;
    }

    NTSTATUS GetObfuscator(
        Warbird::CObfuscator* &pObfuscator
    ) {
        Warbird::Logger::Instance().Info("GetObfuscator called");
        pObfuscator = Warbird::CObfuscator::GetInstance();
        return STATUS_SUCCESS;
    }

} // extern "C"
