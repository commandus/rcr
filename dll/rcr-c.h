#ifndef RCR_RCR_C_H
#define RCR_RCR_C_H

#include "rcr-loadable.h"

#ifdef __cplusplus
extern "C" {
#endif

EXPORT_SHARED_FUNC bool sqliteDbExists(char* dbName);
EXPORT_SHARED_FUNC bool createDb(char* dbName, int locale); ///< 0- international, 1- Russian

EXPORT_SHARED_FUNC int initSqlite3(char *dbName, bool dontCheckCredentials, bool forceJson, int verbosity);
EXPORT_SHARED_FUNC void done();
EXPORT_SHARED_FUNC void freeBuffer(char* strOut);

EXPORT_SHARED_FUNC int login(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int getDictionaries(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int getSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int setSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int chPropertyType(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int getCard(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int chCard(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int chBox(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int cardQuery(char *strIn, int sizeIn, char **strOut, int *sizeOut);
// EXPORT_SHARED_FUNC int cardPush(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int getBox(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int lsUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int chUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int chGroup(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int chGroupUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int importExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int exportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int lsJournal(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int rmSymbolProperty(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int clean(char *strIn, int sizeIn, char **strOut, int *sizeOut);

#ifdef __cplusplus
}
#endif

#endif //RCR_RCR_C_H
