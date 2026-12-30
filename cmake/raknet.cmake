# RakNet sources of both net.dll builds. Their sorted order sets the link order.
file(GLOB RAKNET_SOURCES CONFIGURE_DEPENDS "${TP}/raknet/*.cpp")
list(SORT RAKNET_SOURCES CASE INSENSITIVE)
