# =============================================================================
#  mesures.ps1 - chapitre 7 : construit la salle pour un exercice et la lance
#  avec les bonnes variables. Chaque sortie est enregistree dans le dossier de
#  l'exercice, sous le nom sortie-....txt (a recopier ensuite dans le .txt rendu).
#
#  A lancer dans PowerShell, depuis le dossier chapitre-07 :
#      .\mesures.ps1 -Exo 1
#      .\mesures.ps1 -Exo 5 -Hz 60          # la frequence de VOTRE ecran
#      .\mesures.ps1 -Exo 9 -Hz 60 -Copies 40
#
#  Si PowerShell refuse le script :  powershell -ExecutionPolicy Bypass -File .\mesures.ps1 -Exo 1
#  Si "jenga" n'est pas trouve :     $env:JENGA = "C:\chemin\vers\NKCode\tools\jenga.cmd"
# =============================================================================
param(
    [Parameter(Mandatory = $true)][int]$Exo,
    [double]$Hz = 60,
    [int]$Copies = 1
)

# "Continue" : un programme qui ecrit sur stderr ne doit pas arreter le script.
$ErrorActionPreference = "Continue"
$Racine = $PSScriptRoot
$Salle = Join-Path $Racine "MaSalle"
$Exe = Join-Path $Salle "Build\Bin\Debug-Windows\MaSalle\MaSalle.exe"
$Jenga = if ($env:JENGA) { $env:JENGA } else { "jenga" }

$Exos = @{
    1  = @("exo1-votre_budget_calcule", "budget.cpp")
    2  = @("exo2-l_instant_predit_et_sa_periode", "instant.cpp")
    3  = @("exo3-mesurer_une_vitesse", "vitesse.cpp")
    4  = @("exo4-le_chemin_long_provoque", "chemin.cpp")
    5  = @("exo5-predire_et_comparer", "prediction.cpp")
    6  = @("exo6-ce_que_la_prediction_vous_apporte", "gestes.cpp")
    7  = @("exo7-la_latence_injectee_et_la_borne", "latence.cpp")
    8  = @("exo8-la_stabilite_mesuree", "stabilite.cpp")
    9  = @("exo9-le_verrou_de_demi_cadence", "verrou.cpp")
    10 = @("exo10-un_meilleur_modele", "modeles.cpp")
}
if (-not $Exos.ContainsKey($Exo)) { throw "Exercice inconnu : $Exo (de 1 a 10)" }
$Dossier = Join-Path $Racine $Exos[$Exo][0]
$Source = Join-Path $Dossier $Exos[$Exo][1]

# Copie un source dans src\main.cpp et construit la salle.
function Construire([string]$Fichier) {
    Copy-Item $Fichier (Join-Path $Salle "src\main.cpp") -Force
    Push-Location $Salle
    try {
        & $Jenga build
        if ($LASTEXITCODE -ne 0) { throw "La construction a echoue." }
    } finally { Pop-Location }
}

# Lance la salle depuis le dossier MaSalle, avec des variables d'environnement,
# et garde sa sortie dans le dossier de l'exercice.
function Lancer([hashtable]$Variables, [string]$Sortie) {
    $toutes = @("MASALLE_EXIT", "MASALLE_HZ", "MASALLE_TOUR", "MASALLE_COPIES", "MASALLE_VERROU", "NK_VK_MAILBOX")
    foreach ($v in $toutes) { Remove-Item "Env:$v" -ErrorAction SilentlyContinue }
    foreach ($k in $Variables.Keys) { Set-Item "Env:$k" ([string]$Variables[$k]) }
    $chemin = Join-Path $Dossier $Sortie
    Write-Host ""
    Write-Host "=== $Sortie  ($(($Variables.GetEnumerator() | ForEach-Object { "$($_.Key)=$($_.Value)" }) -join ' '))" -ForegroundColor Cyan
    Push-Location $Salle
    try {
        # Sortie affichee ET gardee ; enregistree en ASCII (Tee-Object ecrirait de l'UTF-16).
        $capture = & $Exe 2>&1 | ForEach-Object { $ligne = "$_"; Write-Host $ligne; $ligne }
        $capture | Set-Content -Path $chemin -Encoding ascii
    } finally {
        Pop-Location
        foreach ($v in $toutes) { Remove-Item "Env:$v" -ErrorAction SilentlyContinue }
    }
    $journal = Join-Path $Salle "logs\app.log"
    if (Test-Path $journal) {
        $api = Select-String -Path $journal -Pattern "api=" | Select-Object -Last 1
        if ($api) { Write-Host "    (journal : $($api.Line.Trim()))" -ForegroundColor DarkGray }
    }
}

function Attendre([string]$Message) {
    Write-Host ""
    Write-Host $Message -ForegroundColor Yellow
    [void](Read-Host "Appuyez sur Entree pour lancer")
}

switch ($Exo) {
    1 {
        Construire $Source
        Lancer @{ MASALLE_EXIT = 1040 } "sortie-ecran.txt"
        Lancer @{ MASALLE_EXIT = 1040; NK_VK_MAILBOX = 1 } "sortie-sans-attente.txt"
    }
    2 {
        Construire $Source
        foreach ($h in 72, 60, 90, 120) { Lancer @{ MASALLE_HZ = $h; MASALLE_EXIT = 700 } "sortie-$h.txt" }
    }
    3 {
        Construire $Source
        Lancer @{ MASALLE_TOUR = 30 } "sortie-programme.txt"
        Attendre "Serie souris : des que la salle est ouverte, tournez la tete a la souris, a vitesse a peu pres constante. La salle se ferme seule apres vingt lignes."
        Lancer @{} "sortie-souris.txt"
    }
    4 {
        Construire $Source
        Lancer @{ MASALLE_TOUR = 20 } "sortie-sans-test.txt"
        # La version avec le test : une copie temporaire ou les trois lignes reviennent.
        $code = Get-Content $Source -Raw
        $marque = "`t`t// Le test du chemin court (if (delta.w < 0.f) ...) est RETIRE ici,`n`t`t// volontairement : c'est la faute qu'on provoque. Rien d'autre ne change.`n"
        if (-not $code.Contains($marque)) { throw "Commentaire du test introuvable dans chemin.cpp" }
        $test = "`t`tif (delta.w < 0.f) {`n`t`t`tdelta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);`n`t`t}`n"
        $temp = Join-Path $env:TEMP "chemin_avec_test.cpp"
        [System.IO.File]::WriteAllText($temp, $code.Replace($marque, $test))
        Construire $temp
        Lancer @{ MASALLE_TOUR = 20 } "sortie-avec-test.txt"
    }
    5 {
        Construire $Source
        Attendre "Tournez la tete a la souris comme on regarde autour de soi, pendant mille images (MASALLE_HZ = $Hz). La salle se ferme seule."
        Lancer @{ MASALLE_HZ = $Hz } "sortie.txt"
    }
    { $_ -in 6, 7, 10 } {
        Construire $Source
        Lancer @{ MASALLE_EXIT = 60 } "sortie.txt"
    }
    8 {
        Construire $Source
        Lancer @{} "sortie-ecran.txt"
        Lancer @{ NK_VK_MAILBOX = 1 } "sortie-sans-attente.txt"
    }
    9 {
        Construire $Source
        # Les deux mesures sans l'attente de l'ecran : seul le verrou change.
        Lancer @{ MASALLE_HZ = $Hz; MASALLE_COPIES = $Copies; MASALLE_VERROU = 0; NK_VK_MAILBOX = 1 } "sortie-sans-verrou.txt"
        Lancer @{ MASALLE_HZ = $Hz; MASALLE_COPIES = $Copies; MASALLE_VERROU = 1; NK_VK_MAILBOX = 1 } "sortie-avec-verrou.txt"
    }
}
Write-Host ""
Write-Host "Sorties enregistrees dans $Dossier" -ForegroundColor Green
