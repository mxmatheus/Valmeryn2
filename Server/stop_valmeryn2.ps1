$ErrorActionPreference = "SilentlyContinue"
Write-Host "Valmeryn2 sunucusu kapatiliyor (3306'daki eski MySQL'e dokunulmaz)..." -ForegroundColor Cyan
Stop-Process -Name "game", "auth", "db" -Force
Get-NetTCPConnection -LocalPort 3307 -State Listen | ForEach-Object {
    Stop-Process -Id $_.OwningProcess -Force
}
Write-Host "Tum Valmeryn2 surecleri kapatildi!" -ForegroundColor Green
