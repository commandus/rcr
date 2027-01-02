#include "rcr-c.h"
#include "svc/svcImpl.h"
#include "sqlite-helper.h"
#include "utilstring.h"

RcrImpl *svc = nullptr;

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

EXPORT_SHARED_FUNC int DLL_CALL_CONV login(
    char *name, char *password,
    bool* success, uint64_t* version, char **version_name, int *size_version_name
)
{
    std::string retVal;
    rcr::LoginRequest request;
    request.mutable_user()->set_name(name);
    request.mutable_user()->set_password(password);
    rcr::LoginResponse response;
    auto status = svc->login(nullptr, &request, &response);
    if (!status.ok())
        return status.error_code();
    if (success)
        *success = response.success();
    if (version)
        *version = response.version();
    auto sz = response.version_name().size();
    if (size_version_name)
        *size_version_name = static_cast<int> (sz);
    if (version_name) {
        *version_name = new char[sz];
        memcpy(*version_name, response.version_name().c_str(), sz);
    }
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV clogin(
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

EXPORT_SHARED_FUNC int DLL_CALL_CONV getBox(
    uint64_t start,
    uint32_t depth,
    uint64_t offset,
    uint64_t size,
    char **strOut,
    int *sizeOut
)
{
    std::string retVal;
    rcr::BoxRequest request;
    request.set_start(start);
    request.set_depth(depth);
    request.mutable_list()->set_offset(offset);
    request.mutable_list()->set_size(size);
    rcr::BoxResponse response;
    auto status = svc->getBox(nullptr, &request, &response);
    if (!status.ok())
        return status.error_code();
    if (!response.SerializeToString(&retVal))
        return -2;
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV lsUser(
    uint64_t offset,
    uint64_t size,
    char **strOut, int *sizeOut)
{
    std::string retVal;
    rcr::UserRequest request;
    request.mutable_list()->set_offset(offset);
    request.mutable_list()->set_size(size);
    rcr::UserResponse response;
    auto status = svc->lsUser(nullptr, &request, &response);
    if (!status.ok())
        return -1;
    if (!response.SerializeToString(&retVal))
        return -2;
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chUser(
    uint64_t id,
    uint64_t token,
    char *name,
    char *password,
    uint32_t rights, ///< 1- root, 0- ordinal user
    char* operation,
    char **strOut,
    int *sizeOut
)
{
    std::string retVal;
    rcr::UserRequest request;
    request.mutable_value()->set_id(id);
    request.mutable_value()->set_token(token);
    request.mutable_value()->set_name(name);
    request.mutable_value()->set_password(password);
    request.mutable_value()->set_rights(rights);
    request.set_operationsymbol(operation);
    rcr::OperationResponse response;

    auto status = svc->chUser(nullptr, &request, &response);
    if (!status.ok())
        return -1;

    if (!response.SerializeToString(&retVal))
        return -2;
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chGroup(
    uint64_t id,
    char *name,
    char* operation,        ///< +, -, =
    int *resultCode
)
{
    std::string retVal;
    rcr::GroupRequest request;
    request.mutable_value()->set_id(id);
    request.mutable_value()->set_name(name);
    request.set_operationsymbol(operation);
    rcr::OperationResponse response;

    auto status = svc->chGroup(nullptr, &request, &response);
    if (!status.ok())
        return -1;
    if (resultCode)
        *resultCode = response.code();
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV chGroupUser(
    uint64_t id,
    uint64_t group_id,
    uint64_t user_id,
    char* operation,        ///< +, -, =
    int *resultCode
)
{
    std::string retVal;
    rcr::GroupUserRequest request;
    request.mutable_value()->set_id(id);
    request.mutable_value()->set_group_id(group_id);
    request.mutable_value()->set_user_id(user_id);
    request.set_operationsymbol(operation);
    rcr::OperationResponse response;

    auto status = svc->chGroupUser(nullptr, &request, &response);
    if (!status.ok())
        return -1;
    if (resultCode)
        *resultCode = response.code();
    return 0;
}

EXPORT_SHARED_FUNC int DLL_CALL_CONV importExcel(
    char* symbol,
    uint64_t prefix_box,
    bool number_in_filename,
    char *operation,
    char* excel_file_name,
    int *resultCode
)
{
    rcr::ImportExcelRequest request;
    rcr::OperationResponse response;
    request.set_symbol(symbol);
    request.set_prefix_box(prefix_box);
    request.set_number_in_filename(number_in_filename);
    request.set_operation(operation);
    auto f = request.add_file();
    f->set_name(excel_file_name);
    f->set_content(file2string(excel_file_name));
    auto status = svc->importExcel(nullptr, &request, &response);
    if (!status.ok())
        return status.error_code();
    if (resultCode)
        *resultCode = response.code();
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV exportExcel(
    char* query,
    char* symbol,
    char* excel_file_name_prefix,
    int *resultCode
)
{
    rcr::ExportExcelRequest request;
    rcr::ExportExcelResponse response;
    request.set_query(query);
    request.set_symbol_name(symbol);
    auto status = svc->exportExcel(nullptr, &request, &response);
    if (!status.ok())
        return status.error_code();
    for (int i = 0; i < response.file_size(); i++) {
        std::stringstream ss;
        ss << excel_file_name_prefix
            << response.file(i).name()
            << (i + 1) << ".xlsx";
        string2file(ss.str(), response.file(i).content());
    }
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV lsJournal(
    uint64_t box_id,                              ///< filter by box
    uint64_t card_id,                             ///< filter by card
    uint64_t offset,
    uint64_t size,
    char **strOut,
    int *sizeOut
)
{
    std::string retVal;
    rcr::JournalRequest request;
    request.set_box_id(box_id);
    request.set_card_id(card_id);
    request.mutable_list()->set_offset(offset);
    request.mutable_list()->set_size(size);
    rcr::JournalResponse response;

    auto status = svc->lsJournal(nullptr, &request, &response);
    if (!status.ok())
        return -1;
    if (!response.SerializeToString(&retVal))
        return -2;
    *sizeOut = static_cast<int>(retVal.size());
    *strOut = new char[*sizeOut];
    memcpy(*strOut, retVal.data(), *sizeOut);
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV rmSymbolProperty(
    uint64_t id,                              ///< identifier
    uint64_t property_type_id,
    uint64_t symbol_id,
    int *resultCode
)
{
    std::string retVal;
    rcr::SymbolPropertyRequest request;
    request.mutable_symbol_property()->set_id(id);
    request.mutable_symbol_property()->set_property_type_id(property_type_id);
    request.mutable_symbol_property()->set_symbol_id(symbol_id);
    rcr::OperationResponse response;

    auto status = svc->rmSymbolProperty(nullptr, &request, &response);
    if (!status.ok())
        return -1;
    if (resultCode)
        *resultCode = response.code();
    return 0;
}

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV clean(int *resultCode)
{
    std::string retVal;
    rcr::CleanRequest request;
    rcr::OperationResponse response;

    auto status = svc->clean(nullptr, &request, &response);
    if (!status.ok())
        return status.error_code();
    if (resultCode)
        *resultCode = response.code();
    return 0;
}
