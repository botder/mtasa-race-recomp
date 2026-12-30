# Copies package\ into the packaged build, but keeps an existing blue.conf: it holds the player's settings.
set(exclude "")
if(EXISTS "${MTA_DIST_DIR}/MTA/blue.conf")
    set(exclude PATTERN blue.conf EXCLUDE)
endif()
file(COPY "${MTA_PACKAGE_DIR}/" DESTINATION "${MTA_DIST_DIR}" ${exclude})
# The editor writes maps and screenshots there without creating the folders.
file(MAKE_DIRECTORY "${MTA_DIST_DIR}/mods/editor/maps" "${MTA_DIST_DIR}/mods/editor/screenshots")
