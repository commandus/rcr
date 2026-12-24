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

EXPORT_SHARED_FUNC int DLL_CALL_CONV login(char *strIn, int sizeIn, char **strOut, int *sizeOut);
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
EXPORT_SHARED_FUNC int DLL_CALL_CONV importExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV exportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV lsJournal(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV rmSymbolProperty(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV clean(char *strIn, int sizeIn, char **strOut, int *sizeOut);

#ifdef __cplusplus
}
#endif

#endif //RCR_RCR_C_H
