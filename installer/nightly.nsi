; Installer for MTA:Race. Build the project first, then run:
;   makensis installer\nightly.nsi
;
; Options (relative paths are relative to this directory):
;   /DNO_SERVER            client only
;   /DNO_CLIENT            server only
;   /DPRODUCT_VERSION=...
;   /DFILES_ROOT=...       packaged build, default ..\build\dist
;   /DPACKAGE_ROOT=...     default settings and maps, default ..\package
;   /DINSTALL_OUTPUT=...   installer to create

!include LogicLib.nsh
!include MUI2.nsh
!include FileFunc.nsh

!ifndef NO_CLIENT
!define CLIENT_SETUP
!endif
!ifndef NO_SERVER
!define INCLUDE_SERVER
!endif

!ifndef PRODUCT_VERSION
!define PRODUCT_VERSION "v1.0"
!endif
; FILES_ROOT holds the build output. Data that a local run may have changed comes from PACKAGE_ROOT.
!ifndef FILES_ROOT
!define FILES_ROOT "..\build\dist"
!endif
!ifndef PACKAGE_ROOT
!define PACKAGE_ROOT "..\package"
!endif
!define SERVER_FILES_ROOT "${FILES_ROOT}\server"

; Overridable so the installer can be tried out without admin rights or touching the real settings.
!ifndef EXECUTION_LEVEL
!define EXECUTION_LEVEL admin
!endif
!ifndef SHELL_CONTEXT
!define SHELL_CONTEXT all
!endif
!ifndef REG_ROOT
!define REG_ROOT HKLM
!endif
!ifndef REG_PREFIX
!define REG_PREFIX ""
!endif
; Answer a silent uninstall gives to "keep your data files?"
!ifndef SILENT_KEEP_DATA
!define SILENT_KEEP_DATA IDYES
!endif

!ifdef CLIENT_SETUP
!define PRODUCT_NAME "MTA:Race"
!define DIR_NAME "MTA Race"
!define UNINSTALLER "Uninstall.exe"
!ifndef INSTALL_OUTPUT
!define INSTALL_OUTPUT "..\build\MTA-Race-Setup.exe"
!endif
!else
!define PRODUCT_NAME "MTA:Race Server"
!define DIR_NAME "MTA Race Server"
!define UNINSTALLER "Uninstall Server.exe"
!ifndef INSTALL_OUTPUT
!define INSTALL_OUTPUT "..\build\MTA-Race-Server-Setup.exe"
!endif
!endif

!define PRODUCT_PUBLISHER "Multi Theft Auto"
!define PRODUCT_WEB_SITE "http://www.multitheftauto.com"
; The client and the loader read this key, so it keeps the original name.
!define MTA_KEY "${REG_PREFIX}SOFTWARE\Multi Theft Auto: San Andreas"
!define UNINST_KEY "${REG_PREFIX}Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}"
!define APP_PATH_KEY "${REG_PREFIX}Software\Microsoft\Windows\CurrentVersion\App Paths\Multi Theft Auto.exe"
!define PROTOCOL_KEY "${REG_PREFIX}Software\Classes\mtasa"
; Where Windows redirects the registry writes of a client that was run without admin rights.
!define VIRTUAL_KEY "${REG_PREFIX}Software\Classes\VirtualStore\MACHINE\SOFTWARE\WOW6432Node\Multi Theft Auto: San Andreas"

Name "${PRODUCT_NAME} ${PRODUCT_VERSION}"
OutFile "${INSTALL_OUTPUT}"
InstallDir "$PROGRAMFILES\${DIR_NAME}"
!ifdef CLIENT_SETUP
InstallDirRegKey ${REG_ROOT} "${MTA_KEY}" ""
!else
InstallDirRegKey ${REG_ROOT} "${UNINST_KEY}" "InstallLocation"
!endif
RequestExecutionLevel ${EXECUTION_LEVEL}
SetCompressor /SOLID lzma
XPStyle on
ShowInstDetails show
ShowUnInstDetails show

!ifdef CLIENT_SETUP
Var GTA_DIR
!endif

; MUI Settings
!define MUI_ABORTWARNING
!define MUI_ICON "mta.ico"
!define MUI_UNICON "mta.ico"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "eula.txt"
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_DIRECTORY
!ifdef CLIENT_SETUP
!define MUI_PAGE_HEADER_TEXT "Grand Theft Auto: San Andreas location"
!define MUI_PAGE_HEADER_SUBTEXT ""
!define MUI_DIRECTORYPAGE_TEXT_DESTINATION "Grand Theft Auto: San Andreas folder"
!define MUI_DIRECTORYPAGE_TEXT_TOP "Please select your Grand Theft Auto: San Andreas folder.$\n$\nYou MUST have Grand Theft Auto: San Andreas 1.0 installed to use MTA:Race, it does not support any other versions.$\n$\nClick Install to begin installing."
!define MUI_DIRECTORYPAGE_VARIABLE $GTA_DIR
!define MUI_PAGE_CUSTOMFUNCTION_LEAVE GtaDirectoryLeave
!insertmacro MUI_PAGE_DIRECTORY
!endif
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN ""
!define MUI_FINISHPAGE_RUN_FUNCTION "LaunchLink"
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "English"

LangString DESC_Section1 ${LANG_ENGLISH} "The core components required to run Multi Theft Auto."
LangString DESC_Section2 ${LANG_ENGLISH} "The MTA:Race modification, allowing you to play online."
LangString DESC_Section3 ${LANG_ENGLISH} "The map editor for MTA:Race, allowing you to create and edit maps."
LangString DESC_SectionGroupServer ${LANG_ENGLISH} "The Multi Theft Auto Server. This allows you to host games from your computer. This requires a fast internet connection."
LangString DESC_Section4 ${LANG_ENGLISH} "The Multi Theft Auto server. This is a required component."
LangString DESC_Section5 ${LANG_ENGLISH} "The MTA:Race modification for the server."
LangString DESC_Section7 ${LANG_ENGLISH} "This is an optional set of maps for your server."
LangString DESC_SectionGroupClient ${LANG_ENGLISH} "The client is the program you run to play on a Multi Theft Auto server"

!ifdef CLIENT_SETUP
!ifdef INCLUDE_SERVER
InstType "Client and Server"
InstType "Client only"

SectionGroup /e "Client" SECGCLIENT
!endif

Section "Core components" SEC01
  SectionIn RO

  SetOverwrite on
  SetOutPath "$INSTDIR\MTA"
  File "${FILES_ROOT}\MTA\CEGUIBase.dll"
  File "${FILES_ROOT}\MTA\CEGUIFalagardBase.dll"
  File "${FILES_ROOT}\MTA\core.dll"
  File "${FILES_ROOT}\MTA\d3dx9_28.dll"
  File "${FILES_ROOT}\MTA\d3dx9_33.dll"
  File "${FILES_ROOT}\MTA\dbghelp.dll"
  File "${FILES_ROOT}\MTA\DirectX9GUIRenderer.dll"
  File "${FILES_ROOT}\MTA\game_sa.dll"
  File "${FILES_ROOT}\MTA\msvcp71.dll"
  File "${FILES_ROOT}\MTA\msvcr71.dll"
  File "${FILES_ROOT}\MTA\multiplayer_sa.dll"
  File "${FILES_ROOT}\MTA\net.dll"
  File "${FILES_ROOT}\MTA\xerces-c_2_7.dll"
  File /r "${FILES_ROOT}\MTA\datafiles"

  ; Holds the player's settings
  SetOverwrite off
  File "${PACKAGE_ROOT}\MTA\blue.conf"
  SetOverwrite on

  SetOutPath "$INSTDIR"
  File "${FILES_ROOT}\Multi Theft Auto.exe"
SectionEnd

Section "Race Mod" SEC02
  SectionIn RO
  SetOutPath "$INSTDIR\mods\race"
  File "${FILES_ROOT}\mods\race\Client.dll"
  CreateDirectory "$INSTDIR\mods\race\screenshots"
SectionEnd

Section "Map Editor" SEC03
!ifdef INCLUDE_SERVER
  SectionIn 1 2
!endif
  SetOutPath "$INSTDIR\mods\editor"
  File "${FILES_ROOT}\mods\editor\Client.dll"
  File /r "${FILES_ROOT}\mods\editor\models"
  File /r "${FILES_ROOT}\mods\editor\objects"
  File /r "${FILES_ROOT}\mods\editor\vehicles"
  CreateDirectory "$INSTDIR\mods\editor\maps"
  CreateDirectory "$INSTDIR\mods\editor\screenshots"
SectionEnd

!ifdef INCLUDE_SERVER
SectionGroupEnd
!endif
!endif

!ifdef INCLUDE_SERVER
!ifdef CLIENT_SETUP
SectionGroup /e "MTA Server" SECGSERVER
!endif

Section "Core Server" SEC04
!ifdef CLIENT_SETUP
  SectionIn 1
!else
  SectionIn RO
!endif
  SetOverwrite on
  SetOutPath "$INSTDIR\server"
  File "${SERVER_FILES_ROOT}\MTA Server.exe"
  File "${SERVER_FILES_ROOT}\net.dll"
  File "${SERVER_FILES_ROOT}\msvcr71.dll"
  File "${SERVER_FILES_ROOT}\xerces-c_2_7.dll"

  SetOverwrite off
  File "${PACKAGE_ROOT}\server\config.xml"
  SetOverwrite on
SectionEnd

Section "Race Mod" SEC05
!ifdef CLIENT_SETUP
  SectionIn 1
!else
  SectionIn RO
!endif
  SetOverwrite on
  SetOutPath "$INSTDIR\server\mods\race"
  File "${SERVER_FILES_ROOT}\mods\race\race.dll"

  SetOverwrite off
  File "${PACKAGE_ROOT}\server\mods\race\mtaserver.conf"
  ; The server writes this file, so a build that never ran does not have it
  File /nonfatal "${SERVER_FILES_ROOT}\mods\race\vehiclecolors.conf"
  SetOverwrite on
  CreateDirectory "$INSTDIR\server\mods\race\maps"
SectionEnd

Section "Maps" SEC07
!ifdef CLIENT_SETUP
  SectionIn 1
!endif
  SetOverwrite ifnewer
  SetOutPath "$INSTDIR\server\mods\race\maps"
  File "${PACKAGE_ROOT}\server\mods\race\maps\*.map"
  SetOverwrite on
SectionEnd

!ifdef CLIENT_SETUP
SectionGroupEnd
!endif
!endif

Section -Post
  SetShellVarContext ${SHELL_CONTEXT}
  SetOutPath "$INSTDIR"
  WriteUninstaller "$INSTDIR\${UNINSTALLER}"
  CreateDirectory "$SMPROGRAMS\${DIR_NAME}"

!ifdef CLIENT_SETUP
  WriteRegStr ${REG_ROOT} "${MTA_KEY}" "" "$INSTDIR"
  ${If} $GTA_DIR != ""
    WriteRegStr ${REG_ROOT} "${MTA_KEY}" "GTA:SA Path" "$GTA_DIR"
  ${EndIf}
  ; A redirected copy would take precedence over the values above
  DeleteRegKey HKCU "${VIRTUAL_KEY}"

  WriteRegStr ${REG_ROOT} "${PROTOCOL_KEY}" "" "URL:MTA:Race Protocol"
  WriteRegStr ${REG_ROOT} "${PROTOCOL_KEY}" "URL Protocol" ""
  WriteRegStr ${REG_ROOT} "${PROTOCOL_KEY}\DefaultIcon" "" "$INSTDIR\Multi Theft Auto.exe"
  ; The address must stay unquoted: the client expects its command line to start with mtasa://
  WriteRegStr ${REG_ROOT} "${PROTOCOL_KEY}\shell\open\command" "" '"$INSTDIR\Multi Theft Auto.exe" %1'

  WriteRegStr ${REG_ROOT} "${APP_PATH_KEY}" "" "$INSTDIR\Multi Theft Auto.exe"
  WriteRegStr ${REG_ROOT} "${UNINST_KEY}" "DisplayIcon" "$INSTDIR\Multi Theft Auto.exe"

  CreateShortCut "$SMPROGRAMS\${DIR_NAME}\Play MTA Race.lnk" "$INSTDIR\Multi Theft Auto.exe"
  CreateShortCut "$SMPROGRAMS\${DIR_NAME}\Uninstall MTA Race.lnk" "$INSTDIR\${UNINSTALLER}"
  ${If} ${FileExists} "$INSTDIR\server\MTA Server.exe"
    SetOutPath "$INSTDIR\server"
    CreateShortCut "$SMPROGRAMS\${DIR_NAME}\MTA Server.lnk" "$INSTDIR\server\MTA Server.exe"
  ${EndIf}
!else
  CreateShortCut "$SMPROGRAMS\${DIR_NAME}\Uninstall MTA Race Server.lnk" "$INSTDIR\${UNINSTALLER}"
  SetOutPath "$INSTDIR\server"
  CreateShortCut "$SMPROGRAMS\${DIR_NAME}\MTA Race Server.lnk" "$INSTDIR\server\MTA Server.exe"
!endif
  SetOutPath "$INSTDIR"

  WriteRegStr ${REG_ROOT} "${UNINST_KEY}" "DisplayName" "$(^Name)"
  WriteRegStr ${REG_ROOT} "${UNINST_KEY}" "UninstallString" '"$INSTDIR\${UNINSTALLER}"'
  WriteRegStr ${REG_ROOT} "${UNINST_KEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr ${REG_ROOT} "${UNINST_KEY}" "DisplayVersion" "${PRODUCT_VERSION}"
  WriteRegStr ${REG_ROOT} "${UNINST_KEY}" "URLInfoAbout" "${PRODUCT_WEB_SITE}"
  WriteRegStr ${REG_ROOT} "${UNINST_KEY}" "Publisher" "${PRODUCT_PUBLISHER}"
SectionEnd

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
!ifdef CLIENT_SETUP
  !insertmacro MUI_DESCRIPTION_TEXT ${SEC01} $(DESC_Section1)
  !insertmacro MUI_DESCRIPTION_TEXT ${SEC02} $(DESC_Section2)
  !insertmacro MUI_DESCRIPTION_TEXT ${SEC03} $(DESC_Section3)
!endif
!ifdef INCLUDE_SERVER
  !insertmacro MUI_DESCRIPTION_TEXT ${SEC04} $(DESC_Section4)
  !insertmacro MUI_DESCRIPTION_TEXT ${SEC05} $(DESC_Section5)
  !insertmacro MUI_DESCRIPTION_TEXT ${SEC07} $(DESC_Section7)
!ifdef CLIENT_SETUP
  !insertmacro MUI_DESCRIPTION_TEXT ${SECGSERVER} $(DESC_SectionGroupServer)
  !insertmacro MUI_DESCRIPTION_TEXT ${SECGCLIENT} $(DESC_SectionGroupClient)
!endif
!endif
!insertmacro MUI_FUNCTION_DESCRIPTION_END

!ifdef CLIENT_SETUP
Function .onInit
  ; Suggest the GTA folder of an earlier installation, otherwise the one Rockstar's setup recorded
  ReadRegStr $GTA_DIR ${REG_ROOT} "${MTA_KEY}" "GTA:SA Path"
  ${If} $GTA_DIR == ""
    ReadRegStr $GTA_DIR HKCU "${VIRTUAL_KEY}" "GTA:SA Path"
  ${EndIf}
  ${If} $GTA_DIR == ""
    ReadRegStr $0 HKLM "SOFTWARE\Rockstar Games\GTA San Andreas\Installation" "ExePath"
    ; The value is quoted. GetParent drops the closing quote along with the file name.
    StrCpy $1 $0 1
    ${If} $1 == '"'
      StrCpy $0 $0 "" 1
    ${EndIf}
    ${GetParent} "$0" $GTA_DIR
  ${EndIf}
FunctionEnd

Function GtaDirectoryLeave
  ${IfNot} ${FileExists} "$GTA_DIR\gta_sa.exe"
    MessageBox MB_ICONEXCLAMATION|MB_OK "gta_sa.exe was not found in this folder. Please select your Grand Theft Auto: San Andreas folder."
    Abort
  ${EndIf}
FunctionEnd
!endif

Function LaunchLink
  ; Starting through Explorer keeps the program from inheriting the installer's admin rights
!ifdef CLIENT_SETUP
  Exec '"$WINDIR\explorer.exe" "$INSTDIR\Multi Theft Auto.exe"'
!else
  Exec '"$WINDIR\explorer.exe" "$INSTDIR\server\MTA Server.exe"'
!endif
FunctionEnd

Var KeepData

Function un.onInit
  MessageBox MB_ICONQUESTION|MB_YESNO|MB_DEFBUTTON2 "Are you sure you want to completely remove $(^Name) and all of its components?" /SD IDYES IDYES +2
  Abort
  StrCpy $KeepData "1"
  MessageBox MB_ICONQUESTION|MB_YESNO "Would you like to keep your data files (maps, screenshots and settings)? If you click no, any maps or screenshots you have created will be lost." /SD ${SILENT_KEEP_DATA} IDYES +2
  StrCpy $KeepData "0"
FunctionEnd

Function un.onUninstSuccess
  HideWindow
  MessageBox MB_ICONINFORMATION|MB_OK "$(^Name) was successfully removed from your computer." /SD IDOK
FunctionEnd

; Only the files and folders the installer knows are removed, never $INSTDIR as a whole
Section Uninstall
  SetShellVarContext ${SHELL_CONTEXT}
  SetOutPath "$TEMP"

!ifdef CLIENT_SETUP
  Delete "$INSTDIR\Multi Theft Auto.exe"
  Delete "$INSTDIR\MTA\CEGUIBase.dll"
  Delete "$INSTDIR\MTA\CEGUIFalagardBase.dll"
  Delete "$INSTDIR\MTA\core.dll"
  Delete "$INSTDIR\MTA\d3dx9_28.dll"
  Delete "$INSTDIR\MTA\d3dx9_33.dll"
  Delete "$INSTDIR\MTA\dbghelp.dll"
  Delete "$INSTDIR\MTA\DirectX9GUIRenderer.dll"
  Delete "$INSTDIR\MTA\game_sa.dll"
  Delete "$INSTDIR\MTA\msvcp71.dll"
  Delete "$INSTDIR\MTA\msvcr71.dll"
  Delete "$INSTDIR\MTA\multiplayer_sa.dll"
  Delete "$INSTDIR\MTA\net.dll"
  Delete "$INSTDIR\MTA\xerces-c_2_7.dll"
  Delete "$INSTDIR\MTA\*.log"
  RMDir /r "$INSTDIR\MTA\datafiles"
  Delete "$INSTDIR\mods\race\Client.dll"
  Delete "$INSTDIR\mods\editor\Client.dll"
  RMDir /r "$INSTDIR\mods\editor\models"
  RMDir /r "$INSTDIR\mods\editor\objects"
  RMDir /r "$INSTDIR\mods\editor\vehicles"
  ${If} $KeepData == "0"
    RMDir /r "$INSTDIR\MTA"
    RMDir /r "$INSTDIR\mods\race"
    RMDir /r "$INSTDIR\mods\editor"
  ${EndIf}
!endif

  ; A server installed by the server-only installer belongs to its own uninstaller
!ifdef CLIENT_SETUP
  ${IfNot} ${FileExists} "$INSTDIR\Uninstall Server.exe"
!endif
    Delete "$INSTDIR\server\MTA Server.exe"
    Delete "$INSTDIR\server\net.dll"
    Delete "$INSTDIR\server\msvcr71.dll"
    Delete "$INSTDIR\server\xerces-c_2_7.dll"
    Delete "$INSTDIR\server\mods\race\race.dll"
    Delete "$INSTDIR\server\mods\race\*.log"
    ${If} $KeepData == "0"
      Delete "$INSTDIR\server\config.xml"
      RMDir /r "$INSTDIR\server\mods\race"
    ${EndIf}
!ifdef CLIENT_SETUP
  ${EndIf}
!endif

  Delete "$INSTDIR\${UNINSTALLER}"

  ; These only remove folders that are empty
  RMDir "$INSTDIR\MTA"
  RMDir "$INSTDIR\mods\race\screenshots"
  RMDir "$INSTDIR\mods\race"
  RMDir "$INSTDIR\mods\editor\maps"
  RMDir "$INSTDIR\mods\editor\screenshots"
  RMDir "$INSTDIR\mods\editor"
  RMDir "$INSTDIR\mods"
  RMDir "$INSTDIR\server\mods\race\maps"
  RMDir "$INSTDIR\server\mods\race"
  RMDir "$INSTDIR\server\mods"
  RMDir "$INSTDIR\server"
  RMDir "$INSTDIR"

!ifdef CLIENT_SETUP
  Delete "$SMPROGRAMS\${DIR_NAME}\Play MTA Race.lnk"
  Delete "$SMPROGRAMS\${DIR_NAME}\Uninstall MTA Race.lnk"
  Delete "$SMPROGRAMS\${DIR_NAME}\MTA Server.lnk"

  ; Leave entries that point to another installation alone
  ReadRegStr $0 ${REG_ROOT} "${MTA_KEY}" ""
  ${If} $0 == $INSTDIR
    DeleteRegKey ${REG_ROOT} "${MTA_KEY}"
  ${EndIf}
  ReadRegStr $0 ${REG_ROOT} "${PROTOCOL_KEY}\shell\open\command" ""
  ${If} $0 == '"$INSTDIR\Multi Theft Auto.exe" %1'
    DeleteRegKey ${REG_ROOT} "${PROTOCOL_KEY}"
  ${EndIf}
  ReadRegStr $0 ${REG_ROOT} "${APP_PATH_KEY}" ""
  ${If} $0 == "$INSTDIR\Multi Theft Auto.exe"
    DeleteRegKey ${REG_ROOT} "${APP_PATH_KEY}"
  ${EndIf}
!else
  Delete "$SMPROGRAMS\${DIR_NAME}\Uninstall MTA Race Server.lnk"
  Delete "$SMPROGRAMS\${DIR_NAME}\MTA Race Server.lnk"
!endif
  RMDir "$SMPROGRAMS\${DIR_NAME}"

  DeleteRegKey ${REG_ROOT} "${UNINST_KEY}"
  SetAutoClose true
SectionEnd
