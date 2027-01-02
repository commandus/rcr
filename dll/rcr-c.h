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
    char *name,
    char *password,
    bool* success,
    uint64_t* version,
    char **version_name,
    int *size_version_name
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

EXPORT_SHARED_FUNC int DLL_CALL_CONV getDictionaries(
    char **strOut,
    int *sizeOut
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV getSettings(
    char **strOut,
    int *sizeOut
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV setSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chPropertyType(
    uint64_t id,
    char* key,
    char* description,
    char* operation,
    int *resultCode,
    uint64_t *retId
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV getCard(
    uint64_t id,
    char **strOut,
    int *sizeOut
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chCard(
    char *strIn,
    int sizeIn,
    int *resultCode,
    uint64_t *retId
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chBox(
    uint64_t id,            ///< in chBox() reserved for '=' operation when a new box assigned
    uint64_t box_id,
    char* name,
    char* operation,        ///< +, -, =
    int *resultCode,
    uint64_t *retId
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV cardQuery(char *strIn, int sizeIn, char **strOut, int *sizeOut);
EXPORT_SHARED_FUNC int DLL_CALL_CONV getBox(
    uint64_t start,
    uint32_t depth,
    uint64_t offset,
    uint64_t size,
    char **strOut,
    int *sizeOut
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV lsUser(
    uint64_t offset,
    uint64_t size,
    char **strOut,
    int *sizeOut
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV chUser(
    uint64_t id,
    uint64_t token,
    char *name,
    char *password,
    uint32_t rights,        ///< 1- root, 0- ordinal user
    char* operation,        ///< +, -, =
    char **strOut,
    int *sizeOut
);

EXPORT_SHARED_FUNC int DLL_CALL_CONV chGroup(
    uint64_t id,
    char *name,
    char* operation,        ///< +, -, =
    int *resultCode,
    uint64_t *retId
);

EXPORT_SHARED_FUNC int DLL_CALL_CONV chGroupUser(
    uint64_t id,
    uint64_t group_id,
    uint64_t user_id,
    char* operation,        ///< +, -, =
    int *resultCode,
    uint64_t *retId
);

EXPORT_SHARED_FUNC int DLL_CALL_CONV lsJournal(
    uint64_t box_id,                              ///< filter by box
    uint64_t card_id,                             ///< filter by card
    uint64_t offset,
    uint64_t size,
    char **strOut,
    int *sizeOut
);
EXPORT_SHARED_FUNC int DLL_CALL_CONV rmSymbolProperty(
    uint64_t id,                              ///< identifier
    uint64_t property_type_id,
    uint64_t symbol_id,
    int *resultCode
);

#ifdef __cplusplus
}
#endif

#endif //RCR_RCR_C_H
