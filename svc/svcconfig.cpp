/*
 * svcconfig.cpp
 */

#include "svcconfig.h"

#ifdef ENABLE_SQLITE
#endif

#ifdef ENABLE_PG
#include <odb/pgsql/database.hxx>

/**
 * Establish configured database connection
 */
static PGconn *dbconnect(
    struct ServiceConfig *config
)
{
	if ((config->dbconn) && (strlen(config->dbconn)))
		return PQconnectdb(config->dbconn);
	else
		return PQsetdbLogin(config->dbhost, config->dbport, config->dboptionsfile,
			NULL, config->dbname, config->dbuser, config->dbpassword);
}

#endif

ServiceConfig::ServiceConfig()
    : daemonize(false), verbosity(0), address("0.0.0.0"), port(50051),
#ifdef ENABLE_PG
    dbconn(nullptr),
    dbhost(nullptr),
    dbport(nullptr),
    dboptionsfile(nullptr),
    dbname(nullptr),
    dbuser(nullptr),
    dbpassword(nullptr),
    dbsocket(nullptr),
    dbcharset(nullptr),
    dbclientflags(0),
#endif
    sslOn(false), dontCheckCredentials(false), httpJsonOn(false),
    httpJsonPort(8050)
{
}
