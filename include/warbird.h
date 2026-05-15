#ifndef WARBIRD_H
#define WARBIRD_H

#include <windows.h>
#include <ntstatus.h>
#include "obfuscator.h"

#ifdef _WIN32
    #ifdef WARBIRD_BUILD_DLL
        #define WARBIRD_API __declspec(dllexport)
    #else
        #define WARBIRD_API __declspec(dllimport)
    #endif
#else
    #define WARBIRD_API __attribute__((visibility("default")))
#endif

namespace Warbird {

    struct WbrdFlags {
        bool IsTestEncrypt  : 1;
        bool IsReportErrors : 1;
    };

    enum WbrdArchType {
        None    = 0,
        Pure    = 1,
        Hybrid  = 2
    };

} // namespace Warbird

extern "C" {

    WARBIRD_API NTSTATUS CreateObfuscator2(
        PCWSTR pszConfigurationFile,
        PCWSTR pszSchemaFile,
        PCWSTR pszLogFile,
        PCWSTR pszSummaryFile,
        Warbird::WbrdFlags ulFlags,
        Warbird::WbrdArchType eArchType,
        Warbird::CObfuscator* &pObfuscator
    );

    WARBIRD_API NTSTATUS GetObfuscator(
        Warbird::CObfuscator* &pObfuscator
    );

} // extern "C"

#endif // WARBIRD_H
