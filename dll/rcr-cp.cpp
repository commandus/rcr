#include "rcr-cp.h"
#include "svc/svcImpl.h"
#include "utilstring.h"

extern RcrImpl *svc;
static bool jsonNoProto = false;
static google::protobuf::util::JsonParseOptions jsonParseOptions;
static google::protobuf::util::JsonPrintOptions jsonPrintOptions;

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cgetDictionaries(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cgetSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV csetSettings(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cchPropertyType(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cgetCard(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cchCard(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cchBox(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV ccardQuery(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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
EXPORT_SHARED_C_FUNC int DLL_CALL_CONV dcardPush(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cgetBox(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV clsUser(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cchUser(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cchGroup(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cchGroupUser(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cimportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cexportExcel(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV clsJournal(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV crmSymbolProperty(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

EXPORT_SHARED_C_FUNC int DLL_CALL_CONV cclean(char *strIn, int sizeIn, char **strOut, int *sizeOut)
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

