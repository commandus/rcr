/**
 */
#include <iostream>
#include "absl/log/globals.h"
#include "absl/log/initialize.h"

#include "svc/svcImpl.h"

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
    config.verbosity = 0;
    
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

    rcr::BoxRequest bReq = rcr::BoxRequest();
    rcr::BoxResponse bResp;
    service.getBox(&ctx, &bReq, &bResp);

    return 0;
}
