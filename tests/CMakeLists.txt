project("rcr-test" VERSION ${VERSION_INFO})

set(CMAKE_CXX_STANDARD 17)

add_executable(check-db
	check-db.cpp
	../svc/svcImpl.cpp
	../svc/svcconfig.cpp
	../svc/login-plugin.cpp
	../sqlite-helper.cpp
	../svc/passphrase.cpp
	../DatabaseList.cpp
	${GEN_SRC}
	../${SVC_EXTRA_SRC}
	../gen/odb-views-odb.cxx
)
target_link_libraries(check-db PRIVATE rcr
	${BACKEND_DB_LIB} ${OS_SPECIFIC_LIBS} ${TOUPPER_LIBS} ${ODB_LIBODB_LIBRARIES} ${ODB_SQLITE_LIBRARIES}
	gRPC::grpc++ protobuf::libprotobuf ${XLSX_LIBS}	${SSL_LIBS} ${SVC_EXTRA_LIB}
)
target_include_directories(check-db PRIVATE ${BACKEND_DB_INC} ${Protobuf_INCLUDE_DIRS} ${ODB_LIBODB_INCLUDE_DIRS})
target_compile_definitions(check-db PRIVATE -DENABLE_SQLITE ${DEFS})

include(CTestTestfile.cmake)
