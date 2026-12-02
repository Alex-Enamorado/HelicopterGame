# Arma la version para distribuir: compila en Release, copia las DLL de Qt con windeployqt
# y comprime todo en dist/HelicopterRescue_Windows.zip (se descomprime y se abre el .exe).
# Uso, desde la carpeta del repositorio:
#   powershell -ExecutionPolicy Bypass -File Herramientas\empaquetar.ps1

$qt = "C:\Qt\6.12.0\mingw_64"
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;$qt\bin;" + $env:PATH

$raiz = Split-Path -Parent $PSScriptRoot
$compilacion = Join-Path $raiz "build-release"
$destino = Join-Path $raiz "dist"
$carpetaJuego = Join-Path $destino "HelicopterRescue"
$archivoZip = Join-Path $destino "HelicopterRescue_Windows.zip"

# 1. Compilar en Release
cmake -S (Join-Path $raiz "MainApp") -B $compilacion -G Ninja "-DCMAKE_BUILD_TYPE=Release" "-DCMAKE_PREFIX_PATH=$qt"
if ($LASTEXITCODE -ne 0) { throw "Fallo la configuracion de CMake" }
cmake --build $compilacion
if ($LASTEXITCODE -ne 0) { throw "Fallo la compilacion" }

# 2. Carpeta limpia con el ejecutable
if (Test-Path $destino) { Remove-Item $destino -Recurse -Force }
New-Item -ItemType Directory -Force $carpetaJuego | Out-Null
Copy-Item (Join-Path $compilacion "HelicopterRescue.exe") $carpetaJuego

# 3. windeployqt copia las DLL de Qt, los plugins (incluido el de multimedia) y las DLL de MinGW
windeployqt --release --no-translations (Join-Path $carpetaJuego "HelicopterRescue.exe")
if ($LASTEXITCODE -ne 0) { throw "Fallo windeployqt" }

# 4. Un LEEME corto para quien descarga el juego
@"
HELICOPTER RESCUE - Programacion 3 (CCC208), UNITEC
Alex Enamorado y Oscar Canahuati

Para jugar: abrir HelicopterRescue.exe (no hace falta instalar nada).
Los records y la partida guardada quedan en %APPDATA%\HelicopterRescue

Controles: ESPACIO o ARRIBA subir, ABAJO bajar, IZQUIERDA/DERECHA moverse,
X disparar, P pausa, M musica, N sonidos, ENTER continuar, ESC menu.
"@ | Out-File -FilePath (Join-Path $carpetaJuego "LEEME.txt") -Encoding ascii

# 5. Comprimir
Compress-Archive -Path $carpetaJuego -DestinationPath $archivoZip -Force
Write-Host "Listo: $archivoZip"
