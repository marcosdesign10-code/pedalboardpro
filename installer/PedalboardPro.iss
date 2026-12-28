[Setup]
AppName=Pedalboard Pro Desktop
AppVersion=0.1.0
DefaultDirName={autopf}\Pedalboard Pro Desktop
DefaultGroupName=Pedalboard Pro Desktop
UninstallDisplayIcon={app}\Pedalboard Pro Desktop.exe
OutputDir=..\dist
OutputBaseFilename=PedalboardPro-Setup-0.1.0
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
MinVersion=10.0

[Languages]
Name: "pt"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"

[Tasks]
Name: "desktopicon"; Description: "Criar atalho na área de trabalho"

[Files]
Source: "..\build\PedalboardPro_artefacts\Release\Pedalboard Pro Desktop.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Pedalboard Pro Desktop"; Filename: "{app}\Pedalboard Pro Desktop.exe"
Name: "{autodesktop}\Pedalboard Pro Desktop"; Filename: "{app}\Pedalboard Pro Desktop.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\Pedalboard Pro Desktop.exe"; Description: "Abrir agora"; Flags: nowait postinstall skipifsilent
