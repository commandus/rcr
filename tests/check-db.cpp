/**
 */
#include <iostream>
#include "absl/log/globals.h"
#include "absl/log/initialize.h"

#include "svc/svcImpl.h"
#include "StockOperation.h"

int main(
    int argc,
    char *argv[]
)
{
    setlocale(LC_CTYPE, ".UTF8");
#ifdef _MSC_VER
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    absl::InitializeLog();
    absl::SetMinLogLevel(absl::LogSeverityAtLeast::kFatal);

    ServiceConfig config;
    config.sqliteDbName = "rcr.db";
    config.dontCheckCredentials = true;
    
    RcrImpl service(&config);
    ServerContext ctx;

    rcr::DictionariesRequest dictReq;
    rcr::DictionariesResponse dictResp;
    grpc::Status status = service.getDictionaries(&ctx, &dictReq, &dictResp);
    if (!status.ok())
        return -1;
    for (auto s : dictResp.symbol()) {
        std::cout << s.sym() << "\t" << s.description() << "\n";
    }

    rcr::ChBoxRequest chBoxReq;
    *chBoxReq.mutable_operationsymbol() = '+';

    std::string boxIdString = "1-2-3-4";
    uint64_t boxId;
    StockOperation::parseBoxes(boxId, boxIdString, 0, boxIdString.size());

    chBoxReq.mutable_value()->set_box_id(boxId);
    *chBoxReq.mutable_value()->mutable_name() = "Test box";
    rcr::OperationResponse chBoxResp;
    service.chBox(&ctx, &chBoxReq, &chBoxResp);

    rcr::BoxRequest bReq = rcr::BoxRequest();
    uint64_t minBox = 0;
    bReq.set_start(boxId);
    bReq.set_depth(4);
    bReq.mutable_list()->set_offset(0);
    bReq.mutable_list()->set_size(10);
    rcr::BoxResponse bResp;
    service.getBox(&ctx, &bReq, &bResp);
    for (auto box :bResp.box()) {
        std::cout << StockOperation::boxes2string(box.box_id())
            << '\t' << box.name()
            << std::endl;
    }
    return 0;
}
