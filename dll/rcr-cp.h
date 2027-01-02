#ifndef RCR_RCR_C_H
#define RCR_RCR_C_H

#include "rcr-loadable.h"

#ifdef __cplusplus
extern "C" {
#endif

EXPORT_SHARED_FUNC int DLL_CALL_CONV clogin(char *strIn, int sizeIn, char **strOut, int *sizeOut);
// EXPORT_SHARED_FUNC int DLL_CALL_CONV ccardPush(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cimportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cexportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cclean(char *strIn, int sizeIn, char **strOut, int *sizeOut);

EXPORT_SHARED_FUNC int DLL_CALL_CONV cgetDictionaries(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cgetSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV csetSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cchPropertyType(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cgetCard(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cchCard(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cchBox(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV ccardQuery(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cgetBox(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV clsUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cchUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cchGroup(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cchGroupUser(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV clsJournal(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV crmSymbolProperty(char *strIn, int sizeIn, char **strOut, int *sizeOut);

#ifdef __cplusplus
}
#endif

#endif //RCR_RCR_C_H
