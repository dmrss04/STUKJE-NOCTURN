; Inno Setup script for Stukje NOCTURN.
; Build with build.ps1 -Installer (or: ISCC installer\StukjeNocturn.iss after a Release build).

#define AppName "Stukje NOCTURN"
#define AppVersion "1.0.0"
#define AppPublisher "Stukje"
#define BuildDir "..\build\StukjeNocturn_artefacts\Release"

[Setup]
AppId={{C4E1A7D2-5B3F-4F86-9E21-7A0D3C9B6E54}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher={#AppPublisher}
DefaultDirName={autopf}\{#AppPublisher}\NOCTURN
DefaultGroupName={#AppPublisher}
DisableProgramGroupPage=yes
DisableDirPage=no
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=..\dist
OutputBaseFilename=Stukje-NOCTURN-{#AppVersion}-Windows-Setup
Compression=lzma2/max
SolidCompression=yes
WizardStyle=modern
WizardImageFile=..\Resources\Installer\wizard.bmp
WizardSmallImageFile=..\Resources\Installer\small.bmp
SetupIconFile=..\Resources\Installer\nocturn.ico
UninstallDisplayIcon={app}\{#AppName}.exe
UninstallDisplayName={#AppName}

[Languages]
Name: "pt"; MessagesFile: "compiler:Languages\Portuguese.isl"
Name: "en"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
pt.Vst3PageTitle=Pasta do plugin VST3
pt.Vst3PageDesc=Onde queres instalar o Stukje NOCTURN.vst3?
pt.Vst3PageText=A maioria das DAWs (Ableton, FL Studio, Cubase, Reaper, Bitwig) procura plugins VST3 na pasta padrão abaixo. Muda só se usas uma pasta própria.
pt.CompVst3=Plugin VST3
pt.CompStandalone=Aplicação standalone (tocar sem DAW)
pt.CompDesktop=Atalho no ambiente de trabalho
en.Vst3PageTitle=VST3 plugin folder
en.Vst3PageDesc=Where should Stukje NOCTURN.vst3 be installed?
en.Vst3PageText=Most DAWs (Ableton, FL Studio, Cubase, Reaper, Bitwig) scan the default VST3 folder below. Only change it if you use a custom folder.
en.CompVst3=VST3 plugin
en.CompStandalone=Standalone application (play without a DAW)
en.CompDesktop=Desktop shortcut

[Types]
Name: "full"; Description: "Full"
Name: "custom"; Description: "Custom"; Flags: iscustom

[Components]
Name: "vst3"; Description: "{cm:CompVst3}"; Types: full custom; Flags: fixed
Name: "standalone"; Description: "{cm:CompStandalone}"; Types: full

[Tasks]
Name: "desktopicon"; Description: "{cm:CompDesktop}"; Components: standalone; Flags: unchecked

[Files]
Source: "{#BuildDir}\VST3\Stukje NOCTURN.vst3\*"; DestDir: "{code:GetVst3Dir}\Stukje NOCTURN.vst3"; Components: vst3; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#BuildDir}\Standalone\Stukje NOCTURN.exe"; DestDir: "{app}"; Components: standalone; Flags: ignoreversion
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\docs\MANUAL.pt.md"; DestDir: "{app}"; DestName: "Manual-PT.md"; Flags: ignoreversion
Source: "..\Resources\Fonts\OFL.txt"; DestDir: "{app}"; DestName: "Inter-Font-License.txt"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\{#AppName}.exe"; Components: standalone
Name: "{autodesktop}\{#AppName}"; Filename: "{app}\{#AppName}.exe"; Tasks: desktopicon

[Registry]
Root: HKLM; Subkey: "Software\Stukje\NOCTURN"; ValueType: string; ValueName: "Vst3Dir"; ValueData: "{code:GetVst3Dir}"; Flags: uninsdeletekey

[Code]
var
  Vst3Page: TInputDirWizardPage;

procedure InitializeWizard;
var
  Prev: String;
begin
  Vst3Page := CreateInputDirPage(wpSelectDir, CustomMessage('Vst3PageTitle'), CustomMessage('Vst3PageDesc'),
    CustomMessage('Vst3PageText'), False, '');
  Vst3Page.Add('');
  if RegQueryStringValue(HKLM, 'Software\Stukje\NOCTURN', 'Vst3Dir', Prev) then
    Vst3Page.Values[0] := Prev
  else
    Vst3Page.Values[0] := ExpandConstant('{commoncf64}\VST3');
end;

function GetVst3Dir(Param: String): String;
begin
  Result := Vst3Page.Values[0];
end;

function UpdateReadyMemo(Space, NewLine, MemoUserInfoInfo, MemoDirInfo, MemoTypeInfo, MemoComponentsInfo,
  MemoGroupInfo, MemoTasksInfo: String): String;
begin
  Result := MemoDirInfo + NewLine + NewLine + 'VST3:' + NewLine + Space + Vst3Page.Values[0] + '\Stukje NOCTURN.vst3'
    + NewLine + NewLine + MemoComponentsInfo;
  if MemoTasksInfo <> '' then Result := Result + NewLine + NewLine + MemoTasksInfo;
end;
