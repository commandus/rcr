#ifndef RCR_LOADABLE_H_
#define RCR_LOADABLE_H_

#if defined(_MSC_VER) || defined(__MINGW32__)
#include <WinSock2.h>
#include <Windows.h>
#define dlopen(fileName, opt) LoadLibraryA(fileName)
#define dlclose FreeLibrary
#define dlsym GetProcAddress
#define PLUGIN_FILE_NAME_SUFFIX ".dll"
#define EXPORT_SHARED_C_FUNC extern "C" __declspec(dllexport)
#define EXPORT_SHARED_FUNC __declspec(dllexport)
#else
typedef void * HINSTANCE;
#include <dlfcn.h>
#include <algorithm>
#define PLUGIN_FILE_NAME_SUFFIX ".so"
#define EXPORT_SHARED_C_FUNC extern "C"
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef int*(*FIntPСharPchar)(char *strIn, char*strOut);
#ifdef __cplusplus
}
#endif

struct RCRIntf {
    FIntPСharPchar login;
    FIntPСharPchar getDictionaries;
    FIntPСharPchar getSettings;
    FIntPСharPchar setSettings;
    FIntPСharPchar chPropertyType;
    FIntPСharPchar getCard;
    FIntPСharPchar chCard;
    FIntPСharPchar chBox;
    FIntPСharPchar cardQuery;
    //
    FIntPСharPchar cardPush;
    FIntPСharPchar getBox;
    FIntPСharPchar lsUser;
    FIntPСharPchar chUser;
    FIntPСharPchar chGroup;
    FIntPСharPchar chGroupUser;
    FIntPСharPchar importExcel;
    FIntPСharPchar exportExcel;
    FIntPСharPchar lsJournal;
    FIntPСharPchar rmSymbolProperty;
    FIntPСharPchar clean;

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
