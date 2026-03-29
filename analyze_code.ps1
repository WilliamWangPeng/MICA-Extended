# MICA Source Code Analyzer
# Analyzes the MICA source code structure

param(
    [string]$SourcePath = "C:\Users\13611\.qclaw\workspace\MICA"
)

Write-Host "============================================"
Write-Host "MICA Source Code Analysis"
Write-Host "============================================"
Write-Host ""

# Get all C++ files
$cppFiles = Get-ChildItem -Path $SourcePath -Filter "*.cpp" -Recurse
$headerFiles = Get-ChildItem -Path $SourcePath -Filter "*.h" -Recurse

Write-Host "File Statistics:"
Write-Host "  C++ source files: $($cppFiles.Count)"
Write-Host "  Header files: $($headerFiles.Count)"
Write-Host ""

# Analyze each file
$totalLines = 0
$totalFunctions = 0
$totalClasses = 0

foreach ($file in ($cppFiles + $headerFiles)) {
    $content = Get-Content $file.FullName
    $lines = $content.Count
    $totalLines += $lines
    
    # Count functions
    $functions = ([regex]::Matches($content, '\b\w+\s+\w+\s*\([^)]*\)\s*\{')).Count
    $totalFunctions += $functions
    
    # Count classes/structs
    $classes = ([regex]::Matches($content, '\b(class|struct)\s+\w+')).Count
    $totalClasses += $classes
}

Write-Host "Code Metrics:"
Write-Host "  Total lines: $totalLines"
Write-Host "  Total functions: $totalFunctions"
Write-Host "  Total classes/structs: $totalClasses"
Write-Host ""

# Analyze dependencies
Write-Host "Module Dependencies:"
Write-Host "  mica.cpp imports:"
$mica = Get-Content "$SourcePath\mica.cpp"
$includes = ([regex]::Matches($mica, '#include\s+"mica_.*\.h"')).Value
$includes | ForEach-Object { Write-Host "    $_" }
Write-Host ""

# Count Pin API usage
Write-Host "Intel Pin API Usage:"
$pinCalls = @()
foreach ($file in $cppFiles) {
    $content = Get-Content $file.FullName -Raw
    $pins = ([regex]::Matches($content, '\bPIN_\w+\(')).Value | Sort-Object -Unique
    foreach ($p in $pins) {
        $pinCalls += $p
    }
}
$pinCalls | Group-Object | Sort-Object Count -Descending | Select-Object -First 10 | Format-Table -AutoSize
Write-Host ""

# Check for common issues
Write-Host "Code Quality Checks:"
$issues = @()

foreach ($file in ($cppFiles + $headerFiles)) {
    $content = Get-Content $file.FullName -Raw
    
    # Check for TODO/FIXME
    if ($content -match 'TODO|FIXME|XXX|HACK') {
        $issues += "  $($file.Name): Contains TODO/FIXME comments"
    }
    
    # Check for hardcoded paths
    if ($content -match '/[a-zA-Z]+/[a-zA-Z]+') {
        $issues += "  $($file.Name): Contains Unix paths"
    }
}

if ($issues.Count -eq 0) {
    Write-Host "  No major issues found"
} else {
    $issues | Select-Object -First 10
}
Write-Host ""

Write-Host "============================================"
Write-Host "Analysis Complete"
Write-Host "============================================"
