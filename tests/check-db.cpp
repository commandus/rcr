/**
 */
#include <iostream>
#include <cassert>
#include "svc/svcImpl.h"

int main(
    int argc,
    char *argv[]
)
{
    ServiceConfig config;
    config.sqliteDbName = "rcr.db";
    auto service = new RcrImpl(&config);
    rcr::BoxRequest bReq = rcr::BoxRequest();
    rcr::BoxResponse bResp;
    service->getBox(nullptr, &bReq, &bResp);
    delete service;
    return 0;
}
