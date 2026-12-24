#include "rcr-c.h"
#include "svc/svcImpl.h"
#include "sqlite-helper.h"

static RcrImpl *svc = nullptr;
static bool jsonNoProto = false;
static google::protobuf::util::JsonParseOptions jsonParseOptions;
static google::protobuf::util::JsonPrintOptions jsonPrintOptions;

EXPORT_SHARED_C_FUNC bool DLL_CALL_CONV sqliteDbExists(
    char* dbName
)
{
    return dbExists(dbName);
}

/**
 *
 * @param dbName Sqlite3 database file name
 * @param locale 0- international, 1- Russian
 * @return true if success
 */
EXPORT_SHARED_C_FUNC bool DLL_CALL_CONV createDb(
    char* dbName,
    int locale
)
{
    return sqliteCreateSchemaIfExists(dbName, (MEASURE_LOCALE) locale);
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV initSqlite3(
    char *dbName,
    bool dontCheckCredentials,
    bool forceJson,
    int verbosity
)
{
    jsonParseOptions.ignore_unknown_fields = true;
    jsonPrintOptions.add_whitespace = true;
#if(PROTOBUF_VERSION < PROTO_WITH_PRIMITIVE_FLAG_VERSION)
    jsonPrintOptions.always_print_primitive_fields = true;
#else
    jsonPrintOptions.always_print_fields_with_no_presence = true;
#endif
    jsonPrintOptions.preserve_proto_field_names = true;

    ServiceConfig config;
    config.sqliteDbName = dbName;
    config.verbosity = verbosity;
    config.dontCheckCredentials = dontCheckCredentials;
    jsonNoProto = forceJson;
    svc = new RcrImpl(&config);
    return svc ? 0 : -1;
}

EXPORT_SHARED_C_FUNC void DLL_CALL_CONV done()
{
    if (svc) {
        delete svc;
        svc = nullptr;
    }
}

EXPORT_SHARED_C_FUNC void DLL_CALL_CONV freeBuffer(char* str) {
    delete[] str;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV login(
    char *strIn,
    int sizeIn,
    char **strOut,
    int *sizeOut
)
{
    std::string retVal;
    rcr::LoginRequest request;
    rcr::LoginResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->login(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->login(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV getDictionaries(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::DictionariesRequest request;
    rcr::DictionariesResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->getDictionaries(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->getDictionaries(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV getSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::Settings request;
    rcr::Settings response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->getSettings(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->getSettings(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV setSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::SettingsRequest request;
    rcr::Settings response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->setSettings(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->setSettings(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chPropertyType(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::ChPropertyTypeRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->chPropertyType(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->chPropertyType(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV getCard(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::GetItemRequest request;
    rcr::CardNPropetiesPackages response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->getCard(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->getCard(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chCard(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::ChCardRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->chCard(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->chCard(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chBox(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::ChBoxRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->chBox(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->chBox(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cardQuery(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::CardQueryRequest request;
    rcr::CardQueryResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->cardQuery(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->cardQuery(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

/*
EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cardPush(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::CardQueryRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->cardPush(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->cardPush(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}
*/

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV getBox(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::BoxRequest request;
    rcr::BoxResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->getBox(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->getBox(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV lsUser(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::UserRequest request;
    rcr::UserResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->lsUser(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->lsUser(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chUser(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::UserRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->chUser(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->chUser(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chGroup(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::GroupRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->chGroup(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->chGroup(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chGroupUser(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::GroupUserRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->chGroupUser(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->chGroupUser(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV importExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::ImportExcelRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->importExcel(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->importExcel(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV exportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::ExportExcelRequest request;
    rcr::ExportExcelResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->exportExcel(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->exportExcel(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV lsJournal(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::JournalRequest request;
    rcr::JournalResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->lsJournal(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->lsJournal(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV rmSymbolProperty(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::SymbolPropertyRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->rmSymbolProperty(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->rmSymbolProperty(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV clean(char *strIn, int sizeIn, char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::CleanRequest request;
    rcr::OperationResponse response;

    if (jsonNoProto) {
        auto status = google::protobuf::util::JsonStringToMessage(strIn, &request, jsonParseOptions);
        if (!status.ok())
            return -1;
        svc->clean(nullptr, &request, &response);
        status = google::protobuf::util::MessageToJsonString(response, &retVal, jsonPrintOptions);
        if (!status.ok())
            return -2;
    } else {
        if (!request.ParseFromArray(strIn, sizeIn))
            return -1;
        svc->clean(nullptr, &request, &response);
        if (!response.SerializeToString(&retVal))
            return -2;
    }
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

