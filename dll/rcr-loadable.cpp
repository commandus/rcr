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
    "cardPush",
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
        login = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[0]);
        getDictionaries = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[1]);
        getSettings = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[2]);
        setSettings = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[3]);
        chPropertyType = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[4]);
        getCard = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[5]);
        chCard = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[6]);
        chBox = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[7]);
        cardQuery = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[8]);
        //
        cardPush = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[9]);
        getBox = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[10]);
        lsUser = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[11]);
        chUser = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[12]);
        chGroup = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[13]);
        chGroupUser = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[14]);
        importExcel = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[15]);
        exportExcel = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[16]);
        lsJournal = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[17]);
        rmSymbolProperty = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[18]);
        clean = (FIntPСharPchar) dlsym(handleSvc, FUNC_NAMES[19]);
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
    //
    cardPush = nullptr;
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
    getCard(nullptr), chCard(nullptr), chBox(nullptr), cardQuery(nullptr), cardPush(nullptr), getBox(nullptr),
    lsUser(nullptr), chUser(nullptr), chGroup(nullptr), chGroupUser(nullptr), importExcel(nullptr), exportExcel(nullptr),
    lsJournal(nullptr), rmSymbolProperty(nullptr), clean(nullptr)
{

}
