# Arma el boton RULETA con las letras de los botones del pack (no hay uno hecho).
# Cada letra ocupa 12 columnas (10 de la letra y 1 de borde a cada lado) y LEVELS tiene
# 6 letras igual que RULETA, asi que se parte de LEVELS y se reemplaza cada letra.
# Uso, desde la carpeta del repositorio:
#   powershell -ExecutionPolicy Bypass -File Herramientas\crear_boton_ruleta.ps1

Add-Type -AssemblyName System.Drawing
$ui = Join-Path (Split-Path -Parent $PSScriptRoot) "Recursos\HelicopterRescue\ui"

# Letra, boton de donde se saca y primera columna de esa letra en el boton
$letras = @(
    @("R", "btn_records_00.png", 20),
    @("U", "btn_continue_00.png", 86),
    @("L", "btn_levels_00.png", 26),
    @("E", "btn_levels_00.png", 38),
    @("T", "btn_continue_00.png", 50),
    @("A", "btn_play_00.png", 62)
)

$boton = New-Object System.Drawing.Bitmap (Join-Path $ui "btn_levels_00.png")
$destinoX = 26
foreach ($letra in $letras) {
    $origen = New-Object System.Drawing.Bitmap (Join-Path $ui $letra[1])
    for ($x = 0; $x -lt 12; $x++) {
        for ($y = 4; $y -le 40; $y++) {
            $boton.SetPixel($destinoX + $x, $y, $origen.GetPixel($letra[2] + $x, $y))
        }
    }
    $origen.Dispose()
    $destinoX += 12
}
$boton.Save((Join-Path $ui "btn_ruleta_00.png"), [System.Drawing.Imaging.ImageFormat]::Png)
$boton.Dispose()
Write-Host "Listo: btn_ruleta_00.png"
