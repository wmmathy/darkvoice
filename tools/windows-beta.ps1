$ErrorActionPreference = 'Stop'
$root = 'build/package'
$dist = 'build/dist'
New-Item -ItemType Directory $root,$dist | Out-Null
foreach ($product in 'Studio','Vocal','Master') {
    $file = if ($product -eq 'Studio') { 'Standalone/DarkVoice Studio.exe' } else { "VST3/DarkVoice $product.vst3" }
    $path = "build/win/DarkVoice${product}_artefacts/Release/$file"
    if ($product -ne 'Studio' -and !(Test-Path "$path/Contents/x86_64-win/DarkVoice $product.vst3")) {
        throw "Missing x64 module in $path"
    }
    Copy-Item -LiteralPath $path -Destination $root -Recurse
}
Copy-Item LICENSE,docs/DEPENDENCIES.md,docs/WINDOWS_BETA.md $root
Copy-Item resources/preview "$root/preview" -Recurse
git rev-parse HEAD | Set-Content "$root/REVISION.txt"
git archive --format=zip -o "$root/DarkVoice-source.zip" HEAD
if ($LASTEXITCODE) { throw 'Source archive failed' }
git -C build/juce archive --format=zip -o ../package/JUCE-source.zip HEAD
if ($LASTEXITCODE) { throw 'JUCE archive failed' }
Copy-Item docs/WINDOWS_BETA.md $dist
Compress-Archive -Path "$root/*" -DestinationPath "$dist/DarkVoice-x64.zip"
$hash = (Get-FileHash "$dist/DarkVoice-x64.zip" -Algorithm SHA256).Hash
"$hash  DarkVoice-x64.zip" | Set-Content "$dist/SHA256SUMS.txt" -Encoding ascii
