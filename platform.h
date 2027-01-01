#ifdef _MSC_VER
#define SWAP_BYTES_2(x) htons(x)
#define SWAP_BYTES_4(x) htonl(x)
#define SWAP_BYTES_8(x) htonll(x)
#else
#define SWAP_BYTES_2(x) be16toh(x)
#define SWAP_BYTES_4(x) be32toh(x)
#define SWAP_BYTES_8(x) be64toh(x)
#endif

#include <google/protobuf/stubs/common.h>
#if defined(PROTOBUF_VERSION)
#define CURRENT_PROTO_VER PROTOBUF_VERSION
#elif defined(GOOGLE_PROTOBUF_VERSION)
#define CURRENT_PROTO_VER GOOGLE_PROTOBUF_VERSION
#else
#define CURRENT_PROTO_VER 0
#endif
