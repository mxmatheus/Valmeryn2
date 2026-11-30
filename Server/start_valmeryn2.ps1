$ErrorActionPreference = "SilentlyContinue"
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$ws = Split-Path -Parent $root
$dbData = Join-Path $ws "Server DB"
$logs = Join-Path $root "logs"
New-Item -ItemType Directory -Path $logs -Force | Out-Null

Write-Host "[1/4] Izole MariaDB (Port 3307) baslatiliyor..." -ForegroundColor Cyan
Start-Process -FilePath "C:\Program Files\MariaDB 12.3\bin\mysqld.exe" -ArgumentList "--datadir=`"$dbData`"", "--port=3307", "--sql-mode=`"NO_ENGINE_SUBSTITUTION`"" -WindowStyle Hidden -RedirectStandardError (Join-Path $logs "mysql.log")
for ($i=0; $i -lt 20; $i++) { if (Get-NetTCPConnection -LocalPort 3307 -State Listen) { break }; Start-Sleep -Seconds 1 }
if (-not (Get-NetTCPConnection -LocalPort 3307 -State Listen)) { Write-Host "HATA: MariaDB 3307 acilamadi!" -ForegroundColor Red; exit 1 }
Write-Host "      MariaDB 3307 hazir!" -ForegroundColor Green

Write-Host "[2/4] db.exe baslatiliyor (tablolar yukleniyor)..." -ForegroundColor Cyan
Start-Process -FilePath (Join-Path $root "db\db.exe") -WorkingDirectory (Join-Path $root "db") -WindowStyle Hidden -RedirectStandardError (Join-Path $logs "db.err.log")
for ($i=0; $i -lt 60; $i++) { if (Get-NetTCPConnection -LocalPort 11000 -State Listen) { break }; Start-Sleep -Seconds 2 }
if (-not (Get-NetTCPConnection -LocalPort 11000 -State Listen)) { Write-Host "HATA: db.exe (11000) acilamadi!" -ForegroundColor Red; exit 1 }
Write-Host "      db.exe (11000) hazir!" -ForegroundColor Green

Write-Host "[3/4] auth.exe ve game.exe (CH1 Core 1-4 + CH99) baslatiliyor..." -ForegroundColor Cyan
Start-Process -FilePath (Join-Path $root "auth\auth.exe") -WorkingDirectory (Join-Path $root "auth") -WindowStyle Hidden -RedirectStandardError (Join-Path $logs "auth.err.log")
Start-Sleep -Seconds 2
foreach ($sub in @("game\channel1\core1", "game\channel1\core2", "game\channel1\core3", "game\channel1\core4", "game\channel99")) {
    $name = ($sub -replace '\\', '_')
    Start-Process -FilePath (Join-Path $root "$sub\game.exe") -WorkingDirectory (Join-Path $root $sub) -WindowStyle Hidden -RedirectStandardError (Join-Path $logs "$name.err.log")
}

Write-Host "[4/4] Tum portlarin acilmasi bekleniyor..." -ForegroundColor Cyan
for ($i=0; $i -lt 30; $i++) {
    $ports = (Get-NetTCPConnection -State Listen | Where-Object { $_.LocalPort -in @(3307, 11000, 11150, 12101, 12102, 12103, 12104, 19900) } | Select-Object -ExpandProperty LocalPort -Unique)
    if ($ports.Count -ge 8) { break }
    Start-Sleep -Seconds 2
}

Write-Host ""
Write-Host "=== VALMERYN2 SUNUCUSU HAZIR! ===" -ForegroundColor Green
Get-NetTCPConnection -State Listen | Where-Object { $_.LocalPort -in @(3307, 11000, 11150, 12101, 12102, 12103, 12104, 19900) } | Select-Object LocalPort, OwningProcess | Sort-Object LocalPort | Format-Table -AutoSize
Write-Host "Artik Client\Metin2Release.exe ile giris yapabilirsin! (Kapatmak icin Kapat_Valmeryn2.bat)" -ForegroundColor Yellow
