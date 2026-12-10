# Velorne - essais graphiques automatiques : lance le jeu plusieurs fois, chaque fois avec un element du monde en moins,
# et note lesquels font planter la carte graphique. Aucune action n'est necessaire pendant les essais (ne touche pas au clavier).
param([string]$Moteur = "", [string]$Serie = "")
$ErrorActionPreference = "Continue"
$ue = $Moteur
if (-not $ue) {
  $ue = Join-Path $env:USERPROFILE "Epic Games\UE_5.0"
  if (-not (Test-Path (Join-Path $ue "Engine\Binaries\Win64\UnrealEditor.exe"))) { $ue = "C:\Program Files\Epic Games\UE_5.0" }
}
$exe = Join-Path $ue "Engine\Binaries\Win64\UnrealEditor.exe"
if (-not (Test-Path $exe)) { Write-Host "Unreal Engine 5.0 introuvable dans $ue" ; exit 1 }
$racine = Split-Path -Parent $PSScriptRoot
if (-not $racine) { $racine = (Get-Item $PSScriptRoot).Parent.FullName }
$projet = Join-Path $racine "Velorne.uproject"
$dossier = Join-Path $PSScriptRoot "essais"
New-Item -ItemType Directory -Force -Path $dossier | Out-Null
$resume = Join-Path $PSScriptRoot "resultat_essais.txt"
"Essais graphiques ($Serie) du " + (Get-Date -Format "dd/MM/yyyy HH:mm") | Out-File $resume -Encoding utf8

$essais = @(
  @{ Nom = "01-normal";              Args = "";                                              Duree = 100 },
  @{ Nom = "02-sans-village";        Args = "-VelorneSans=village";                          Duree = 100 },
  @{ Nom = "03-sans-objets";         Args = "-VelorneSans=kits";                             Duree = 100 },
  @{ Nom = "04-sans-sol-importe";    Args = "-VelorneSans=sol";                              Duree = 100 },
  @{ Nom = "05-sans-monstres";       Args = "-VelorneSans=pnj";                              Duree = 100 },
  @{ Nom = "06-sans-eau-decor";      Args = "-VelorneSans=eau,decor";                        Duree = 100 },
  @{ Nom = "07-sol-seul";            Args = "-VelorneSans=village,kits,pnj,eau,decor";       Duree = 100 },
  @{ Nom = "08-direct3d12";          Args = "-dx12";                                         Duree = 200 }
)

if ($Serie -eq "combat") {
  $essais = @(
    @{ Nom = "c1-combat-normal";            Args = "-VelorneBot";                                  Duree = 120 },
    @{ Nom = "c2-combat-sans-village";      Args = "-VelorneBot -VelorneSans=village";             Duree = 120 },
    @{ Nom = "c3-combat-sans-objets";       Args = "-VelorneBot -VelorneSans=kits";                Duree = 120 },
    @{ Nom = "c4-combat-sans-village-objets"; Args = "-VelorneBot -VelorneSans=village,kits";       Duree = 120 },
    @{ Nom = "c5-combat-direct3d12";        Args = "-VelorneBot -dx12";                            Duree = 200 }
  )
}
$n = 0
foreach ($e in $essais) {
  $n++
  Write-Host ""
  Write-Host ("=== Essai {0}/{1} : {2} ({3}) ===" -f $n, $essais.Count, $e.Nom, $e.Args)
  Get-Process -Name CrashReportClient -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
  $api = "-dx11"
  if ($e.Args -like "*-dx12*") { $api = "" }
  $arg = "`"$projet`" -game -windowed -ResX=1280 -ResY=720 $api -nosplash -log $($e.Args)"
  $sw = [Diagnostics.Stopwatch]::StartNew()
  $p = Start-Process -FilePath $exe -ArgumentList $arg -PassThru
  $fini = $p.WaitForExit($e.Duree * 1000)
  $sec = [int]$sw.Elapsed.TotalSeconds
  if (-not $fini) { Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue; $verdict = "TIENT ($sec s sans plantage)" }
  else { $verdict = "PLANTE ou s'arrete apres $sec s (code $($p.ExitCode))" }
  Start-Sleep -Seconds 4
  Get-Process -Name CrashReportClient -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
  $journal = Join-Path $racine "Saved\Logs\Velorne.log"
  $copie = Join-Path $dossier ($e.Nom + ".log")
  $info = ""
  if (Test-Path $journal) {
    Copy-Item $journal $copie -Force
    $txt = Get-Content $copie -Encoding utf8 -ErrorAction SilentlyContinue
    $hung = @($txt | Select-String "DEVICE_HUNG|DEVICE_REMOVED").Count
    $retard = @($txt | Select-String "Timed out while waiting for GPU").Count
    $dernier = ($txt | Select-String "groupe \d+/\d+" | Select-Object -Last 1)
    $g = ""; if ($dernier) { $g = [regex]::Match($dernier.Line, "groupe \d+/\d+").Value }
    $info = "  [blocages carte graphique : $hung ; retards GPU : $retard ; dernier $g]"
  }
  $ligne = "{0} : {1}{2}" -f $e.Nom, $verdict, $info
  Write-Host $ligne
  $ligne | Out-File $resume -Append -Encoding utf8
}
"" | Out-File $resume -Append -Encoding utf8
"Fin des essais." | Out-File $resume -Append -Encoding utf8
Write-Host ""
Write-Host "Termine. Dis simplement a Claude : verifie"
