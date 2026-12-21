#ifndef RCR_RCR_C_H
#define RCR_RCR_C_H

#include "rcr-loadable.h"

#ifdef __cplusplus
extern "C" {
#endif

EXPORT_SHARED_FUNC int login(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int getDictionaries(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int getSettings(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int setSettings(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int chPropertyType(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int getCard(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int chCard(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int chBox(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int cardQuery(char *strIn, char *strOut);
//
EXPORT_SHARED_FUNC int cardPush(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int getBox(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int lsUser(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int chUser(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int chGroup(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int chGroupUser(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int importExcel(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int exportExcel(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int lsJournal(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int rmSymbolProperty(char *strIn, char *strOut);
EXPORT_SHARED_FUNC int clean(char *strIn, char *strOut);

#ifdef __cplusplus
}
#endif

#endif //RCR_RCR_C_H
