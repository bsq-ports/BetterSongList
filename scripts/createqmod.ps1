Param(
    [Parameter(Mandatory=$false)]
    [String] $qmodName="",

    [Parameter(Mandatory=$false)]
    [Switch] $help
)

if ($help -eq $true) {
    Write-Output "`"createqmod`" - Creates a .qmod file with your compiled libraries and mod.json."
    Write-Output "`n-- Arguments --`n"

    Write-Output "-QmodName `t The file name of your qmod"

    exit
}

& qpm2 qmod manifest
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& $PSScriptRoot/validate-modjson.ps1
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

if (!$qmodName) { $qmodName = 'BetterSongList' }
& qpm2 qmod zip --skip_build "$qmodName.qmod"
exit $LASTEXITCODE
