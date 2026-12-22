#ifndef RCR_LOADABLE_H_
#define RCR_LOADABLE_H_

#if defined(_MSC_VER) || defined(__MINGW32__)
#include <WinSock2.h>
#include <Windows.h>
#define dlopen(fileName, opt) LoadLibraryA(fileName)
#define dlclose FreeLibrary
#define dlsym GetProcAddress
#define PLUGIN_FILE_NAME_SUFFIX ".dll"
#define DLL_CALL_CONV __stdcall
#define EXPORT_SHARED_C_FUNC extern "C" __declspec(dllexport)
#define EXPORT_SHARED_FUNC __declspec(dllexport)
#else
typedef void * HINSTANCE;
#include <dlfcn.h>
#include <algorithm>
#define PLUGIN_FILE_NAME_SUFFIX ".so"
#define DLL_CALL_CONV
#define EXPORT_SHARED_C_FUNC extern "C"
#define EXPORT_SHARED_FUNC
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef int*(DLL_CALL_CONV *IntFuncPCharPChar)(char *strIn, char*strOut);
#ifdef __cplusplus
}
#endif

struct RCRIntf {
    IntFuncPCharPChar login;
    IntFuncPCharPChar getDictionaries;
    IntFuncPCharPChar getSettings;
    IntFuncPCharPChar setSettings;
    IntFuncPCharPChar chPropertyType;
    IntFuncPCharPChar getCard;
    IntFuncPCharPChar chCard;
    IntFuncPCharPChar chBox;
    IntFuncPCharPChar cardQuery;
    // IntFuncPCharPChar cardPush;
    IntFuncPCharPChar getBox;
    IntFuncPCharPChar lsUser;
    IntFuncPCharPChar chUser;
    IntFuncPCharPChar chGroup;
    IntFuncPCharPChar chGroupUser;
    IntFuncPCharPChar importExcel;
    IntFuncPCharPChar exportExcel;
    IntFuncPCharPChar lsJournal;
    IntFuncPCharPChar rmSymbolProperty;
    IntFuncPCharPChar clean;

#ifdef __cplusplus
    RCRIntf();
#endif
};

#ifdef __cplusplus

#include <string>

/**
 * Interface class to load RCR service from loadable modules (shared libraries)
 */
class RcrLoadable: public RCRIntf {
private:
    HINSTANCE handleSvc;
    std::string fileName;
    int load(
        const std::string &fileName
    );
    void unload();
public:
    explicit RcrLoadable(
        const std::string &fileName
    );
    RcrLoadable(const RcrLoadable &value);
    ~RcrLoadable();
};
#endif

#endif
