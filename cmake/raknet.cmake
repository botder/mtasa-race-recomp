# RakNet sources of both net.dll builds, in the order of build-help/net.sh.
file(GLOB RAKNET_SOURCES CONFIGURE_DEPENDS "${SRC}/ServerNetwork/raknet/*.cpp")
list(SORT RAKNET_SOURCES CASE INSENSITIVE)
