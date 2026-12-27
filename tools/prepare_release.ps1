# Run from the repository root immediately after a tagged --drop-in build.
param([Parameter(Mandatory)][string]$Tag)
$ErrorActionPreference = 'Stop'
if ($Tag -cnotmatch '^v(0|[1-9][0-9]{0,4})\.(0|[1-9][0-9]{0,4})\.(0|[1-9][0-9]{0,4})$' -or
    $Tag -eq 'v0.0.0' -or (1..3 | Where-Object { [int]$Matches[$_] -gt 65535 })) {
    throw "Expected a stable vMAJOR.MINOR.PATCH tag with 16-bit components, got $Tag"
}
$record = Get-ChildItem build/records/*/result.json | Sort-Object FullName | Select-Object -Last 1
$result = Get-Content -LiteralPath $record.FullName -Raw | ConvertFrom-Json
if ($result.steps.Count -ne 2 -or $result.steps[0].name -ne 'configure' -or
    $result.steps[1].name -ne 'compile' -or $result.steps[0].exit_code -ne 0 -or
    $result.steps[1].exit_code -ne 0 -or !$result.source_unchanged -or
    $result.commands[0] -cnotcontains "-DFOC_RELEASE_TAG:STRING=$Tag") {
    throw "Missing or incomplete release build for $Tag"
}

$exe = Get-Item build/drop-in/StarWarsG.exe
$digest = (Get-FileHash -LiteralPath $exe.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
if ($digest -cne $result.artifacts.'starwars_engine.exe' -or $exe.VersionInfo.ProductVersion -cne $Tag) {
    throw 'Executable hash or embedded version disagrees with the tagged build'
}

$folder = New-Item -ItemType Directory -Path build/release -Force
Copy-Item -LiteralPath $exe.FullName -Destination $folder.FullName
if ((Get-FileHash build/release/StarWarsG.exe).Hash -ne $digest) { throw 'Release copy mismatch' }
"$digest  StarWarsG.exe" | Set-Content build/release/StarWarsG.exe.sha256 -Encoding ascii -NoNewline
$guide = Get-Content RELEASE_README.md -Raw -Encoding utf8
$header = "## $Tag · Windows x64" + [Environment]::NewLine * 2 + ('SHA-256 for `StarWarsG.exe` `{0}`' -f $digest)
($header + [Environment]::NewLine * 2 + $guide) | Set-Content build/release/README.md -Encoding utf8NoBOM -NoNewline
