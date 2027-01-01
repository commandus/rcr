#ifndef RCR_RCR_C_H
#define RCR_RCR_C_H

#include "rcr-loadable.h"

#ifdef __cplusplus
extern "C" {
#endif

EXPORT_SHARED_FUNC bool DLL_CALL_CONV sqliteDbExists(char* dbName);
EXPORT_SHARED_FUNC bool DLL_CALL_CONV createDb(char* dbName, int locale); ///< 0- international, 1- Russian

EXPORT_SHARED_FUNC int DLL_CALL_CONV initSqlite3(char *dbName, bool dontCheckCredentials, bool forceJson, int verbosity);
EXPORT_SHARED_FUNC void DLL_CALL_CONV done();
EXPORT_SHARED_FUNC void DLL_CALL_CONV freeBuffer(char* strOut);

EXPORT_SHARED_FUNC int DLL_CALL_CONV login(
    char *name, char *password,
    bool* success, uint64_t* version, char **version_name, int *size_version_name
);

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV clean(
    int *resultCode
);

EXPORT_SHARED_FUNC int DLL_CALL_CONV importExcel(
    char* symbol,
    uint64_t prefix_box,
    bool number_in_filename,
    char *operation,
    char* excel_file_name,
    int *resultCode
);

EXPORT_SHARED_FUNC int DLL_CALL_CONV exportExcel(
    char* query,
    char* symbol,
    char* excel_file_name_prefix,
    int *resultCode
);

// EXPORT_SHARED_FUNC int DLL_CALL_CONV clogin(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV getDictionaries(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV getSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV setSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chPropertyType(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV getCard(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chCard(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chBox(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cardQuery(char *strIn, int sizeIn, char **strOut, int *sizeOut);
// EXPORT_SHARED_FUNC int DLL_CALL_CONV cardPush(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV getBox(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV lsUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chGroup(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chGroupUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
// EXPORT_SHARED_FUNC int DLL_CALL_CONV cimportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
// EXPORT_SHARED_FUNC int DLL_CALL_CONV cexportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV lsJournal(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV rmSymbolProperty(char *strIn, int sizeIn, char **strOut, int *sizeOut);
// EXPORT_SHARED_FUNC int DLL_CALL_CONV cclean(char *strIn, int sizeIn, char **strOut, int *sizeOut);

#ifdef __cplusplus
}
#endif

#endif //RCR_RCR_C_H
