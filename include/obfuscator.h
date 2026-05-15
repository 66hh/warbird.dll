#ifndef WARBIRD_OBFUSCATOR_H
#define WARBIRD_OBFUSCATOR_H

#include <windows.h>
#include <ntstatus.h>

namespace Warbird {

    enum Phase {
        // TODO
    };

    enum LogLevel {
        LogNone  = 0,
        LogError = 1
    };

    enum SymbolType {
        // TODO
    };

    struct tagARC;
    struct tagBLOCK;

    struct tagLOOP {};
    struct tagSYMBOL {};

    struct tagARC {
        union {
            tagARC *nextSucc;
            tagARC *nextFreeEdge;
        };
        tagARC *nextPred;
        tagBLOCK *source;
        tagBLOCK *sink;
        DWORD flags;
        LONGLONG count;
        BYTE known;
        DWORD arcNum;
    };

    struct tagBLOCK {
        union {
            tagBLOCK *next;
            tagBLOCK *nextFreeNode;
        };
        tagBLOCK *prev;
        tagARC *predList;
        tagARC *succList;
        union {
            tagBLOCK *nextDFO;
            tagBLOCK *nextStack;
        };
        union {
            tagBLOCK *nextRDFO;
            tagARC *nextEdge;
        };
        DWORD flags;
        // TODO
    };

    struct tagFLOWGRAPH {
        tagBLOCK *head;
        tagBLOCK *tail;
        tagBLOCK *dfoHead;
        tagBLOCK *rdfoHead;
        DWORD memPool;
        size_t nodeSize;
        size_t edgeSize;
        tagBLOCK *freeNodes;
        tagARC *freeEdges;
        DWORD nodeCount;
        DWORD edgeCount;
        DWORD freeNodeCount;
        DWORD freeEdgeCount;
    };

    struct tagFUNC {
        tagSYMBOL *entry;
        tagSYMBOL *implicitParam;
        tagFLOWGRAPH *flowGraph;
        tagLOOP *ploop;
        // TODO
    };

    struct tagWARBIRD_SYMBOL {
        LPCSTR SymbolName;
        PCWSTR SourcePath;
        PCWSTR ObjectPath;
        DWORD Unk1;
        DWORD Unk2;
        DWORD Attrib;
        DWORD Segment;
        tagSYMBOL *Symbol;
        DWORD Unk3;
        DWORD ModuleSymbolKey;
        DWORD SymbolKey;
    };

    struct tagWARBIRD_TYPE {};
    struct tagWARBIRD_TYPE_FIELD {};
    struct tagWARBIRD_BLOCK {};
    struct tagWARBIRD_INSTRUCTION {};
    struct tagWARBIRD_PARAMETER {};
    struct tagSYMBOL_REFERENCE {};
    class CLinkTransformations {};

    class CC2CodeTransformations {
    public:
        virtual ULONG GetFunctionInstructionCount(void* a1);
        virtual ULONG GetFunctionBlockCount(void* a1);
        virtual NTSTATUS Log(LogLevel a1, PCWSTR a2);
        virtual NTSTATUS FindSymbolReference(LPCSTR a1, tagWARBIRD_SYMBOL& a2);
        virtual NTSTATUS GetSymbolInformation(ULONG a1, tagWARBIRD_SYMBOL* a2);
        virtual NTSTATUS GetSymbolSectionID(void* a1, LONG* a2);
        virtual ULONG GetSymbolTypeID(LPCSTR a1, void* a2);
        virtual NTSTATUS ExpandSymbolDataSize(LPCSTR a1, void* a2, ULONG a3);
        virtual NTSTATUS SetSymbolAttributes(LPCSTR a1, void* a2, ULONG a3);
        virtual NTSTATUS SetFunctionAttributes(LPCSTR a1, void* a2, ULONG a3, ULONG a4);
        virtual NTSTATUS SetFunctionProtectionLevel(LPCSTR a1, void* a2, ULONG a3);
        virtual ULONG GetFunctionProtectionLevel(LPCSTR a1, void* a2);
        virtual NTSTATUS GetFunctionBaseSegmentName(void* a1, LPCSTR* a2);
        virtual NTSTATUS CreateGlobal(LPCSTR a1, LPCSTR a2, SymbolType a3, ULONG a4, ULONG a5, ULONG a6, int a7, ULONG* a8, void** a9);
        virtual NTSTATUS CreateBaseSegment(LPCSTR a1, ULONG a2, ULONG a3, tagWARBIRD_SYMBOL& a4);
        virtual NTSTATUS CreateSegment(void* a1, LPCSTR a2, ULONG a3, ULONG a4, int a5, void** a6);
        virtual NTSTATUS AssignSegmentForSymbol(void* a1, void* a2);
        virtual NTSTATUS SetImageBaseSymbol(void* a1);
        virtual NTSTATUS AllocateSegmentForGlobalVariable(void* a1, SymbolType a2, LPCSTR a3, ULONG a4, ULONG a5);
        virtual NTSTATUS DuplicateSymbolForProxy(void* a1, LPCSTR a2, LPCSTR a3, ULONG a4, ULONG a5, ULONG* a6);
        virtual NTSTATUS CheckLiveSymbol(LPCSTR a1, int* a2);
        virtual ULONG GetFunctionAttributes(void* a1);
        virtual int DoesAssemblyReferenceExternalSymbols(void* a1);
        virtual ULONG ContainsInstruction(LPCSTR a1, void* a2, ULONG a3);
        virtual ULONG GetFunctionSize(LPCSTR a1, void* a2);
        virtual ULONG GetFunctionStackSize(LPCSTR a1, void* a2, int* a3);
        virtual ULONG GetImageBaseFixupOffset(LPCSTR a1, void* a2);
        virtual NTSTATUS CountSymbolReferences(LPCSTR a1, void* a2, tagSYMBOL_REFERENCE* a3, ULONG a4);
        virtual void* GetFirstFunctionBlock(void* a1, tagWARBIRD_BLOCK& a2);
        virtual void* GetNextFunctionBlock(void* a1, tagWARBIRD_BLOCK& a2);
        virtual void* GetFirstFunctionInstruction(void* a1, ULONG a2, ULONG a3, tagWARBIRD_INSTRUCTION& a4, void** a5);
        virtual void* GetNextFunctionInstruction(void* a1, ULONG a2, ULONG a3, tagWARBIRD_INSTRUCTION& a4, void** a5);
        virtual void* FindPreviousSegmentTransitionRuntime(void* a1, void* a2, ULONG* a3, ULONG* a4, void** a5);
        virtual void* RemoveUnusedSegmentTransitionInstructions(void* a1, ULONG a2);
        virtual NTSTATUS BuildFlowGraph(LPCSTR a1, void* a2);
        virtual LPCSTR MakeLabelGlobal(void* a1, ULONG* a2, ULONG* a3);
        virtual NTSTATUS ExpandSwitches(LPCSTR a1, void* a2);
        virtual NTSTATUS MakeSingleReturn(LPCSTR a1, void* a2);
        virtual NTSTATUS InsertFunctionCall(LPCSTR a1, void* a2, tagWARBIRD_PARAMETER* a3, ULONG a4, int a5, void* a6);
        virtual NTSTATUS MakeBlockSegmentStart(void* a1, LPCSTR a2, ULONG a3, ULONG a4, ULONG* a5, ULONG* a6, ULONG* a7);
        virtual NTSTATUS ReplaceDirectCall(void* a1, void* a2, void* a3, tagWARBIRD_PARAMETER* a4, ULONG a5);
        virtual NTSTATUS PopulateVMWrapper(void* a1, void* a2, void* a3);
        virtual NTSTATUS PopulateVMWrapperProEpi(LPCSTR a1, void* a2);
        virtual NTSTATUS ReplaceConditionalBranch(void* a1, void* a2, void* a3, tagWARBIRD_PARAMETER* a4, ULONG a5);
        virtual NTSTATUS ReplaceUnconditionalBranch(void* a1, void* a2, void* a3, tagWARBIRD_PARAMETER* a4, ULONG a5);
        virtual NTSTATUS InsertFallThrough(void* a1, void* a2, void* a3, tagWARBIRD_PARAMETER* a4, ULONG a5);
        virtual NTSTATUS PopulateProxyFunction(LPCSTR a1, void* a2, void* a3);
        virtual NTSTATUS MakeAbsolutePreLower(LPCSTR a1, void* a2);
        virtual NTSTATUS MakeAbsolutePostLower(LPCSTR a1, void* a2, Phase a3);
        virtual NTSTATUS AddFunctionToICFExclude(LPCSTR a1, void* a2);
        virtual void PrintFunction(LPCSTR a1, LPCSTR a2, void* a3);
        virtual void PrintBlock(void* a1, ULONG a2);
    };

    class CObfuscator {
    public:
        static CObfuscator* GetInstance();

        virtual void SetMachineType(WORD wMachineType);
        virtual NTSTATUS TransformFunction(Phase ePhase, LPCSTR pszFuncName, ULONG dwFuncKey, tagFUNC* pFunc);
        virtual NTSTATUS PostProcess();
        virtual NTSTATUS RegisterCodeTransformations(CC2CodeTransformations* pCodeTrans);
        virtual NTSTATUS RegisterLinkTransformations(CLinkTransformations* pLinkTrans);
        virtual NTSTATUS RegisterEnclaveSymbol(tagWARBIRD_SYMBOL const& a1, tagWARBIRD_SYMBOL const& a2, tagWARBIRD_SYMBOL const& a3, tagWARBIRD_SYMBOL const& a4);
        virtual NTSTATUS RegisterSymbol(tagWARBIRD_SYMBOL const& pSymbol);
        virtual NTSTATUS RegisterEnumerate(WORD const* const a1, WORD const* const a2, UINT a3);
        virtual NTSTATUS RegisterType(tagWARBIRD_TYPE const& pType);
        virtual NTSTATUS RegisterTypeField(tagWARBIRD_TYPE_FIELD const& pField);
        virtual bool IsEnabled();
        virtual bool IsMultiThreadingEnabled();
        virtual bool IsWarbirdRuntimeModule(void* pModule, PCWSTR pwszModulePath);
        virtual bool IsProtectedSymbol(ULONG a1);
        virtual DWORD GetSymbolModuleProtections(LPCSTR pszModuleName);
        virtual DWORD GetSymbolModuleProtections(ULONG a1);

        CC2CodeTransformations* m_pCodeTrans = nullptr;

    protected:
        CObfuscator() = default;
        virtual ~CObfuscator() = default;
    };

} // namespace Warbird

#endif // WARBIRD_OBFUSCATOR_H
