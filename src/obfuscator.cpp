#include "obfuscator.h"
#include "log.h"
#include "dump.h"
#include <sstream>
#include <iomanip>

namespace Warbird {

    static std::string FormatSymbol(const tagWARBIRD_SYMBOL& sym) {
        std::ostringstream oss;
        oss << "{\n"
            << "  SymbolName=" << (sym.SymbolName ? sym.SymbolName : "null") << "\n"
            << "  SourcePath=" << (sym.SourcePath ? WstringToUtf8(sym.SourcePath) : "null") << "\n"
            << "  ObjectPath=" << (sym.ObjectPath ? WstringToUtf8(sym.ObjectPath) : "null") << "\n"
            << "  Unk1=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << sym.Unk1 << "\n"
            << "  Unk2=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << sym.Unk2 << "\n"
            << "  Attrib=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << sym.Attrib << "\n"
            << "  Segment=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << sym.Segment << "\n"
            << "  Symbol=" << reinterpret_cast<const void*>(sym.Symbol) << "\n"
            << "  Unk3=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << sym.Unk3 << "\n"
            << "  ModuleSymbolKey=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << sym.ModuleSymbolKey << "\n"
            << "  SymbolKey=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << sym.SymbolKey << "\n"
            << "}";
        return oss.str();
    }

    CObfuscator* CObfuscator::GetInstance() {
        static CObfuscator instance;
        return &instance;
    }

    void CObfuscator::SetMachineType(WORD wMachineType) {
        std::ostringstream oss;
        oss << "SetMachineType called:\n"
            << "  wMachineType=0x" << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << wMachineType;
        Logger::Instance().Info(oss.str());
    }

    NTSTATUS CObfuscator::TransformFunction(Phase ePhase, LPCSTR pszFuncName, ULONG dwFuncKey, tagFUNC *pFunc) {
        std::ostringstream oss;
        oss << "TransformFunction called:\n"
            << "  ePhase=0x" << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << static_cast<int>(ePhase) << "\n"
            << "  pszFuncName=" << (pszFuncName ? pszFuncName : "null") << "\n"
            << "  dwFuncKey=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << dwFuncKey << "\n"
            << "  pFunc=" << reinterpret_cast<const void*>(pFunc);
        if (pFunc != nullptr) {
            oss << "\n  tagFUNC {\n"
                << "    entry=" << reinterpret_cast<const void*>(pFunc->entry) << "\n"
                << "    implicitParam=" << reinterpret_cast<const void*>(pFunc->implicitParam) << "\n"
                << "    flowGraph=" << reinterpret_cast<const void*>(pFunc->flowGraph) << "\n"
                << "    ploop=" << reinterpret_cast<const void*>(pFunc->ploop) << "\n"
                << "  }";
            if (pFunc->flowGraph != nullptr) {
                oss << "\n  tagFLOWGRAPH {\n"
                    << "    nodeCount=" << std::dec << pFunc->flowGraph->nodeCount << "\n"
                    << "    edgeCount=" << pFunc->flowGraph->edgeCount << "\n"
                    << "    head=" << reinterpret_cast<const void*>(pFunc->flowGraph->head) << "\n"
                    << "    tail=" << reinterpret_cast<const void*>(pFunc->flowGraph->tail) << "\n"
                    << "  }";
            }
        }
        Logger::Instance().Info(oss.str());
        if (m_pCodeTrans != nullptr && pFunc != nullptr) {
            std::ostringstream oss2;
            oss2 << "CC2CodeTransformations available:\n"
                 << "  pCodeTrans=" << reinterpret_cast<const void*>(m_pCodeTrans);
            Logger::Instance().Info(oss2.str());
        }
        if (pFunc != nullptr && pFunc->flowGraph != nullptr) {
            DumpFuncCfgToDot(pFunc, pszFuncName ? pszFuncName : "unknown");
        }
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::PostProcess() {
        Logger::Instance().Info("PostProcess called");
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::RegisterCodeTransformations(CC2CodeTransformations *pCodeTrans) {
        m_pCodeTrans = pCodeTrans;
        if (m_pCodeTrans != nullptr) {
            m_pCodeTrans->Log(LogLevel::LogNone, L"CC2CodeTransformations registered");
        }
        std::ostringstream oss;
        oss << "RegisterCodeTransformations called:\n"
            << "  pCodeTrans=" << reinterpret_cast<const void*>(pCodeTrans);
        Logger::Instance().Info(oss.str());
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::RegisterLinkTransformations(CLinkTransformations *pLinkTrans) {
        std::ostringstream oss;
        oss << "RegisterLinkTransformations called:\n"
            << "  pLinkTrans=" << reinterpret_cast<const void*>(pLinkTrans);
        Logger::Instance().Info(oss.str());
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::RegisterEnclaveSymbol(tagWARBIRD_SYMBOL const &a1, tagWARBIRD_SYMBOL const &a2, tagWARBIRD_SYMBOL const &a3, tagWARBIRD_SYMBOL const &a4) {
        std::ostringstream oss;
        oss << "RegisterEnclaveSymbol called:\n"
            << "  a1=" << FormatSymbol(a1) << "\n"
            << "  a2=" << FormatSymbol(a2) << "\n"
            << "  a3=" << FormatSymbol(a3) << "\n"
            << "  a4=" << FormatSymbol(a4);
        Logger::Instance().Info(oss.str());
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::RegisterSymbol(tagWARBIRD_SYMBOL const &pSymbol) {
        Logger::Instance().Info("RegisterSymbol called:\npSymbol=" + FormatSymbol(pSymbol));
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::RegisterEnumerate(WORD const * const a1, WORD const * const a2, UINT a3) {
        std::ostringstream oss;
        oss << "RegisterEnumerate called:\n"
            << "  a1=" << reinterpret_cast<const void*>(a1) << "\n"
            << "  a2=" << reinterpret_cast<const void*>(a2) << "\n"
            << "  a3=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << a3;
        Logger::Instance().Info(oss.str());
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::RegisterType(tagWARBIRD_TYPE const &pType) {
        std::ostringstream oss;
        oss << "RegisterType called: pType=" << reinterpret_cast<const void*>(&pType);
        Logger::Instance().Info(oss.str());
        return STATUS_SUCCESS;
    }

    NTSTATUS CObfuscator::RegisterTypeField(tagWARBIRD_TYPE_FIELD const &pField) {
        std::ostringstream oss;
        oss << "RegisterTypeField called: pField=" << reinterpret_cast<const void*>(&pField);
        Logger::Instance().Info(oss.str());
        return STATUS_SUCCESS;
    }

    bool CObfuscator::IsEnabled() {
        return true;
    }

    bool CObfuscator::IsMultiThreadingEnabled() {
        Logger::Instance().Info("IsMultiThreadingEnabled called");
        return false;
    }

    bool CObfuscator::IsWarbirdRuntimeModule(void* pModule, PCWSTR pwszModulePath) {
        std::ostringstream oss;
        oss << "IsWarbirdRuntimeModule called:\n"
            << "  pModule=" << pModule << "\n"
            << "  pwszModulePath=" << (pwszModulePath ? Warbird::WstringToUtf8(pwszModulePath) : "null");
        Logger::Instance().Info(oss.str());
        return false;
    }

    bool CObfuscator::IsProtectedSymbol(ULONG a1) {
        std::ostringstream oss;
        oss << "IsProtectedSymbol called:\n"
            << "  a1=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << a1;
        Logger::Instance().Info(oss.str());
        return false;
    }

    DWORD CObfuscator::GetSymbolModuleProtections(LPCSTR pszModuleName) {
        std::ostringstream oss;
        oss << "GetSymbolModuleProtections(LPCSTR) called:\n"
            << "  pszModuleName=" << (pszModuleName ? pszModuleName : "null");
        Logger::Instance().Info(oss.str());
        return 0;
    }

    DWORD CObfuscator::GetSymbolModuleProtections(ULONG a1) {
        std::ostringstream oss;
        oss << "GetSymbolModuleProtections(ULONG) called:\n"
            << "  a1=0x" << std::hex << std::uppercase << std::setw(8) << std::setfill('0') << a1;
        Logger::Instance().Info(oss.str());
        return 0;
    }

} // namespace Warbird
