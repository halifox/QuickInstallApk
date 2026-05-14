; QuickInstallApk NSIS Installer Script
; Build: makensis installer.nsi

!define PRODUCT_NAME "QuickInstallApk"
!define PRODUCT_VERSION "1.0.1"
!define PRODUCT_PUBLISHER "QuickInstallApk"
!define INSTALL_DIR "$PROGRAMFILES\QuickInstallApk"

Name "${PRODUCT_NAME}"
OutFile "QuickInstallApk-Setup.exe"
InstallDir "${INSTALL_DIR}"
RequestExecutionLevel admin

!include "MUI2.nsh"
!define MUI_ABORTWARNING
!define MUI_ICON "${NSISDIR}\Contrib\Graphics\Icons\modern-install.ico"
!define MUI_UNICON "${NSISDIR}\Contrib\Graphics\Icons\modern-uninstall.ico"

!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES

!insertmacro MUI_LANGUAGE "English"

Function .onInit
    ReadRegStr $0 HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "UninstallString"
    StrCmp $0 "" done

    ReadRegStr $1 HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "DisplayVersion"
    StrCmp $1 "" no_version

    MessageBox MB_OK|MB_ICONEXCLAMATION \
        "${PRODUCT_NAME} version $1 is already installed.$\n$\nPlease uninstall the existing version before installing version ${PRODUCT_VERSION}.$\n$\nInstallation will now exit."
    Abort

no_version:
    MessageBox MB_OK|MB_ICONEXCLAMATION \
        "${PRODUCT_NAME} is already installed.$\n$\nPlease uninstall the existing version before installing version ${PRODUCT_VERSION}.$\n$\nInstallation will now exit."
    Abort

done:
FunctionEnd

Section "MainSection" SEC01
    SetOutPath "$INSTDIR"

    File "cmake-build-release\QuickInstallApkCore.dll"

    DetailPrint "Registering Shell Extension..."
    ExecWait 'regsvr32 /s "$INSTDIR\QuickInstallApkCore.dll"'

    WriteUninstaller "$INSTDIR\Uninstall.exe"

    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "DisplayName" "${PRODUCT_NAME}"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "DisplayVersion" "${PRODUCT_VERSION}"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "Publisher" "${PRODUCT_PUBLISHER}"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "UninstallString" "$INSTDIR\Uninstall.exe"
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "InstallLocation" "$INSTDIR"
    WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "NoModify" 1
    WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}" "NoRepair" 1

    System::Call 'shell32::SHChangeNotify(i 0x8000000, i 0, i 0, i 0)'
SectionEnd

Section "Uninstall"
    DetailPrint "Unregistering Shell Extension..."
    ExecWait 'regsvr32 /u /s "$INSTDIR\QuickInstallApkCore.dll"'

    Delete "$INSTDIR\QuickInstallApkCore.dll"
    Delete "$INSTDIR\Uninstall.exe"

    RMDir "$INSTDIR"

    DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\${PRODUCT_NAME}"

    System::Call 'shell32::SHChangeNotify(i 0x8000000, i 0, i 0, i 0)'

    MessageBox MB_OK|MB_ICONINFORMATION \
        "Uninstallation complete.$\n$\nPlease restart Windows Explorer or reboot your computer to fully remove the shell extension."
SectionEnd
