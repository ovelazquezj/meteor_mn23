<#
    monitor_serial.ps1 - Monitor del puerto serie de la CubeCell HTCC-AB01

    Abre el puerto serie, imprime cada linea con marca de tiempo local y la
    guarda en un archivo de registro. No necesita instalar nada: usa
    System.IO.Ports de .NET, que ya viene con Windows.

    Uso tipico:
        .\monitor_serial.ps1                       # COM7, 115200, hasta Ctrl+C
        .\monitor_serial.ps1 -Seconds 180          # captura 3 minutos y termina
        .\monitor_serial.ps1 -Port COM9 -Reset     # otro puerto, reiniciando la placa
        .\monitor_serial.ps1 -List                 # solo lista los puertos disponibles

    Parar: Ctrl+C. El registro queda en la carpeta logs/.
#>
[CmdletBinding()]
param(
    [string] $Port    = 'COM7',
    [int]    $Baud    = 115200,
    [int]    $Seconds = 0,          # 0 = sin limite, hasta Ctrl+C
    [switch] $Reset,                # activa DTR/RTS para reiniciar la placa al conectar
    [switch] $List,                 # lista los puertos y sale
    [string] $LogDir                # por defecto: ../logs
)

if ($List) {
    Write-Host "Puertos serie disponibles:" -ForegroundColor Cyan
    Get-CimInstance Win32_PnPEntity |
        Where-Object { $_.Name -match 'COM\d+' } |
        Select-Object @{n='Puerto';e={[regex]::Match($_.Name,'COM\d+').Value}}, Name |
        Format-Table -AutoSize
    return
}

if (-not $LogDir) { $LogDir = Join-Path (Split-Path $PSScriptRoot -Parent) 'logs' }
if (-not (Test-Path $LogDir)) { New-Item -ItemType Directory -Path $LogDir -Force | Out-Null }
$logFile = Join-Path $LogDir ("serial_{0}_{1}.log" -f $Port, (Get-Date -Format 'yyyyMMdd_HHmmss'))

$sp = New-Object System.IO.Ports.SerialPort $Port, $Baud, 'None', 8, 'One'
$sp.ReadTimeout  = 500
$sp.NewLine      = "`n"
$sp.DtrEnable    = [bool]$Reset
$sp.RtsEnable    = [bool]$Reset
$sp.Encoding     = [System.Text.Encoding]::UTF8

try {
    $sp.Open()
} catch {
    Write-Host "No se pudo abrir $Port : $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "Cierra el Monitor Serie del Arduino IDE si lo tienes abierto, o usa -List para ver los puertos." -ForegroundColor Yellow
    exit 1
}

$modo = 'sin reset'
if ($Reset) { $modo = 'CON reset (DTR/RTS activos)' }
Write-Host "Escuchando $Port a $Baud baudios, $modo. Registro: $logFile" -ForegroundColor Green
Write-Host "Ctrl+C para parar.`n" -ForegroundColor DarkGray

$inicio  = Get-Date
$buffer  = ''
try {
    while ($true) {
        if ($Seconds -gt 0 -and ((Get-Date) - $inicio).TotalSeconds -ge $Seconds) { break }
        try   { $buffer += $sp.ReadExisting() }
        catch { }

        while ($buffer -match "`n") {
            $idx   = $buffer.IndexOf("`n")
            $linea = $buffer.Substring(0, $idx).TrimEnd("`r")
            $buffer = $buffer.Substring($idx + 1)
            $ts = Get-Date -Format 'HH:mm:ss.fff'
            $out = "[$ts] $linea"
            # Color segun contenido, para leerlo de un vistazo
            if     ($linea -match 'join|Join|JOINED')            { Write-Host $out -ForegroundColor Magenta }
            elseif ($linea -match 'SIN RESPUESTA|NO RESPONDE|error|ERROR|fail') { Write-Host $out -ForegroundColor Red }
            elseif ($linea -match 'Lecturas|Bateria|DHT11|BMP280|BH1750|MH-RD') { Write-Host $out -ForegroundColor Cyan }
            elseif ($linea -match 'TX|RX|uplink|payload|confirm')  { Write-Host $out -ForegroundColor Yellow }
            else                                                   { Write-Host $out }
            Add-Content -Path $logFile -Value $out -Encoding utf8
        }
        Start-Sleep -Milliseconds 120
    }
} finally {
    if ($sp.IsOpen) { $sp.Close() }
    $sp.Dispose()
    Write-Host "`nPuerto cerrado. Registro guardado en: $logFile" -ForegroundColor Green
}
