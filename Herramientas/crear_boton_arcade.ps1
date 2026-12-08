# Arma el boton ARCADE con las letras de los botones del pack, porque el pack no trae uno.
# Las letras del pack ocupan celdas de 12 pixeles. De cada celda se copia el cuerpo claro de la letra;
# despues se le pone el borde oscuro alrededor y la sombra como en el pack: la letra corrida
# 1 pixel a la derecha y 2 hacia abajo.
# Uso: powershell -File Herramientas\crear_boton_arcade.ps1 [-Palabra ARCADE] [-Salida ruta.png]
param([string]$Palabra = "ARCADE", [string]$Salida = "")
Add-Type -AssemblyName System.Drawing

$carpeta = Join-Path $PSScriptRoot "..\Recursos\HelicopterRescue\ui"
if($Salida -eq ""){ $Salida = Join-Path $carpeta "btn_arcade_00.png" }
$colorFondo = [System.Drawing.Color]::FromArgb(255, 30, 50, 112)
$colorSombra = [System.Drawing.Color]::FromArgb(255, 16, 24, 56)
$colorBorde = [System.Drawing.Color]::FromArgb(255, 20, 16, 24)
$filaArriba = 14   # renglones donde estan las letras con su borde
$filaAbajo = 29
$anchoCelda = 12

$play = [System.Drawing.Bitmap]::FromFile((Join-Path $carpeta "btn_play_00.png"))
$records = [System.Drawing.Bitmap]::FromFile((Join-Path $carpeta "btn_records_00.png"))

# Cada letra: imagen de donde sale y columna donde empieza su celda.
# En PLAY la primera celda empieza en la columna 38 y en RECORDS en la 20
$fuentes = @{
    "P" = @($play, 38); "L" = @($play, 50); "A" = @($play, 62); "Y" = @($play, 74)
    "R" = @($records, 20); "E" = @($records, 32); "C" = @($records, 44); "O" = @($records, 56)
    "D" = @($records, 80); "S" = @($records, 92)
}

# Boton vacio: el de PLAY con la franja de las letras pintada del color del fondo
$rectangulo = New-Object System.Drawing.Rectangle 0, 0, $play.Width, $play.Height
$boton = $play.Clone($rectangulo, $play.PixelFormat)
for($x = 8; $x -lt $boton.Width - 8; $x++){
    for($y = $filaArriba; $y -le $filaAbajo + 2; $y++){
        $boton.SetPixel($x, $y, $colorFondo)
    }
}

# Mascara de la palabra: 0 = nada, 1 = borde, 2 = cuerpo (guarda el color de la letra original)
$ancho = $boton.Width
$alto = $boton.Height
$mascara = New-Object 'int[,]' $ancho, $alto
$colores = New-Object 'System.Drawing.Color[,]' $ancho, $alto

# La palabra se centra igual que en el pack: PLAY (4 letras) empieza en 38 y RECORDS (7) en 20
$inicioPalabra = 64 - 6 * $Palabra.Length - 2
for($i = 0; $i -lt $Palabra.Length; $i++){
    $letra = [string]$Palabra[$i]
    $imagen = $fuentes[$letra][0]
    $inicioCelda = $fuentes[$letra][1]
    for($dx = 0; $dx -lt $anchoCelda; $dx++){
        for($y = $filaArriba; $y -le $filaAbajo; $y++){
            $color = $imagen.GetPixel($inicioCelda + $dx, $y)
            # El cuerpo de las letras es claro; el borde, la sombra y el fondo son oscuros
            if($color.R -gt 100){
                $destinoX = $inicioPalabra + $i * $anchoCelda + $dx
                $mascara[$destinoX, $y] = 2
                $colores[$destinoX, $y] = $color
            }
        }
    }
}

# Borde: los pixeles vecinos de un cuerpo (tambien en diagonal) que no son cuerpo
for($px = 1; $px -lt $ancho - 1; $px++){
    for($py = 1; $py -lt $alto - 1; $py++){
        if($mascara[$px, $py] -ne 2){ continue }
        for($dx = -1; $dx -le 1; $dx++){
            for($dy = -1; $dy -le 1; $dy++){
                if($mascara[($px + $dx), ($py + $dy)] -eq 0){ $mascara[($px + $dx), ($py + $dy)] = 1 }
            }
        }
    }
}

# Primero la sombra y encima la letra
for($px = 0; $px -lt $ancho - 1; $px++){
    for($py = 0; $py -lt $alto - 2; $py++){
        if($mascara[$px, $py] -ne 0 -and $mascara[($px + 1), ($py + 2)] -eq 0){
            $boton.SetPixel($px + 1, $py + 2, $colorSombra)
        }
    }
}
for($px = 0; $px -lt $ancho; $px++){
    for($py = 0; $py -lt $alto; $py++){
        if($mascara[$px, $py] -eq 1){ $boton.SetPixel($px, $py, $colorBorde) }
        if($mascara[$px, $py] -eq 2){
            $colorLetra = $colores[$px, $py]
            $boton.SetPixel($px, $py, $colorLetra)
        }
    }
}

$boton.Save($Salida, [System.Drawing.Imaging.ImageFormat]::Png)
$play.Dispose()
$records.Dispose()
$boton.Dispose()
"guardado $Salida"
