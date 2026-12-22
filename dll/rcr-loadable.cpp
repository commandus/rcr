#include "rcr-loadable.h"
#include "file-helper.h"

#define PLUGIN_FILE_NAME_PREFIX "lib"

#ifdef ENABLE_DEBUG
#include <iostream>
#include <cstring>
#endif

static const char *FUNC_NAMES[] = {
    "login",
    "getDictionaries",
    "getSettings",
    "setSettings",
    "chPropertyType",
    "getCard",
    "chCard",
    "chBox",
    "cardQuery",
    //
    "cardPush", // reserved
    "getBox",
    "lsUser",
    "chUser",
    "chGroup",
    "chGroupUser",
    "importExcel",
    "exportExcel",
    "lsJournal",
    "rmSymbolProperty",
    "clean"
};

int RcrLoadable::load(
    const std::string &fileName
)
{
    if (fileName.empty())
        return -1;
    std::string fn(fileName);
    if (!file::fileExists(fn)) {
        if (fn.rfind(PLUGIN_FILE_NAME_SUFFIX) == std::string::npos) {
            fn += PLUGIN_FILE_NAME_SUFFIX;
        }
        if (!file::fileExists(fn)) {
            if (fn.find(PLUGIN_FILE_NAME_PREFIX) == std::string::npos) {
                fn = PLUGIN_FILE_NAME_PREFIX + fn;
            }
        }
    }
    fn = file::expandFileName(fn);

    handleSvc = dlopen(fn.c_str(), RTLD_LAZY);
    if (handleSvc) {
        login = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[0]);
        getDictionaries = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[1]);
        getSettings = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[2]);
        setSettings = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[3]);
        chPropertyType = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[4]);
        getCard = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[5]);
        chCard = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[6]);
        chBox = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[7]);
        cardQuery = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[8]);
        // cardPush = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[9]);
        getBox = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[10]);
        lsUser = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[11]);
        chUser = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[12]);
        chGroup = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[13]);
        chGroupUser = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[14]);
        importExcel = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[15]);
        exportExcel = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[16]);
        lsJournal = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[17]);
        rmSymbolProperty = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[18]);
        clean = (IntFuncPCharPChar) dlsym(handleSvc, FUNC_NAMES[19]);
        return 0;
    }
    return -2;
}

void RcrLoadable::unload()
{
    login = nullptr;
    getDictionaries = nullptr;
    getSettings = nullptr;
    setSettings = nullptr;
    chPropertyType = nullptr;
    getCard = nullptr;
    chCard = nullptr;
    chBox = nullptr;
    cardQuery = nullptr;
    // cardPush = nullptr;
    getBox = nullptr;
    lsUser = nullptr;
    chUser = nullptr;
    chGroup = nullptr;
    chGroupUser = nullptr;
    importExcel = nullptr;
    exportExcel = nullptr;
    lsJournal = nullptr;
    rmSymbolProperty = nullptr;
    clean = nullptr;
    if (handleSvc) {
        dlclose(handleSvc);
        handleSvc = nullptr;
    }
}

RcrLoadable::RcrLoadable(
    const std::string &libFileName
)
	: RCRIntf(), handleSvc(nullptr), fileName(libFileName)
{
    load(fileName);
}

RcrLoadable::RcrLoadable(
    const RcrLoadable &value
)
    : RCRIntf(), handleSvc(nullptr), fileName(value.fileName)
{
    load(fileName);
}


RcrLoadable::~RcrLoadable()
{
    unload();
}

RCRIntf::RCRIntf()
    : login(nullptr), getDictionaries(nullptr), getSettings(nullptr), setSettings(nullptr), chPropertyType(nullptr),
    getCard(nullptr), chCard(nullptr), chBox(nullptr), cardQuery(nullptr),
//  cardPush(nullptr),
    getBox(nullptr), lsUser(nullptr), chUser(nullptr), chGroup(nullptr), chGroupUser(nullptr), importExcel(nullptr),
    exportExcel(nullptr), lsJournal(nullptr), rmSymbolProperty(nullptr), clean(nullptr)
{

}
