$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$testsDir = Join-Path $root 'tests'

if (-not (Test-Path -LiteralPath $testsDir -PathType Container)) {
	throw "Test directory not found: $testsDir"
}

$executable = @(
	(Join-Path $root 'x64\Debug\MatrixProject.exe'),
	(Join-Path $root 'x64\Release\MatrixProject.exe'),
	(Join-Path $root 'MatrixProject\x64\Debug\MatrixProject.exe'),
	(Join-Path $root 'MatrixProject\x64\Release\MatrixProject.exe'),
	(Join-Path $root 'matrix.exe')
) | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } | Select-Object -First 1

if (-not $executable) {
	$compiler = Get-Command 'cl.exe' -ErrorAction SilentlyContinue
	if (-not $compiler) {
		throw 'MatrixProject.exe was not found and cl.exe is unavailable. Run this script from a Visual Studio Developer PowerShell.'
	}

	$sourceDir = Join-Path $root 'MatrixProject'
	$executable = Join-Path $root 'matrix.exe'
	Push-Location $sourceDir
	try {
		& $compiler.Source /nologo /EHsc /std:c++20 "/Fe:$executable" main.cpp Parser.cpp Matrix.cpp Complex.cpp
		if ($LASTEXITCODE -ne 0) {
			throw "Compilation failed with exit code $LASTEXITCODE."
		}
	}
	finally {
		Pop-Location
	}
}

$inputFiles = @(Get-ChildItem -LiteralPath $testsDir -File -Filter '*_input.txt' |
	Where-Object { $_.BaseName -match '^\d+_input$' } |
	Sort-Object { [int]($_.BaseName -replace '_input$', '') })
if ($inputFiles.Count -eq 0) {
	throw "No NN_input.txt test files found in $testsDir"
}

$results = [System.Collections.Generic.List[object]]::new()
$utf8 = [System.Text.UTF8Encoding]::new($false)

foreach ($inputFile in $inputFiles) {
	$testName = $inputFile.BaseName -replace '_input$', ''
	$expectedFile = Join-Path $testsDir ($testName + '_expected.txt')
	if (-not (Test-Path -LiteralPath $expectedFile -PathType Leaf)) {
		$results.Add([pscustomobject]@{ Test = $testName; Result = 'FAIL'; Details = 'Missing expected file' })
		continue
	}

	$process = [System.Diagnostics.Process]::new()
	$process.StartInfo = [System.Diagnostics.ProcessStartInfo]::new()
	$process.StartInfo.FileName = $executable
	$process.StartInfo.UseShellExecute = $false
	$process.StartInfo.CreateNoWindow = $true
	$process.StartInfo.RedirectStandardInput = $true
	$process.StartInfo.RedirectStandardOutput = $true
	$process.StartInfo.RedirectStandardError = $true

	try {
		if (-not $process.Start()) {
			throw 'Process failed to start.'
		}
		$stdoutTask = $process.StandardOutput.ReadToEndAsync()
		$stderrTask = $process.StandardError.ReadToEndAsync()
		$process.StandardInput.Write([System.IO.File]::ReadAllText($inputFile.FullName))
		$process.StandardInput.Close()
		$process.WaitForExit()
		$actual = [regex]::Replace($stdoutTask.GetAwaiter().GetResult(), '(?:\r\n|\n|\r)+$', '')
		$expected = [regex]::Replace([System.IO.File]::ReadAllText($expectedFile), '(?:\r\n|\n|\r)+$', '')
		$stderr = $stderrTask.GetAwaiter().GetResult().Trim()

		if ($process.ExitCode -ne 0) {
			$detail = "Exit code $($process.ExitCode)"
			if ($stderr) { $detail += ": $stderr" }
			$results.Add([pscustomobject]@{ Test = $testName; Result = 'FAIL'; Details = $detail })
		}
		elseif ($actual -ceq $expected) {
			$results.Add([pscustomobject]@{ Test = $testName; Result = 'PASS'; Details = '' })
		}
		else {
			$results.Add([pscustomobject]@{ Test = $testName; Result = 'FAIL'; Details = 'Output did not match expected' })
		}
	}
	catch {
		$results.Add([pscustomobject]@{ Test = $testName; Result = 'FAIL'; Details = $_.Exception.Message })
	}
	finally {
		$process.Dispose()
	}
}

$passed = @($results | Where-Object Result -eq 'PASS').Count
$report = [System.Collections.Generic.List[string]]::new()
$report.Add('# Test Results')
$report.Add('')
$report.Add("Passed: $passed / $($results.Count)")
$report.Add('')
$report.Add('| Test | Result | Details |')
$report.Add('|---|---|---|')
foreach ($result in $results) {
	$details = ($result.Details -replace '\|', '\|' -replace '[\r\n]+', ' ')
	$report.Add("| $($result.Test) | $($result.Result) | $details |")
}
[System.IO.File]::WriteAllLines((Join-Path $root 'test_results.md'), $report, $utf8)

$results | Format-Table -AutoSize
Write-Host "Results saved to $(Join-Path $root 'test_results.md')"
if ($passed -ne $results.Count) { exit 1 }
